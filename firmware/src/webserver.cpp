#include "webserver.h"
#include <Arduino.h>

// ─── HTML / CSS / JS da interface ─────────────────────────────────────────────
// Está em PROGMEM para economizar RAM da heap
static const char INDEX_HTML[] = R"rawhtml(
<!DOCTYPE html>
<html lang="pt-BR">
<head>
<meta charset="UTF-8"/>
<meta name="viewport" content="width=device-width, initial-scale=1.0"/>
<title>Motor de Passo — Controle</title>
<style>
  :root {
    --bg:        #0d1117;
    --surface:   #161b22;
    --border:    #30363d;
    --accent:    #58a6ff;
    --accent2:   #f78166;
    --text:      #e6edf3;
    --muted:     #8b949e;
    --green:     #3fb950;
    --radius:    10px;
    --font:      'Inter', system-ui, sans-serif;
  }

  * { box-sizing: border-box; margin: 0; padding: 0; }

  body {
    font-family: var(--font);
    background: var(--bg);
    color: var(--text);
    min-height: 100vh;
    display: flex;
    flex-direction: column;
    align-items: center;
    padding: 24px 16px;
  }

  header {
    width: 100%;
    max-width: 480px;
    display: flex;
    align-items: center;
    gap: 12px;
    margin-bottom: 28px;
  }

  header svg { flex-shrink: 0; }

  header h1 {
    font-size: 1.1rem;
    font-weight: 600;
    letter-spacing: .02em;
  }

  header span {
    font-size: .75rem;
    color: var(--muted);
    display: block;
    margin-top: 2px;
  }

  .card {
    background: var(--surface);
    border: 1px solid var(--border);
    border-radius: var(--radius);
    padding: 24px;
    width: 100%;
    max-width: 480px;
    margin-bottom: 16px;
  }

  .card-title {
    font-size: .7rem;
    font-weight: 600;
    letter-spacing: .1em;
    text-transform: uppercase;
    color: var(--muted);
    margin-bottom: 16px;
  }

  /* ── Gauge ── */
  .gauge-wrap {
    display: flex;
    flex-direction: column;
    align-items: center;
    gap: 8px;
  }

  #gauge-svg { width: 220px; height: 220px; }

  #angle-label {
    font-size: 2.6rem;
    font-weight: 700;
    letter-spacing: -.02em;
    color: var(--text);
    line-height: 1;
  }

  #angle-label sup {
    font-size: 1rem;
    font-weight: 400;
    color: var(--muted);
    vertical-align: super;
  }

  /* ── Status pill ── */
  .status-row {
    display: flex;
    align-items: center;
    gap: 6px;
    margin-top: 8px;
  }

  .dot {
    width: 8px; height: 8px;
    border-radius: 50%;
    background: var(--green);
    box-shadow: 0 0 6px var(--green);
    animation: pulse 2s infinite;
  }

  .dot.moving { background: var(--accent2); box-shadow: 0 0 6px var(--accent2); animation: none; }

  @keyframes pulse {
    0%,100% { opacity:1; }
    50%      { opacity:.4; }
  }

  #status-text { font-size: .8rem; color: var(--muted); }

  /* ── Input grupo ── */
  .input-row {
    display: flex;
    gap: 8px;
    align-items: flex-end;
  }

  .input-group {
    display: flex;
    flex-direction: column;
    gap: 6px;
    flex: 1;
  }

  label {
    font-size: .75rem;
    color: var(--muted);
    font-weight: 500;
  }

  input[type="number"] {
    background: var(--bg);
    border: 1px solid var(--border);
    border-radius: 6px;
    color: var(--text);
    font-size: 1rem;
    padding: 10px 12px;
    width: 100%;
    outline: none;
    transition: border-color .15s;
  }

  input[type="number"]:focus { border-color: var(--accent); }

  /* Remove setas do input number */
  input[type=number]::-webkit-inner-spin-button,
  input[type=number]::-webkit-outer-spin-button { -webkit-appearance: none; }

  /* ── Botões ── */
  .btn {
    border: none;
    border-radius: 6px;
    cursor: pointer;
    font-size: .9rem;
    font-weight: 600;
    padding: 10px 18px;
    transition: filter .15s, transform .1s;
    white-space: nowrap;
  }

  .btn:active { transform: scale(.97); }
  .btn:disabled { opacity: .4; cursor: not-allowed; transform: none; }

  .btn-primary {
    background: var(--accent);
    color: #0d1117;
    width: 100%;
    padding: 12px;
    margin-top: 4px;
  }
  .btn-primary:hover:not(:disabled) { filter: brightness(1.15); }

  .btn-danger {
    background: var(--accent2);
    color: #0d1117;
    width: 100%;
    padding: 12px;
  }
  .btn-danger:hover:not(:disabled) { filter: brightness(1.15); }

  .btn-dir {
    background: var(--surface);
    border: 1px solid var(--border);
    color: var(--text);
    flex: 1;
    padding: 14px 0;
    font-size: 1.3rem;
    border-radius: 8px;
  }
  .btn-dir:hover:not(:disabled) { border-color: var(--accent); color: var(--accent); }
  .btn-dir.active-dir { border-color: var(--accent2); color: var(--accent2); background: rgba(247,129,102,.08); }

  .dir-row {
    display: grid;
    grid-template-columns: 1fr 1fr;
    gap: 10px;
  }

  .dir-label {
    text-align: center;
    font-size: .7rem;
    color: var(--muted);
    margin-top: 4px;
  }

  /* ── Divider ── */
  hr { border: none; border-top: 1px solid var(--border); margin: 16px 0; }

  /* ── Toast ── */
  #toast {
    position: fixed;
    bottom: 24px;
    left: 50%;
    transform: translateX(-50%) translateY(20px);
    background: var(--surface);
    border: 1px solid var(--border);
    color: var(--text);
    padding: 10px 20px;
    border-radius: 99px;
    font-size: .85rem;
    opacity: 0;
    pointer-events: none;
    transition: opacity .25s, transform .25s;
    z-index: 999;
  }

  #toast.show {
    opacity: 1;
    transform: translateX(-50%) translateY(0);
  }
