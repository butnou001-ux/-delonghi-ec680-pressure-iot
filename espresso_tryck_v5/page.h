const char PAGE[] = R"rawliteral(
<!DOCTYPE html>
<html lang="sv">
<head>
<meta charset="UTF-8">
<meta name="viewport" content="width=device-width, initial-scale=1.0, viewport-fit=cover">
<meta name="theme-color" content="#141210">
<meta name="apple-mobile-web-app-capable" content="yes">
<meta name="mobile-web-app-capable" content="yes">
<meta name="apple-mobile-web-app-status-bar-style" content="black">
<meta name="apple-mobile-web-app-title" content="Espresso">
<link rel="apple-touch-icon" href="data:image/png;base64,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">
<link rel="icon" href="data:image/svg+xml,%3Csvg xmlns='http://www.w3.org/2000/svg' viewBox='0 0 32 32'%3E%3Crect width='32' height='32' rx='7' fill='%23141210'/%3E%3Ccircle cx='16' cy='16' r='11' fill='none' stroke='%23c68642' stroke-width='3'/%3E%3Cline x1='16' y1='16' x2='22' y2='10' stroke='%2366bb6a' stroke-width='2.5' stroke-linecap='round'/%3E%3C/svg%3E">
<title>Espresso Tryck</title>
<style>
  * { box-sizing: border-box; }
  body { font-family: system-ui, sans-serif; -webkit-text-size-adjust: 100%; background: #141210; color: #f2ede8; margin: 0; padding: 14px; overflow-x: clip; }
  .box { max-width: 780px; min-width: 0; margin: auto; background: #1f1b17; border: 1px solid #35302a;
         padding: 16px; border-radius: 16px; display: flex; flex-direction: column; gap: 12px; }
  .top { display: flex; justify-content: space-between; align-items: center; flex-wrap: wrap; gap: 10px 16px; }
  .metrics { display: flex; align-items: baseline; gap: 20px; }
  .val, .timer { font-variant-numeric: tabular-nums; }
  .val { font-size: 2.6em; font-weight: bold; color: #c68642; line-height: 1; }
  .val.inzone { color: #66bb6a; }
  .val.over { color: #e57373; }
  .unit { font-size: 0.45em; color: #a89f94; font-weight: normal; }
  .timer { font-size: 1.8em; font-weight: bold; color: #e0b98a; }
  .status { min-height: 1.2em; margin-top: 4px; font-size: 0.9em; font-weight: bold; color: #66bb6a; }
  .status.over { color: #e57373; }

  .btns { display: grid; grid-template-columns: repeat(4, minmax(0, 1fr)); gap: 6px; flex: 1 1 19rem; max-width: 26rem; }
  button { background: #2a2622; color: #f2ede8; border: 1px solid #35302a; padding: 9px 4px;
           font-size: clamp(0.75rem, 3.3vw, 0.92rem); font-weight: bold; border-radius: 10px;
           white-space: nowrap; cursor: pointer; touch-action: manipulation; }
  button:focus-visible { outline: 2px solid #e0b98a; outline-offset: 2px; }
  button.start { background: #2e7d32; border-color: #2e7d32; color: #fff; }
  button.stop { background: #c62828; border-color: #c62828; color: #fff; }
  button.reset { background: #c68642; color: #141210; border-color: #c68642; }

  .chart-wrap { position: relative; width: 100%; min-width: 0; height: 380px; }
  canvas { position: absolute; inset: 0; width: 100%; height: 100%; }

  /* liggande läge på mobilen */
  @media (orientation: landscape) {
    body { padding: 0; overflow: hidden; }
    .box { max-width: none; width: 100%; height: 100vh; height: 100dvh;
           border-radius: 0; border: none;
           padding: 8px max(14px, env(safe-area-inset-right)) max(8px, env(safe-area-inset-bottom)) max(14px, env(safe-area-inset-left));
           gap: 6px; }
    .read { display: flex; align-items: baseline; gap: 14px; }
    .status { margin-top: 0; min-height: 0; }
    .val { font-size: 2em; }
    .timer { font-size: 1.5em; }
    button { padding: 6px 4px; }
    .chart-wrap { flex: 1; height: auto; min-height: 0; }
  }
</style>
</head>
<body>
<div class="box">
  <div class="top">
    <div class="read">
      <div class="metrics">
        <div id="valBox" class="val"><span id="bar">0.0</span> <span class="unit">bar</span></div>
        <div class="timer"><span id="tid">0.0</span> <span class="unit">s</span></div>
      </div>
      <div id="status" class="status"></div>
    </div>
    <div class="btns">
      <button id="timerBtn" class="start" onclick="startaStoppa()">Starta</button>
      <button class="reset" onclick="nollstall()">Nollställ</button>
      <button onclick="sparaCsv()">Spara CSV</button>
      <button onclick="sparaPng()">Spara bild</button>
    </div>
  </div>
  <div class="chart-wrap">
    <canvas id="graf"></canvas>
  </div>
</div>

<script>
const barEl = document.getElementById('bar');
const tidEl = document.getElementById('tid');
const valBox = document.getElementById('valBox');
const statusEl = document.getElementById('status');
const timerBtn = document.getElementById('timerBtn');
const canvas = document.getElementById('graf');
const ctx = canvas.getContext('2d');

const fonster = 60; // sekunder som syns i grafen
const yMax = 16;
const startBar = 1; // timern startar av sig själv när trycket går över detta

let igang = false;
let startTid = 0;
let sparadTid = 0;
let logg = [];
let punkter = []; // det som ritas, äldre än fönstret slängs
let forra = null; // förra mätningen, så vi ser när trycket börjar stiga

// samma gränser som siffran: gröna zonen 8-10 bar, rött över
function farg(bar) {
  if (bar > 10) return '#e57373';
  if (bar >= 8) return '#66bb6a';
  return '#c68642';
}

function rita() {
  const dpr = window.devicePixelRatio || 1;
  const w = canvas.clientWidth;
  const h = canvas.clientHeight;
  if (!w || !h) return;

  const cw = Math.round(w * dpr);
  const ch = Math.round(h * dpr);
  if (canvas.width !== cw || canvas.height !== ch) {
    canvas.width = cw;
    canvas.height = ch;
  }
  ctx.setTransform(dpr, 0, 0, dpr, 0, 0);
  ctx.clearRect(0, 0, w, h);

  const L = 34, R = 16, T = 10, B = 26;
  const bw = w - L - R;
  const bh = h - T - B;

  const senaste = punkter.length ? punkter[punkter.length - 1].t : 0;
  const xmin = senaste > fonster ? senaste - fonster : 0;
  const xmax = senaste > fonster ? senaste : fonster;
  const X = t => L + (t - xmin) / (xmax - xmin) * bw;
  const Y = b => T + bh - b / yMax * bh;

  // gröna zonen
  ctx.fillStyle = 'rgba(76,175,80,0.22)';
  ctx.fillRect(L, Y(10), bw, Y(8) - Y(10));

  // en siffra och en linje för varje bar
  ctx.font = '12px system-ui, sans-serif';
  ctx.textAlign = 'right';
  ctx.textBaseline = 'middle';
  for (let b = 0; b <= yMax; b++) {
    ctx.fillStyle = '#a89f94';
    ctx.fillText(b, L - 6, Y(b));
    ctx.strokeStyle = '#35302a';
    ctx.lineWidth = 1;
    ctx.beginPath();
    ctx.moveTo(L, Math.round(Y(b)) + 0.5);
    ctx.lineTo(L + bw, Math.round(Y(b)) + 0.5);
    ctx.stroke();
  }

  // lodräta linjer var 5:e sekund
  for (let s = Math.ceil(xmin / 5) * 5; s <= xmax; s += 5) {
    ctx.beginPath();
    ctx.moveTo(Math.round(X(s)) + 0.5, T);
    ctx.lineTo(Math.round(X(s)) + 0.5, T + bh);
    ctx.stroke();
  }

  // streckad linje vid 9, ritas efter rutnätet annars döljs den
  ctx.save();
  ctx.strokeStyle = 'rgba(102,187,106,0.85)';
  ctx.lineWidth = 1;
  ctx.setLineDash([5, 5]);
  ctx.beginPath();
  ctx.moveTo(L, Math.round(Y(9)) + 0.5);
  ctx.lineTo(L + bw, Math.round(Y(9)) + 0.5);
  ctx.stroke();
  ctx.restore();

  ctx.textAlign = 'center';
  ctx.textBaseline = 'top';
  ctx.fillStyle = '#a89f94';
  for (let s = Math.ceil(xmin / 5) * 5; s <= xmax; s += 5) {
    ctx.fillText(s + 's', X(s), h - B + 8);
  }

  if (punkter.length == 0) {
    ctx.font = '14px system-ui, sans-serif';
    ctx.textBaseline = 'middle';
    ctx.fillText('Tryck Starta eller pumpa över ' + startBar + ' bar', L + bw / 2, T + bh / 2);
    return;
  }

  // kurvan, varje bit får färg efter trycket
  ctx.save();
  ctx.beginPath();
  ctx.rect(L, T, bw, bh);
  ctx.clip();
  ctx.lineWidth = 2.5;
  ctx.lineJoin = 'round';
  ctx.lineCap = 'round';
  for (let i = 1; i < punkter.length; i++) {
    const a = punkter[i - 1];
    const b = punkter[i];
    ctx.strokeStyle = farg((a.bar + b.bar) / 2);
    ctx.beginPath();
    ctx.moveTo(X(a.t), Y(a.bar));
    ctx.lineTo(X(b.t), Y(b.bar));
    ctx.stroke();
  }
  ctx.restore();
}

if (window.ResizeObserver) {
  new ResizeObserver(rita).observe(canvas.parentElement);
}
window.addEventListener('resize', rita);
window.addEventListener('orientationchange', function() { setTimeout(rita, 200); });

function starta() {
  // helt ny mätning börjar om på noll, efter Stoppa fortsätter den
  if (sparadTid == 0) {
    logg = [];
    punkter = [];
  }
  startTid = Date.now() - sparadTid;
  igang = true;
  timerBtn.textContent = 'Stoppa';
  timerBtn.className = 'stop';
}

function startaStoppa() {
  if (!igang) {
    starta();
  } else {
    sparadTid = Date.now() - startTid;
    igang = false;
    tidEl.textContent = (sparadTid / 1000).toFixed(1);
    timerBtn.textContent = 'Starta';
    timerBtn.className = 'start';
  }
  rita();
}

function nollstall() {
  igang = false;
  sparadTid = 0;
  tidEl.textContent = '0.0';
  timerBtn.textContent = 'Starta';
  timerBtn.className = 'start';
  statusEl.textContent = '';
  logg = [];
  punkter = [];
  rita();
}

function stampel() {
  const d = new Date();
  const p = n => String(n).padStart(2, '0');
  return d.getFullYear() + '-' + p(d.getMonth() + 1) + '-' + p(d.getDate()) + '_' + p(d.getHours()) + p(d.getMinutes());
}

function ladda(href, namn) {
  const a = document.createElement('a');
  a.href = href;
  a.download = namn;
  a.click();
}

// semikolon och decimalkomma så svenska Excel öppnar den i kolumner
function sparaCsv() {
  let csv = 'Tid (s);Tryck (bar)\n';
  for (let i = 0; i < logg.length; i++) {
    csv += logg[i].t.replace('.', ',') + ';' + logg[i].bar.replace('.', ',') + '\n';
  }
  const blob = new Blob([csv], { type: 'text/csv;charset=utf-8;' });
  ladda(URL.createObjectURL(blob), 'espresso_' + stampel() + '.csv');
}

function sparaPng() {
  // lägger på bakgrundsfärgen annars blir bilden genomskinlig
  const tmp = document.createElement('canvas');
  tmp.width = canvas.width;
  tmp.height = canvas.height;
  const tctx = tmp.getContext('2d');
  tctx.fillStyle = '#1f1b17';
  tctx.fillRect(0, 0, tmp.width, tmp.height);
  tctx.drawImage(canvas, 0, 0);
  ladda(tmp.toDataURL('image/png'), 'espresso_' + stampel() + '.png');
}

// timern går för sig själv så den inte hackar om nätet dippar
setInterval(function() {
  if (igang) {
    tidEl.textContent = ((Date.now() - startTid) / 1000).toFixed(1);
  }
}, 100);

function visa(bar) {
  // jämför på det som visas, annars står 10.04 som "10.0" men "för högt"
  const rund = Math.round(bar * 10) / 10;
  barEl.textContent = rund.toFixed(1);

  if (rund > 10) {
    valBox.className = 'val over';
    statusEl.className = 'status over';
    statusEl.textContent = 'för högt!';
  } else if (rund >= 8) {
    valBox.className = 'val inzone';
    statusEl.className = 'status';
    statusEl.textContent = 'i zon';
  } else {
    valBox.className = 'val';
    statusEl.textContent = '';
  }

  // en ny mätning startar själv när trycket går upp förbi startBar
  if (!igang && sparadTid == 0 && forra && forra.bar <= startBar && bar > startBar) {
    starta();
    // börja på förra mätningen så kurvan startar nära 0 (högst 1 s tillbaka om wifi hackat)
    startTid = Math.max(forra.tid, Date.now() - 1000);
    logg.push({ t: '0.0', bar: forra.bar.toFixed(2) });
    punkter.push({ t: 0, bar: forra.bar });
  }
  forra = { bar: bar, tid: Date.now() };

  if (!igang) return;

  const t = Math.round((Date.now() - startTid) / 100) / 10;
  logg.push({ t: t.toFixed(1), bar: bar.toFixed(2) });
  punkter.push({ t: t, bar: bar });
  while (punkter.length > 1 && punkter[0].t < t - fonster - 1) punkter.shift();
  rita();
}

// timeout så en hängande förfrågan aldrig stoppar loopen
async function poll() {
  const avbryt = new AbortController();
  const t = setTimeout(function() { avbryt.abort(); }, 1500);
  try {
    const res = await fetch('/data', { cache: 'no-store', signal: avbryt.signal });
    if (!res.ok) return;
    const bar = parseFloat(await res.text());
    if (!isNaN(bar)) visa(bar);
  } catch (e) {
    // wifi tappar ibland, nästa varv tar över
  } finally {
    clearTimeout(t);
    setTimeout(poll, 200);
  }
}

rita();
poll();
</script>
</body>
</html>
)rawliteral";