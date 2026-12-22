#ifndef CONFIG_EXAMPLE_H
#define CONFIG_EXAMPLE_H

// Copy desired values into config.h. Do NOT commit real credentials.
// This example shows an L298N + existing Wi-Fi router setup.

#define EXAMPLE_MOTOR_DRIVER_TYPE     2       // 1 = TB6612FNG, 2 = L298N/L293D
#define EXAMPLE_INVERT_LEFT_MOTOR     false
#define EXAMPLE_INVERT_RIGHT_MOTOR    true    // Flip if right wheel runs backward
#define EXAMPLE_LEFT_MOTOR_TRIM       0.96f   // Slightly slow faster wheel
#define EXAMPLE_RIGHT_MOTOR_TRIM      1.00f
#define EXAMPLE_MAX_SPEED_PERCENT     80
#define EXAMPLE_DEFAULT_SPEED_PERCENT 55

#define EXAMPLE_WIFI_AP_SSID          "2WD-WiFi-Robot"
#define EXAMPLE_WIFI_AP_PASSWORD      ""      // Set >= 8 chars locally for WPA2

#define EXAMPLE_WIFI_ENABLE_STA       true
#define EXAMPLE_WIFI_STA_SSID         "YOUR_ROUTER_SSID"
#define EXAMPLE_WIFI_STA_PASSWORD     "YOUR_ROUTER_PASSWORD"

#endif // CONFIG_EXAMPLE_H
