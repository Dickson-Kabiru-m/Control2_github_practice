#include "webpage.h"
#include <WiFi.h>
#include <WebServer.h>
#include "system_state.h"
#include "commands.h"

static WebServer server(80);

static const char INDEX_HTML[] PROGMEM = R"rawliteral(
<!DOCTYPE html><html lang="en"><head><meta charset="utf-8">
<meta name="viewport" content="width=device-width,initial-scale=1">
<title>Grain Monitor</title>
<style>
:root{--bg:#10151c;--card:#1a222d;--tx:#e8edf3;--mut:#8b98a8;--ok:#2fbf71;--bad:#e5484d;--acc:#4c8dff}
*{box-sizing:border-box}
body{margin:0 auto;max-width:760px;padding:16px;font-family:system-ui,sans-serif;background:var(--bg);color:var(--tx)}
h1{font-size:1.2rem;margin:0 0 12px;display:flex;justify-content:space-between;align-items:center}
h2{font-size:.85rem;color:var(--mut);margin:18px 0 8px;font-weight:600;text-transform:uppercase;letter-spacing:.05em}
.grid{display:grid;grid-template-columns:repeat(auto-fit,minmax(140px,1fr));gap:10px}
.card{background:var(--card);border-radius:12px;padding:12px}
.k{color:var(--mut);font-size:.75rem}.v{font-size:1.6rem;font-weight:600;margin-top:2px}
.pill{display:inline-block;padding:3px 10px;border-radius:99px;font-size:.75rem;background:#2a3544}
.pill.on{background:var(--ok);color:#06210f}.pill.bad{background:var(--bad);color:#fff}
.row{display:flex;flex-wrap:wrap;gap:8px}
button{flex:1 1 150px;padding:14px;border:0;border-radius:10px;font-size:.95rem;font-weight:600;background:var(--acc);color:#fff;cursor:pointer}
button.red{background:var(--bad)}button.grn{background:var(--ok);color:#06210f}
button:disabled{opacity:.35;cursor:not-allowed}
label{display:block;font-size:.75rem;color:var(--mut)}
input{width:100%;padding:8px;border-radius:8px;border:1px solid #2a3544;background:#0e131a;color:var(--tx);font-size:1rem}
#toast{position:fixed;left:50%;bottom:20px;transform:translateX(-50%);background:#000c;padding:8px 16px;border-radius:99px;font-size:.85rem;opacity:0;transition:.3s}
</style></head><body>
<h1>Grain Storage Monitor <span id="net" class="pill">...</span></h1>

<div class="grid">
 <div class="card"><div class="k">Bin temperature</div><div class="v" id="t">--</div></div>
 <div class="card"><div class="k">Bin humidity</div><div class="v" id="h">--</div></div>
 <div class="card"><div class="k">Grain moisture</div><div class="v" id="m">--</div></div>
 <div class="card"><div class="k">Ambient temp / RH</div><div class="v" id="a" style="font-size:1.2rem">--</div></div>
</div>

<h2>Status</h2>
<div class="row">
 <span class="pill" id="pSys">System</span><span class="pill" id="pMode">Mode</span>
 <span class="pill" id="pFan">Fan</span><span class="pill" id="pStir">Stirrer</span><span class="pill" id="pVent">Vent</span>
</div>

<h2>Controls</h2>
<div class="row">
 <button id="bSys" onclick="send('sys',S.sys?'off':'on')">System</button>
 <button id="bMode" onclick="send('mode',S.auto?'manual':'auto')">Mode</button>
</div>
<div class="row" style="margin-top:8px">
 <button id="bFan" onclick="send('fan',S.fan?'off':'on')">Fan</button>
 <button id="bStir" onclick="send('stir',S.stir?'off':'on')">Stirrer</button>
</div>
<div class="k" style="margin-top:6px">Fan and stirrer buttons work in MANUAL mode only. The vent opens automatically with the fan.</div>

<h2>Thresholds (auto mode)</h2>
<div class="grid">
 <div><label>Temp below (&deg;C)</label><input id="itmin" type="number" step="0.5"></div>
 <div><label>Humidity above (%)</label><input id="ihmax" type="number" step="1"></div>
 <div><label>Moisture above (%)</label><input id="immax" type="number" step="1"></div>
</div>
<div class="row" style="margin-top:8px"><button onclick="applyTh()">Apply thresholds</button></div>
<div id="toast"></div>

<script>
let S={};const $=i=>document.getElementById(i);
function toast(t){const e=$('toast');e.textContent=t;e.style.opacity=1;setTimeout(()=>e.style.opacity=0,2200);}
function pill(id,on,t){const e=$(id);e.textContent=t;e.className='pill'+(on?' on':'');}
async function send(c,v){
  try{const r=await fetch('/api/cmd?c='+c+'&v='+encodeURIComponent(v));const j=await r.json();toast(j.msg);}
  catch(e){toast('Request failed');}
  load();
}
async function applyTh(){
  await send('tmin',$('itmin').value);await send('hmax',$('ihmax').value);await send('mmax',$('immax').value);
}
function draw(){
  $('net').textContent='Connected';$('net').className='pill on';
  $('t').textContent=S.binOk?S.t.toFixed(1)+' \u00b0C':'--';
  $('h').textContent=S.binOk?S.h+' %':'--';
  $('m').textContent=S.m+' %';
  $('a').textContent=S.ambOk?S.at.toFixed(1)+'\u00b0C / '+S.ah+'%':'--';
  pill('pSys',S.sys,S.sys?'System ON':'System OFF');
  pill('pMode',true,S.auto?'AUTO':'MANUAL');
  pill('pFan',S.fan,S.fan?'Fan ON':'Fan OFF');
  pill('pStir',S.stir,S.stir?'Stirrer ON':'Stirrer OFF');
  pill('pVent',S.servo,S.servo?'Vent OPEN':'Vent CLOSED');
  const bs=$('bSys');bs.textContent=S.sys?'Turn system OFF':'Turn system ON';bs.className=S.sys?'red':'grn';
  $('bMode').textContent=S.auto?'Switch to MANUAL':'Switch to AUTO';
  const man=!S.auto&&S.sys;
  $('bFan').disabled=!man;$('bStir').disabled=!man;
  $('bFan').textContent=S.fan?'Fan OFF':'Fan ON';
  $('bStir').textContent=S.stir?'Stirrer OFF':'Stirrer ON';
  const a=document.activeElement.id;
  if(a!=='itmin')$('itmin').value=S.tmin;
  if(a!=='ihmax')$('ihmax').value=S.hmax;
  if(a!=='immax')$('immax').value=S.mmax;
}
async function load(){
  try{const r=await fetch('/api/status');S=await r.json();draw();}
  catch(e){$('net').textContent='Disconnected';$('net').className='pill bad';}
}
setInterval(load,2000);load();
</script></body></html>
)rawliteral";

static void handleStatus() {
  char b[420];
  snprintf(b, sizeof b,
    "{\"sys\":%d,\"auto\":%d,\"fan\":%d,\"stir\":%d,\"servo\":%d,\"online\":%d,"
    "\"binOk\":%d,\"ambOk\":%d,\"t\":%.1f,\"h\":%.0f,\"m\":%.0f,\"raw\":%d,"
    "\"at\":%.1f,\"ah\":%.0f,\"tmin\":%.1f,\"hmax\":%.0f,\"mmax\":%.0f}",
    g.sysOn, g.autoMode, g.fanOn, g.stirOn, g.servoOpen, g.online,
    g.binOk, g.ambOk, g.binTemp, g.binHum, g.moisture, g.moistRaw,
    g.ambTemp, g.ambHum, cfg.tempMin, cfg.humMax, cfg.moistMax);
  server.sendHeader("Cache-Control", "no-store");
  server.send(200, "application/json", b);
}

static void handleCmd() {
  String reply;
  bool ok = handleCommand(server.arg("c"), server.arg("v"), reply);
  Serial.println(String("[WEB] ") + (ok ? "OK: " : "ERR: ") + reply);
  server.send(ok ? 200 : 400, "application/json",
              String("{\"ok\":") + (ok ? "true" : "false") + ",\"msg\":\"" + reply + "\"}");
}

void webBegin() {
  server.on("/", HTTP_GET, []() { server.send_P(200, "text/html", INDEX_HTML); });
  server.on("/api/status", HTTP_GET, handleStatus);
  server.on("/api/cmd", HTTP_GET, handleCmd);
  server.onNotFound([]() { server.send(404, "text/plain", "Not found"); });
  server.begin();
}

void webUpdate() { server.handleClient(); }
