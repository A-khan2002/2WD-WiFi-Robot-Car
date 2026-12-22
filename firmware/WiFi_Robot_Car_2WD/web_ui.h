#ifndef WEB_UI_H
#define WEB_UI_H

#include <Arduino.h>

// Responsive mobile-first web control interface served directly from flash.
// Mirrored in ../../web-interface/index.html for desktop browser preview.
const char WEB_UI_HTML[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html lang="en">
<head>
<meta charset="UTF-8">
<meta name="viewport" content="width=device-width,initial-scale=1,maximum-scale=1,user-scalable=no">
<title>2WD Wi-Fi Robot Car</title>
<style>
  :root{--bg:#0f172a;--card:#1e293b;--accent:#38bdf8;--ok:#22c55e;--warn:#f59e0b;--danger:#ef4444;--txt:#f1f5f9;--muted:#94a3b8}
  *{box-sizing:border-box;-webkit-tap-highlight-color:transparent;user-select:none}
  body{margin:0;padding:12px;background:var(--bg);color:var(--txt);font-family:system-ui,-apple-system,Segoe UI,Roboto,sans-serif;display:flex;justify-content:center}
  .app{width:100%;max-width:480px;display:flex;flex-direction:column;gap:12px}
  .card{background:var(--card);border-radius:14px;padding:14px;box-shadow:0 6px 20px rgba(0,0,0,.35)}
  .hdr{display:flex;justify-content:space-between;align-items:center}
  h1{font-size:18px;margin:0}
  .badge{font-size:12px;font-weight:700;padding:4px 10px;border-radius:999px;background:#334155}
  .badge.ok{background:rgba(34,197,94,.2);color:var(--ok)}
  .badge.err{background:rgba(239,68,68,.2);color:var(--danger)}
  .metrics{display:grid;grid-template-columns:repeat(3,1fr);gap:8px;margin-top:10px;text-align:center}
  .metric{background:#0f172a;border-radius:10px;padding:8px}
  .metric small{display:block;color:var(--muted);font-size:11px}
  .metric b{font-size:14px}
  .dpad{display:grid;grid-template-columns:repeat(3,1fr);gap:10px;align-items:center}
  button{border:none;border-radius:12px;background:#334155;color:var(--txt);font-weight:700;font-size:16px;padding:16px 8px;cursor:pointer;touch-action:none}
  button:active,button.active{background:var(--accent);color:#0f172a;transform:scale(.97)}
  .stop-btn{background:#b91c1c;font-size:14px}
  .estop-row{display:flex;gap:10px;margin-top:10px}
  .estop{flex:2;background:var(--danger);font-size:15px}
  .reset{flex:1;background:#475569;font-size:14px}
  .slider-row{display:flex;flex-direction:column;gap:6px}
  input[type=range]{width:100%;accent-color:var(--accent)}
  .row-between{display:flex;justify-content:space-between;font-size:13px;color:var(--muted)}
  details summary{cursor:pointer;font-size:14px;font-weight:600;color:var(--accent)}
  .cal-grid{display:grid;grid-template-columns:1fr 1fr;gap:8px;margin-top:10px;font-size:13px}
  label.chk{display:flex;align-items:center;gap:6px}
  .apply-btn{background:var(--accent);color:#0f172a;margin-top:8px;padding:10px;font-size:14px;width:100%}
  .hint{font-size:11px;color:var(--muted);text-align:center}
</style>
</head>
<body>
<div class="app">
  <div class="card">
    <div class="hdr">
      <h1>2WD Wi-Fi Robot</h1>
      <span id="connBadge" class="badge err">DISCONNECTED</span>
    </div>
    <div class="metrics">
      <div class="metric"><small>STATE</small><b id="stateVal">STOPPED</b></div>
      <div class="metric"><small>LEFT / RIGHT</small><b id="lrVal">0 / 0</b></div>
      <div class="metric"><small>MODE / FAULT</small><b id="faultVal">AP / NONE</b></div>
    </div>
  </div>

  <div class="card">
    <div class="dpad">
      <div></div>
      <button id="btnFwd">▲ FWD</button>
      <div></div>
      <button id="btnLeft">◀ LEFT</button>
      <button id="btnStop" class="stop-btn">STOP</button>
      <button id="btnRight">RIGHT ▶</button>
      <div></div>
      <button id="btnRev">▼ REV</button>
      <div></div>
    </div>
    <div class="estop-row">
      <button id="btnEstop" class="estop">EMERGENCY STOP</button>
      <button id="btnReset" class="reset">RESET</button>
    </div>
  </div>

  <div class="card slider-row">
    <div class="row-between"><span>Speed Limit</span><b id="spdLbl">60%</b></div>
    <input id="spdSlider" type="range" min="10" max="90" value="60">
  </div>

  <div class="card">
    <details>
      <summary>Independent Motor Test &amp; Calibration</summary>
      <div class="slider-row" style="margin-top:10px">
        <div class="row-between"><span>Left Motor</span><b id="lmLbl">0%</b></div>
        <input id="lmSlider" type="range" min="-90" max="90" value="0">
        <div class="row-between"><span>Right Motor</span><b id="rmLbl">0%</b></div>
        <input id="rmSlider" type="range" min="-90" max="90" value="0">
        <button id="btnLrStop" class="stop-btn" style="padding:10px">Zero Dual Motors</button>
      </div>
      <div class="cal-grid">
        <label class="chk"><input id="invL" type="checkbox"> Invert Left</label>
        <label class="chk"><input id="invR" type="checkbox"> Invert Right</label>
        <label>Trim L: <input id="trimL" type="number" step="0.02" min="0.5" max="1.0" value="1.00" style="width:65px"></label>
        <label>Trim R: <input id="trimR" type="number" step="0.02" min="0.5" max="1.0" value="1.00" style="width:65px"></label>
      </div>
      <button id="btnCal" class="apply-btn">Apply Calibration</button>
    </details>
  </div>

  <div class="hint">Hold buttons to drive; release stops safely. Keyboard: W/A/S/D or Arrows, Space = Stop, E = E-Stop.</div>
</div>

<script>
"use strict";
let ws = null;
let heldCommand = "STOP";
let hbTimer = null;

function setBadge(connected) {
  const el = document.getElementById("connBadge");
  el.textContent = connected ? "CONNECTED" : "DISCONNECTED";
  el.className = "badge " + (connected ? "ok" : "err");
}

function sendCmd(cmd) {
  if (ws && ws.readyState === WebSocket.OPEN) {
    ws.send(cmd);
  }
}

function connectWs() {
  const host = window.location.hostname || "192.168.4.1";
  try {
    ws = new WebSocket("ws://" + host + ":81/");
  } catch (err) {
    setBadge(false);
    setTimeout(connectWs, 1500);
    return;
  }
  ws.onopen = function () {
    setBadge(true);
    sendCmd("SPEED:" + document.getElementById("spdSlider").value);
    if (hbTimer) clearInterval(hbTimer);
    hbTimer = setInterval(function () {
      sendCmd(heldCommand !== "STOP" ? heldCommand : "PING");
    }, 200);
  };
  ws.onclose = function () {
    setBadge(false);
    heldCommand = "STOP";
    if (hbTimer) { clearInterval(hbTimer); hbTimer = null; }
    setTimeout(connectWs, 1500);
  };
  ws.onerror = function () {
    setBadge(false);
  };
  ws.onmessage = function (ev) {
    try {
      const d = JSON.parse(ev.data);
      document.getElementById("stateVal").textContent = d.state || "?";
      document.getElementById("lrVal").textContent = (d.left || 0) + " / " + (d.right || 0);
      document.getElementById("faultVal").textContent = (d.wifiMode || "AP") + " / " + (d.fault || "NONE");
      if (typeof d.maxSpeed === "number") {
        document.getElementById("spdSlider").max = String(d.maxSpeed);
        document.getElementById("lmSlider").min = String(-d.maxSpeed);
        document.getElementById("lmSlider").max = String(d.maxSpeed);
        document.getElementById("rmSlider").min = String(-d.maxSpeed);
        document.getElementById("rmSlider").max = String(d.maxSpeed);
      }
    } catch (e) { /* ignore non-JSON frames */ }
  };
}

function bindHoldButton(id, cmd) {
  const btn = document.getElementById(id);
  const start = function (e) {
    e.preventDefault();
    btn.classList.add("active");
    heldCommand = cmd;
    sendCmd(cmd);
  };
  const end = function (e) {
    e.preventDefault();
    btn.classList.remove("active");
    if (heldCommand === cmd) {
      heldCommand = "STOP";
      sendCmd("STOP");
    }
  };
  btn.addEventListener("pointerdown", start);
  btn.addEventListener("pointerup", end);
  btn.addEventListener("pointercancel", end);
  btn.addEventListener("pointerleave", end);
}

bindHoldButton("btnFwd", "FWD");
bindHoldButton("btnRev", "REV");
bindHoldButton("btnLeft", "LEFT");
bindHoldButton("btnRight", "RIGHT");

document.getElementById("btnStop").addEventListener("click", function () {
  heldCommand = "STOP";
  sendCmd("STOP");
});
document.getElementById("btnEstop").addEventListener("click", function () {
  heldCommand = "STOP";
  sendCmd("ESTOP");
});
document.getElementById("btnReset").addEventListener("click", function () {
  heldCommand = "STOP";
  sendCmd("RESET");
});

document.getElementById("spdSlider").addEventListener("input", function (e) {
  document.getElementById("spdLbl").textContent = e.target.value + "%";
  sendCmd("SPEED:" + e.target.value);
});

function sendDualLr() {
  const l = document.getElementById("lmSlider").value;
  const r = document.getElementById("rmSlider").value;
  document.getElementById("lmLbl").textContent = l + "%";
  document.getElementById("rmLbl").textContent = r + "%";
  heldCommand = "LR:" + l + "," + r;
  if (l === "0" && r === "0") heldCommand = "STOP";
  sendCmd(heldCommand);
}
document.getElementById("lmSlider").addEventListener("input", sendDualLr);
document.getElementById("rmSlider").addEventListener("input", sendDualLr);
document.getElementById("btnLrStop").addEventListener("click", function () {
  document.getElementById("lmSlider").value = "0";
  document.getElementById("rmSlider").value = "0";
  sendDualLr();
});

document.getElementById("btnCal").addEventListener("click", function () {
  const iL = document.getElementById("invL").checked ? 1 : 0;
  const iR = document.getElementById("invR").checked ? 1 : 0;
  const tL = document.getElementById("trimL").value;
  const tR = document.getElementById("trimR").value;
  sendCmd("CAL:" + iL + "," + iR + "," + tL + "," + tR);
});

const keyMap = { ArrowUp: "FWD", KeyW: "FWD", ArrowDown: "REV", KeyS: "REV", ArrowLeft: "LEFT", KeyA: "LEFT", ArrowRight: "RIGHT", KeyD: "RIGHT" };
document.addEventListener("keydown", function (e) {
  if (e.repeat) return;
  if (keyMap[e.code]) { heldCommand = keyMap[e.code]; sendCmd(heldCommand); }
  else if (e.code === "Space") { e.preventDefault(); heldCommand = "STOP"; sendCmd("STOP"); }
  else if (e.code === "KeyE") { heldCommand = "STOP"; sendCmd("ESTOP"); }
});
document.addEventListener("keyup", function (e) {
  if (keyMap[e.code] && heldCommand === keyMap[e.code]) {
    heldCommand = "STOP";
    sendCmd("STOP");
  }
});

connectWs();
</script>
</body>
</html>
)rawliteral";

#endif // WEB_UI_H