</style>
</head>
<body>

<header>
  <svg width="36" height="36" viewBox="0 0 36 36" fill="none" xmlns="http://www.w3.org/2000/svg">
    <circle cx="18" cy="18" r="17" stroke="#58a6ff" stroke-width="1.5"/>
    <circle cx="18" cy="18" r="6"  fill="#58a6ff" opacity=".9"/>
    <line x1="18" y1="1" x2="18" y2="7"  stroke="#58a6ff" stroke-width="1.5" stroke-linecap="round"/>
    <line x1="18" y1="29" x2="18" y2="35" stroke="#58a6ff" stroke-width="1.5" stroke-linecap="round"/>
    <line x1="1"  y1="18" x2="7"  y2="18" stroke="#58a6ff" stroke-width="1.5" stroke-linecap="round"/>
    <line x1="29" y1="18" x2="35" y2="18" stroke="#58a6ff" stroke-width="1.5" stroke-linecap="round"/>
    <line x1="5.1" y1="5.1"  x2="9.4"  y2="9.4"  stroke="#58a6ff" stroke-width="1.5" stroke-linecap="round"/>
    <line x1="26.6" y1="26.6" x2="30.9" y2="30.9" stroke="#58a6ff" stroke-width="1.5" stroke-linecap="round"/>
    <line x1="30.9" y1="5.1"  x2="26.6" y2="9.4"  stroke="#58a6ff" stroke-width="1.5" stroke-linecap="round"/>
    <line x1="9.4"  y1="26.6" x2="5.1"  y2="30.9" stroke="#58a6ff" stroke-width="1.5" stroke-linecap="round"/>
  </svg>
  <div>
    <h1>Motor de Passo</h1>
    <span>SM-1.8-D12-CS &middot; WD-2404 &middot; ESP32</span>
  </div>
</header>

