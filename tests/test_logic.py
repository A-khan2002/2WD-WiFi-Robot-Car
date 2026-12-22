"""Software control-logic verification tests for 2WD-WiFi-Robot-Car.

Mirrors the exact algorithms in motor_controller.cpp, safety_manager.cpp,
and robot_state.cpp to validate ramping, clamping, calibration, E-STOP
latching, and watchdog failsafe behavior without physical hardware.
"""
import unittest


def clamp(val, lo, hi):
    return max(lo, min(hi, val))


class MotorModel:
    def __init__(self, max_speed=90, min_pwm=55, accel=250.0, decel=450.0):
        self.max_speed = max_speed
        self.min_pwm = min_pwm
        self.accel = accel
        self.decel = decel
        self.cur_l = 0.0
        self.cur_r = 0.0
        self.tgt_l = 0.0
        self.tgt_r = 0.0
        self.inv_l = False
        self.inv_r = False
        self.trim_l = 1.0
        self.trim_r = 1.0

    def set_target(self, left, right):
        self.tgt_l = clamp(left, -self.max_speed, self.max_speed)
        self.tgt_r = clamp(right, -self.max_speed, self.max_speed)

    def estop(self):
        self.tgt_l = self.tgt_r = self.cur_l = self.cur_r = 0.0

    def _step(self, cur, tgt, dt):
        diff = tgt - cur
        if abs(diff) < 0.5:
            return tgt
        decel = (abs(tgt) < abs(cur)) or (cur * tgt < 0.0)
        rate = self.decel if decel else self.accel
        max_step = rate * dt
        if abs(diff) <= max_step:
            return tgt
        return cur + (max_step if diff > 0 else -max_step)

    def update(self, dt=0.02):
        self.cur_l = self._step(self.cur_l, self.tgt_l, dt)
        self.cur_r = self._step(self.cur_r, self.tgt_r, dt)

    def percent_to_pwm(self, pct):
        if abs(pct) < 1.0:
            return 0
        c = clamp(abs(pct), 0.0, 100.0)
        return int(clamp(self.min_pwm + (255.0 - self.min_pwm) * (c / 100.0), 0.0, 255.0))

    def effective_outputs(self):
        el = (-1 if self.inv_l else 1) * self.cur_l * self.trim_l
        er = (-1 if self.inv_r else 1) * self.cur_r * self.trim_r
        return el, er


class SafetyModel:
    def __init__(self, timeout_ms=600):
        self.timeout_ms = timeout_ms
        self.estop = False
        self.wdt_timeout = False
        self.has_cmd = False
        self.last_cmd_ms = 0
        self.fault = "NONE"

    def notify_cmd(self, now_ms):
        self.last_cmd_ms = now_ms
        self.has_cmd = True
        if self.wdt_timeout and not self.estop:
            self.wdt_timeout = False
            self.fault = "NONE"

    def trigger_estop(self, reason="OPERATOR_ESTOP"):
        self.estop = True
        self.fault = reason

    def clear_estop(self, now_ms):
        self.estop = False
        self.wdt_timeout = False
        self.fault = "NONE"
        self.last_cmd_ms = now_ms

    def disconnect(self):
        self.wdt_timeout = True
        self.fault = "CLIENT_DISCONNECTED"

    def update(self, now_ms):
        if self.has_cmd and not self.estop and (now_ms - self.last_cmd_ms > self.timeout_ms):
            self.wdt_timeout = True
            self.fault = "CMD_TIMEOUT"

    def motion_blocked(self):
        return self.estop or self.wdt_timeout or not self.has_cmd


class TestWiFiRobotLogic(unittest.TestCase):
    def test_boot_motors_stopped_and_blocked(self):
        m = MotorModel()
        s = SafetyModel()
        self.assertTrue(s.motion_blocked())
        self.assertEqual(m.percent_to_pwm(m.cur_l), 0)
        self.assertEqual(m.percent_to_pwm(m.cur_r), 0)

    def test_max_speed_clamp(self):
        m = MotorModel(max_speed=90)
        m.set_target(120, -150)
        self.assertEqual((m.tgt_l, m.tgt_r), (90, -90))

    def test_smooth_ramping_and_faster_decel(self):
        m = MotorModel(accel=250.0, decel=450.0)
        m.set_target(60, 60)
        m.update(0.02)
        self.assertAlmostEqual(m.cur_l, 5.0)
        for _ in range(20):
            m.update(0.02)
        self.assertAlmostEqual(m.cur_l, 60.0)
        m.set_target(0, 0)
        m.update(0.02)
        self.assertAlmostEqual(m.cur_l, 51.0)  # 450 * 0.02 = 9.0 step down

    def test_invert_and_trim_calibration(self):
        m = MotorModel()
        m.inv_r = True
        m.trim_l = 0.90
        m.set_target(60, 60)
        for _ in range(30):
            m.update(0.02)
        el, er = m.effective_outputs()
        self.assertAlmostEqual(el, 54.0)
        self.assertAlmostEqual(er, -60.0)

    def test_estop_latch_and_reset(self):
        s = SafetyModel()
        m = MotorModel()
        s.notify_cmd(100)
        self.assertFalse(s.motion_blocked())
        m.set_target(50, 50)
        m.update(0.1)
        s.trigger_estop()
        m.estop()
        self.assertEqual((m.cur_l, m.cur_r), (0.0, 0.0))
        s.notify_cmd(200)  # Must remain latched
        self.assertTrue(s.motion_blocked())
        s.clear_estop(250)
        self.assertFalse(s.motion_blocked())

    def test_watchdog_timeout_and_disconnect(self):
        s = SafetyModel(timeout_ms=600)
        s.notify_cmd(0)
        s.update(500)
        self.assertFalse(s.wdt_timeout)
        s.update(650)
        self.assertTrue(s.wdt_timeout)
        self.assertEqual(s.fault, "CMD_TIMEOUT")
        s.notify_cmd(700)
        self.assertFalse(s.wdt_timeout)
        s.disconnect()
        self.assertTrue(s.motion_blocked())
        self.assertEqual(s.fault, "CLIENT_DISCONNECTED")


if __name__ == "__main__":
    unittest.main(verbosity=2)