<!-- Gauge -->
<div class="card">
  <div class="card-title">Posição Atual</div>
  <div class="gauge-wrap">
    <svg id="gauge-svg" viewBox="0 0 220 220">
      <!-- Trilha externa -->
      <circle cx="110" cy="110" r="95" fill="none" stroke="#21262d" stroke-width="14"/>
      <!-- Arco de progresso -->
      <circle id="gauge-arc" cx="110" cy="110" r="95"
              fill="none" stroke="#58a6ff" stroke-width="14"
              stroke-linecap="round"
              stroke-dasharray="597"
              stroke-dashoffset="597"
              transform="rotate(-90 110 110)"/>
      <!-- Marcadores de 0° e 360° -->
      <line x1="110" y1="5" x2="110" y2="20" stroke="#58a6ff" stroke-width="2" opacity=".5"/>
      <!-- Agulha -->
      <line id="needle"
            x1="110" y1="110"
            x2="110" y2="25"
            stroke="#f78166" stroke-width="2.5"
            stroke-linecap="round"
            transform="rotate(0 110 110)"/>
      <circle cx="110" cy="110" r="5" fill="#f78166"/>
    </svg>
    <div id="angle-label">0<sup>°</sup></div>
    <div class="status-row">
      <div class="dot" id="status-dot"></div>
      <span id="status-text">Aguardando</span>
    </div>
  </div>
</div>

<!-- Mover para ângulo absoluto -->
<div class="card">
  <div class="card-title">Mover para Ângulo Absoluto</div>
  <div class="input-row">
    <div class="input-group">
      <label for="abs-angle">Ângulo (0 – 360°)</label>
      <input type="number" id="abs-angle" min="0" max="360" step="0.1" placeholder="Ex: 180"/>
    </div>
  </div>
  <button class="btn btn-primary" onclick="moveAbsolute()">Mover para Posição</button>
</div>

<!-- Mover relativo -->
<div class="card">
  <div class="card-title">Mover Graus Relativos</div>
  <div class="input-row">
    <div class="input-group">
      <label for="rel-angle">Graus (+ horário / − anti-horário)</label>
      <input type="number" id="rel-angle" step="0.1" placeholder="Ex: 90 ou -45"/>
    </div>
  </div>
  <button class="btn btn-primary" onclick="moveRelative()">Mover</button>
</div>

<!-- Contínuo -->
<div class="card">
  <div class="card-title">Giro Contínuo</div>
  <div class="dir-row">
    <div>
      <button class="btn btn-dir" id="btn-cw"  onclick="startDir('cw')">↻</button>
      <div class="dir-label">Horário</div>
    </div>
    <div>
      <button class="btn btn-dir" id="btn-ccw" onclick="startDir('ccw')">↺</button>
      <div class="dir-label">Anti-horário</div>
    </div>
  </div>
  <hr/>
  <button class="btn btn-danger" id="btn-stop" onclick="stopMotor()" disabled>■ Parar</button>
</div>

<div id="toast"></div>

<script>
  const CIRC = 2 * Math.PI * 95;   // 596.9…

  let polling = null;
  let continuous = false;

  function updateGauge(angleDeg) {
    const a = parseFloat(angleDeg) || 0;

    // Número
    document.getElementById('angle-label').innerHTML =
      a.toFixed(1) + '<sup>°</sup>';

    // Arco (0° = topo, sentido horário)
    const offset = CIRC - (a / 360) * CIRC;
    document.getElementById('gauge-arc').setAttribute('stroke-dashoffset', offset.toFixed(2));

    // Agulha
    document.getElementById('needle').setAttribute('transform', `rotate(${a} 110 110)`);
  }

  function setStatus(moving, label) {
    const dot  = document.getElementById('status-dot');
    const text = document.getElementById('status-text');
    dot.className  = 'dot' + (moving ? ' moving' : '');
    text.textContent = label;
  }

  function toast(msg, ms=2500) {
    const el = document.getElementById('toast');
    el.textContent = msg;
    el.classList.add('show');
    setTimeout(() => el.classList.remove('show'), ms);
  }

  async function fetchStatus() {
    try {
      const r = await fetch('/status');
      const j = await r.json();
      updateGauge(j.angle);
      if (!continuous) {
        setStatus(j.moving, j.moving ? 'Em movimento…' : 'Aguardando');
      }
    } catch(e) { /* silencioso */ }
  }

  async function moveAbsolute() {
    const v = parseFloat(document.getElementById('abs-angle').value);
    if (isNaN(v) || v < 0 || v > 360) { toast('⚠ Insira um valor entre 0 e 360°'); return; }
    toast('Movendo para ' + v.toFixed(1) + '°…');
    setStatus(true, 'Em movimento…');
    await fetch('/move-abs?angle=' + v);
    toast('✓ Posição atingida');
    setStatus(false, 'Aguardando');
    fetchStatus();
  }

  async function moveRelative() {
    const v = parseFloat(document.getElementById('rel-angle').value);
    if (isNaN(v)) { toast('⚠ Insira um valor em graus'); return; }
    const label = v >= 0 ? `+${v.toFixed(1)}°` : `${v.toFixed(1)}°`;
    toast(`Movendo ${label}…`);
    setStatus(true, 'Em movimento…');
    await fetch('/move-rel?deg=' + v);
    toast('✓ Movimento concluído');
    setStatus(false, 'Aguardando');
    fetchStatus();
  }

  async function startDir(dir) {
    continuous = true;
    const isCW = dir === 'cw';
    document.getElementById('btn-cw').classList.toggle('active-dir',  isCW);
    document.getElementById('btn-ccw').classList.toggle('active-dir', !isCW);
    document.getElementById('btn-stop').disabled = false;
    document.getElementById('btn-cw').disabled  =  isCW;
    document.getElementById('btn-ccw').disabled = !isCW;
    setStatus(true, isCW ? 'Girando ↻ horário' : 'Girando ↺ anti-horário');
    await fetch('/continuous?dir=' + dir);
  }

  async function stopMotor() {
    continuous = false;
    await fetch('/stop');
    document.getElementById('btn-cw').classList.remove('active-dir');
    document.getElementById('btn-ccw').classList.remove('active-dir');
    document.getElementById('btn-stop').disabled = true;
    document.getElementById('btn-cw').disabled  = false;
    document.getElementById('btn-ccw').disabled = false;
    setStatus(false, 'Aguardando');
    toast('Motor parado');
  }

  // Polling a cada 500 ms
  fetchStatus();
  polling = setInterval(fetchStatus, 500);
</script>
</body>
</html>
)rawhtml";

// ─── Rota /status (JSON) ──────────────────────────────────────────────────────
static void handleStatus(AsyncWebServerRequest *req, StepperController &stepper) {
    char buf[64];
    snprintf(buf, sizeof(buf),
             "{\"angle\":%.2f,\"moving\":%s}",
             stepper.getCurrentAngle(),
             stepper.isMoving() ? "true" : "false");
    req->send(200, "application/json", buf);
}

// ─── Setup do servidor ────────────────────────────────────────────────────────
void setupWebServer(AsyncWebServer &server, StepperController &stepper) {

    // Página principal
    server.on("/", HTTP_GET, [](AsyncWebServerRequest *req) {
        req->send(200, "text/html", INDEX_HTML);
    });

    // Status JSON
    server.on("/status", HTTP_GET, [&stepper](AsyncWebServerRequest *req) {
        handleStatus(req, stepper);
    });

    // Mover para ângulo absoluto
    server.on("/move-abs", HTTP_GET, [&stepper](AsyncWebServerRequest *req) {
        if (!req->hasParam("angle")) {
            req->send(400, "text/plain", "Parametro 'angle' ausente");
            return;
        }
        float angle = req->getParam("angle")->value().toFloat();
        stepper.moveToAngle(angle);
        req->send(200, "text/plain", "OK");
    });

    // Mover graus relativos
    server.on("/move-rel", HTTP_GET, [&stepper](AsyncWebServerRequest *req) {
        if (!req->hasParam("deg")) {
            req->send(400, "text/plain", "Parametro 'deg' ausente");
            return;
        }
        float deg = req->getParam("deg")->value().toFloat();
        stepper.moveByDegrees(deg);
        req->send(200, "text/plain", "OK");
    });

    // Iniciar giro contínuo
    server.on("/continuous", HTTP_GET, [&stepper](AsyncWebServerRequest *req) {
        if (!req->hasParam("dir")) {
            req->send(400, "text/plain", "Parametro 'dir' ausente");
            return;
        }
        bool cw = (req->getParam("dir")->value() == "cw");
        stepper.startContinuous(cw);
        req->send(200, "text/plain", "OK");
    });

    // Parar
    server.on("/stop", HTTP_GET, [&stepper](AsyncWebServerRequest *req) {
        stepper.stopContinuous();
        req->send(200, "text/plain", "OK");
    });

    server.begin();
    Serial.println("[Web] Servidor iniciado.");
}
