// =====================================================================
//  PÁGINA DEL PANEL WEB (HTML + CSS + JavaScript)
//  Se guarda en la placa y se sirve en http://pipo.local
//  Incluye el reconocimiento de voz (Chrome) y los comandos de voz
//  (función comandosFijos).
// =====================================================================
#pragma once

const char PAGINA[] PROGMEM = R"PIPO(
<!DOCTYPE html>
<html lang="es">
<head>
<meta charset="utf-8">
<meta name="viewport" content="width=device-width, initial-scale=1, viewport-fit=cover">
<meta name="theme-color" content="#0b0e13">
<title>PIPO</title>
<link rel="icon" type="image/svg+xml" href="data:image/svg+xml,<svg xmlns='http://www.w3.org/2000/svg' viewBox='0 0 64 64'><rect width='64' height='64' rx='14' fill='%230b0e13'/><rect x='12' y='18' width='16' height='26' rx='6' fill='%2322d3ee'/><rect x='36' y='18' width='16' height='26' rx='6' fill='%2322d3ee'/></svg>">
<style>
  :root{
    --bg:#0b0e13; --panel:#10141b; --card:#151a22; --card2:#1a2029; --line:#252c37; --line2:#313a47;
    --txt:#e8edf3; --mut:#8d97a6; --acc:#22d3ee; --acc-t:#05232a; --rosa:#ff4fa0; --ok:#34d399; --mal:#f87171;
    --ojo:#00e6ff; --r:16px;
  }
  *{box-sizing:border-box}
  html{-webkit-text-size-adjust:100%}
  body{margin:0;background:var(--bg);color:var(--txt);font:15px/1.45 system-ui,-apple-system,"Segoe UI",Roboto,sans-serif}
  button,input,select{font:inherit;color:inherit}
  .oculto{display:none!important}

  /* ---------- encabezado y pestañas ---------- */
  header{position:sticky;top:0;z-index:20;background:rgba(11,14,19,.86);backdrop-filter:blur(12px);border-bottom:1px solid var(--line)}
  .barra{max-width:1180px;margin:0 auto;padding:12px 18px;display:flex;align-items:center;gap:12px;flex-wrap:wrap}
  .marca{display:flex;align-items:center;gap:10px;font-weight:800;font-size:20px;letter-spacing:1.5px}
  .marca .ojitos{display:flex;gap:4px;padding:7px 8px;background:#000;border-radius:9px;border:1px solid var(--line)}
  .marca .ojitos i{width:8px;height:11px;border-radius:3px;background:var(--ojo);display:block}
  .chipDia{background:var(--acc);color:var(--acc-t);font-weight:800;border-radius:999px;padding:3px 11px;font-size:13px;display:none}
  .derecha{margin-left:auto;display:flex;align-items:center;gap:10px;flex-wrap:wrap}
  .dirPipo{display:none;align-items:center;gap:6px}
  .dirPipo input{width:140px}
  .enlace{color:var(--txt);text-decoration:none;font-size:14px;border:1px solid var(--line);border-radius:10px;padding:7px 11px;background:var(--card)}
  .enlace:hover{border-color:var(--acc)}
  .punto{width:10px;height:10px;border-radius:50%;background:#4b5563;flex:none}
  .punto.ok{background:var(--ok);box-shadow:0 0 0 4px rgba(52,211,153,.15)}
  nav.tabs{max-width:1180px;margin:0 auto;padding:0 18px 10px;display:flex;gap:6px;overflow-x:auto;scrollbar-width:none}
  nav.tabs::-webkit-scrollbar{display:none}
  .tab{display:flex;align-items:center;gap:7px;padding:9px 14px;border-radius:12px;border:1px solid transparent;background:none;cursor:pointer;color:var(--mut);font-weight:600;white-space:nowrap}
  .tab .e{font-size:17px}
  .tab:hover{color:var(--txt);background:var(--card)}
  .tab.activo{color:var(--txt);background:var(--card2);border-color:var(--line2)}
  .tab .n{background:var(--acc);color:var(--acc-t);border-radius:999px;font-size:11px;padding:0 6px;font-weight:800;line-height:17px}

  main{max-width:1180px;margin:0 auto;padding:18px 18px 40px}
  .vista{display:none;animation:entrar .25s ease}
  .vista.activa{display:block}
  @keyframes entrar{from{opacity:0;transform:translateY(6px)}to{opacity:1;transform:none}}
  .grid{display:grid;gap:16px;grid-template-columns:repeat(auto-fit,minmax(310px,1fr));align-items:start}
  .ancho{grid-column:1/-1}
  .grid.fijo{grid-template-columns:repeat(auto-fill,minmax(310px,1fr))}
  h3.sec{margin:26px 2px 12px;font-size:13px;text-transform:uppercase;letter-spacing:1.4px;color:var(--mut);font-weight:700}
  h3.sec:first-child{margin-top:4px}

  /* ---------- tarjetas ---------- */
  .card{background:var(--card);border:1px solid var(--line);border-radius:var(--r);padding:16px;min-width:0}
  .cab{display:flex;align-items:center;gap:10px;margin:0 0 14px}
  .cab h2{margin:0;font-size:16px;font-weight:700}
  .cab .extra{margin-left:auto;color:var(--mut);font-size:13px;text-align:right}
  .ico{width:34px;height:34px;border-radius:10px;display:grid;place-items:center;font-size:18px;flex:none;
       background:color-mix(in srgb,var(--t,#22d3ee) 16%,transparent);border:1px solid color-mix(in srgb,var(--t,#22d3ee) 28%,transparent)}
  .mut{color:var(--mut);font-size:13px}
  p.mut{margin:0 0 12px}
  .fila{display:flex;gap:8px;align-items:center;margin-top:10px;flex-wrap:wrap}
  .fila > input[type=text]{flex:1;min-width:120px}
  .estado{color:var(--acc);font-weight:600;min-height:22px;margin-top:10px}
  .grande{font-size:30px;font-weight:800;letter-spacing:-.5px;line-height:1.1}

  /* ---------- controles ---------- */
  .btn{background:var(--card2);border:1px solid var(--line2);border-radius:11px;padding:9px 14px;cursor:pointer;font-weight:600;transition:.15s}
  .btn:hover{border-color:var(--acc)}
  .btn:active{transform:scale(.97)}
  .btn.pri{background:var(--acc);border-color:var(--acc);color:var(--acc-t)}
  .btn.rosa{background:var(--rosa);border-color:var(--rosa);color:#fff}
  .btn.chico{padding:5px 9px;font-size:13px;border-radius:9px}
  .btn.full{width:100%;padding:13px;font-size:16px}
  .btn:disabled{opacity:.4;cursor:not-allowed;transform:none}
  input[type=text],input[type=number],input[type=time],select{background:#0d1117;border:1px solid var(--line2);border-radius:11px;padding:9px 11px;outline:none;min-width:0}
  input[type=text]:focus,input[type=number]:focus,input[type=time]:focus,select:focus{border-color:var(--acc)}
  input[type=number]{width:80px}
  input[type=range]{width:100%;accent-color:var(--acc)}
  input[type=color]{width:46px;height:40px;border:1px solid var(--line2);border-radius:11px;background:#0d1117;padding:3px;cursor:pointer}
  /* interruptor */
  .sw{display:flex;align-items:center;gap:10px;margin-top:12px;cursor:pointer;color:var(--txt);font-size:14px}
  .sw input{appearance:none;-webkit-appearance:none;width:40px;height:23px;border-radius:999px;background:#2a323e;position:relative;cursor:pointer;flex:none;transition:.2s;margin:0}
  .sw input::after{content:"";position:absolute;top:3px;left:3px;width:17px;height:17px;border-radius:50%;background:#fff;transition:.2s}
  .sw input:checked{background:var(--acc)}
  .sw input:checked::after{left:20px}
  .seg{display:grid;gap:8px;grid-template-columns:repeat(4,1fr)}
  .seg button{display:flex;flex-direction:column;align-items:center;gap:3px;padding:10px 4px;border-radius:12px;background:var(--card2);border:1px solid var(--line2);cursor:pointer;font-size:13px;font-weight:600;color:var(--mut);transition:.15s}
  .seg button .e{font-size:20px}
  .seg button:hover{border-color:var(--acc);color:var(--txt)}
  .seg button.activo{background:color-mix(in srgb,var(--acc) 14%,transparent);border-color:var(--acc);color:var(--txt)}

  /* ---------- inicio ---------- */
  .hero{display:grid;grid-template-columns:auto 1fr;gap:22px;align-items:center}
  .pantalla{width:190px;height:190px;border-radius:28px;background:#000;border:6px solid #1d232c;box-shadow:0 0 0 1px var(--line2),0 18px 50px -20px color-mix(in srgb,var(--ojo) 45%,transparent);
            display:grid;place-items:center;position:relative;overflow:hidden}
  .pantalla svg{width:150px;height:auto}
  .pantalla .cara{transform-origin:50% 50%;animation:pestaneo 5s infinite}
  @keyframes pestaneo{0%,93%,100%{transform:scaleY(1)}95%{transform:scaleY(.1)}}
  .pantalla .otro{color:var(--ojo);font-weight:800;font-size:40px;text-align:center;line-height:1.1}
  .pantalla .otro small{display:block;font-size:13px;color:var(--mut);font-weight:600;margin-top:6px}
  .pantalla img{width:100%;height:100%;object-fit:cover}
  .heroDer h1{margin:0;font-size:26px;letter-spacing:-.3px}
  .heroDer .sub{color:var(--mut);margin:2px 0 14px}
  .tiles{display:grid;gap:12px;grid-template-columns:repeat(auto-fill,minmax(170px,1fr));margin-top:16px}
  .tile{background:var(--card);border:1px solid var(--line);border-radius:14px;padding:13px 14px;cursor:pointer;transition:.15s;text-align:left;min-width:0}
  .tile:hover{border-color:var(--line2);transform:translateY(-1px)}
  .tile .k{color:var(--mut);font-size:12px;display:flex;align-items:center;gap:6px;text-transform:uppercase;letter-spacing:.8px;font-weight:700}
  .tile .v{font-size:22px;font-weight:800;margin-top:4px;white-space:nowrap;overflow:hidden;text-overflow:ellipsis}
  .atajos{display:flex;gap:8px;flex-wrap:wrap;margin-top:16px}
  .atajos .btn{display:flex;align-items:center;gap:7px;border-radius:999px;padding:8px 14px}
  .tile .d{color:var(--mut);font-size:13px;white-space:nowrap;overflow:hidden;text-overflow:ellipsis}

  /* ---------- charla con PIPO ---------- */
  .charla{display:grid;grid-template-columns:230px 1fr;gap:22px;align-items:stretch}
  .ladoPipo{display:flex;flex-direction:column;align-items:center;gap:12px}
  .pantalla.escuchando{box-shadow:0 0 0 2px var(--acc),0 0 40px -6px var(--acc)}
  .pantalla.pensando{box-shadow:0 0 0 2px #a78bfa,0 0 40px -6px #a78bfa}
  .pantalla.hablando{box-shadow:0 0 0 2px var(--ok),0 0 40px -6px var(--ok)}
  .estadoVoz{font-weight:700;color:var(--mut);text-align:center;min-height:21px}
  .mic{width:78px;height:78px;border-radius:50%;border:none;cursor:pointer;font-size:32px;background:var(--acc);color:var(--acc-t);
       box-shadow:0 8px 24px -8px var(--acc);transition:.2s;position:relative}
  .mic:hover{transform:scale(1.05)}
  .mic.on{background:var(--mal);box-shadow:0 0 0 0 rgba(248,113,113,.6);animation:latido 1.6s infinite}
  .mic.bloqueado{background:var(--card2);color:var(--mut);box-shadow:none;border:1px solid var(--line2)}
  @keyframes latido{0%{box-shadow:0 0 0 0 rgba(248,113,113,.55)}70%{box-shadow:0 0 0 18px rgba(248,113,113,0)}100%{box-shadow:0 0 0 0 rgba(248,113,113,0)}}
  .ladoPipo .sw{margin-top:0;font-size:13px;color:var(--mut)}
  .conversa{display:flex;flex-direction:column;min-width:0}
  .conversa .cab{margin-bottom:10px}
  #log{flex:1;min-height:260px;max-height:360px;overflow-y:auto;display:flex;flex-direction:column;gap:8px;padding:12px;background:#0d1117;border:1px solid var(--line);border-radius:14px}
  .msg{padding:9px 13px;border-radius:14px;max-width:82%;overflow-wrap:anywhere;font-size:14.5px;animation:entrar .2s ease}
  .msg.yo{align-self:flex-end;background:color-mix(in srgb,var(--acc) 18%,transparent);border:1px solid color-mix(in srgb,var(--acc) 35%,transparent);border-bottom-right-radius:5px}
  .msg.pipo{align-self:flex-start;background:var(--card2);border:1px solid var(--line2);border-bottom-left-radius:5px}
  .msg.sis{align-self:center;background:none;color:var(--mut);font-size:12.5px;padding:2px 8px;text-align:center}
  .ayudaMic{margin-top:10px;padding:12px;border-radius:12px;border:1px solid color-mix(in srgb,#fbbf24 40%,transparent);background:color-mix(in srgb,#fbbf24 9%,transparent);font-size:13.5px}
  .ayudaMic ol{margin:8px 0 0;padding-left:20px}
  .ayudaMic li{margin:6px 0}
  .ayudaMic code{background:#0d1117;border:1px solid var(--line2);border-radius:6px;padding:2px 6px;font-size:12.5px;overflow-wrap:anywhere}
  .ejemplos{display:flex;gap:6px;flex-wrap:wrap;margin-top:8px}
  .ejemplos button{background:none;border:1px dashed var(--line2);border-radius:999px;padding:4px 10px;color:var(--mut);cursor:pointer;font-size:12.5px}
  .ejemplos button:hover{color:var(--txt);border-color:var(--acc)}

  /* ---------- humores con los ojos de PIPO ---------- */
  .humores{display:grid;gap:8px;grid-template-columns:repeat(auto-fit,minmax(88px,1fr))}
  .humores button{display:flex;flex-direction:column;align-items:center;gap:6px;padding:12px 4px 9px;border-radius:12px;background:var(--card2);border:1px solid var(--line2);cursor:pointer;font-size:13px;font-weight:600;color:var(--mut);transition:.15s}
  .humores button svg{width:50px;height:30px;color:var(--ojo)}
  .humores button:hover{border-color:var(--acc);color:var(--txt)}
  .humores button.activo{border-color:var(--acc);color:var(--txt);background:color-mix(in srgb,var(--acc) 14%,transparent)}
  .colores{display:grid;grid-template-columns:repeat(8,1fr);gap:8px}
  .color{aspect-ratio:1;border-radius:50%;border:3px solid var(--card);box-shadow:0 0 0 1px var(--line2);cursor:pointer;padding:0;transition:.15s}
  .color:hover{transform:scale(1.08)}
  .color.activo{box-shadow:0 0 0 2px #fff}
  .valor{color:var(--txt);font-weight:700;min-width:36px;text-align:right}

  /* ---------- listas ---------- */
  .lista{list-style:none;padding:0;margin:12px 0 0;display:flex;flex-direction:column;gap:6px}
  .lista li{display:flex;align-items:center;gap:8px;padding:8px 8px 8px 12px;border:1px solid var(--line);border-radius:11px;background:#0f1319}
  .lista li span{flex:1;min-width:0;overflow-wrap:anywhere}
  .lista li.vacia{color:var(--mut);justify-content:center;border-style:dashed;background:none}
  .horas{display:grid;grid-template-columns:repeat(4,1fr);gap:8px}
  .horas div{background:#0f1319;border:1px solid var(--line);border-radius:12px;padding:8px 4px;text-align:center;font-size:12px;color:var(--mut)}
  .horas b{display:block;font-size:20px;color:var(--txt);margin:2px 0}
  .horas .lluvia{color:#60a5fa}
  .aviso{margin-top:12px;padding:10px 12px;border-radius:11px;background:color-mix(in srgb,#60a5fa 12%,transparent);border:1px solid color-mix(in srgb,#60a5fa 30%,transparent);font-size:14px}
  .aviso.nada{background:none;border-style:dashed;border-color:var(--line2);color:var(--mut)}
  .calc{display:grid;grid-template-columns:repeat(auto-fit,minmax(150px,1fr));gap:10px}
  .calc label{display:flex;flex-direction:column;gap:5px;color:var(--mut);font-size:12px}
  .calc input{width:100%}
  .resCalc{margin-top:12px;padding:12px;border-radius:12px;background:#0f1319;border:1px solid var(--line);display:grid;grid-template-columns:repeat(auto-fit,minmax(120px,1fr));gap:6px}
  .resCalc small{color:var(--mut);display:block;font-size:12px}
  .resCalc b{font-size:20px}
  .resCalc .pv b{color:var(--acc)}

  /* ---------- juegos e imágenes ---------- */
  .juego{display:flex;justify-content:space-between;align-items:center;padding:12px;border:1px solid var(--line);border-radius:12px;margin-bottom:10px;background:#0f1319}
  .subir{display:grid;grid-template-columns:150px 1fr;gap:16px;align-items:start}
  canvas{width:150px;height:150px;border-radius:14px;background:#000;border:1px solid var(--line2)}
  .subir .col{display:flex;flex-direction:column;gap:10px;min-width:0}
  .archivo{display:flex;align-items:center;justify-content:center;gap:8px;padding:12px;border:1px dashed var(--line2);border-radius:12px;cursor:pointer;color:var(--mut)}
  .archivo:hover{border-color:var(--acc);color:var(--txt)}
  .archivo input{display:none}
  .galeria{display:grid;gap:10px;grid-template-columns:repeat(auto-fill,minmax(112px,1fr));margin-top:16px}
  .foto{background:#0f1319;border:1px solid var(--line);border-radius:12px;padding:6px;text-align:center}
  .foto.activo{border-color:var(--acc);box-shadow:0 0 0 1px var(--acc)}
  .foto img,.foto .logoMini{width:100%;aspect-ratio:1;border-radius:8px;background:#000;display:block;object-fit:cover}
  .logoMini{display:flex!important;align-items:center;justify-content:center;color:var(--ojo);font-weight:800;font-size:22px}
  .foto span{display:block;font-size:12px;color:var(--mut);overflow:hidden;text-overflow:ellipsis;white-space:nowrap;margin:5px 0}
  .foto .fila{margin-top:0;justify-content:center;gap:4px}
  kbd{background:#0d1117;border:1px solid var(--line2);border-radius:6px;padding:1px 6px;font-size:12px}

  #toast{position:fixed;left:50%;bottom:24px;transform:translate(-50%,20px);background:#1f2733;border:1px solid var(--line2);padding:10px 16px;border-radius:12px;opacity:0;transition:.25s;pointer-events:none;z-index:50;box-shadow:0 10px 30px rgba(0,0,0,.4)}
  #toast.ver{opacity:1;transform:translate(-50%,0)}

  /* ---------- celular: pestañas abajo ---------- */
  @media (max-width:720px){
    header{backdrop-filter:none;background:var(--bg)}
    .heroDer .fila > input[type=text]{flex-basis:100%}
    .heroDer .fila .btn{flex:1}
    .barra{padding:10px 14px}
    .marca{font-size:18px}
    .version label{display:none}
    nav.tabs{position:fixed;bottom:0;left:0;right:0;z-index:30;background:rgba(16,20,27,.96);backdrop-filter:blur(12px);border-top:1px solid var(--line);padding:6px 6px calc(6px + env(safe-area-inset-bottom));justify-content:space-around;gap:2px}
    .tab{flex-direction:column;gap:1px;padding:6px 6px;font-size:11px;flex:1;justify-content:center}
    .tab .e{font-size:20px}
    .tab.activo{background:none;border-color:transparent;color:var(--acc)}
    .tab .n{position:absolute;margin:-4px 0 0 26px}
    main{padding:14px 12px 96px}
    .grid{grid-template-columns:1fr}
    .hero{grid-template-columns:1fr;justify-items:center;text-align:center}
    .charla{grid-template-columns:1fr}
    #log{min-height:220px;max-height:300px}
    .msg{max-width:90%}
    .heroDer{width:100%}
    .heroDer .fila{justify-content:center}
    .pantalla{width:170px;height:170px}
    .tiles{grid-template-columns:1fr 1fr}
    .subir{grid-template-columns:1fr;justify-items:center}
    #toast{bottom:92px}
  }
</style>
</head>
<body>
<header>
  <div class="barra">
    <div class="marca"><span class="ojitos"><i></i><i></i></span>PIPO</div>
    <span class="chipDia" id="chipDia" style="display:inline-block">DÍA 2</span>
    <div class="derecha">
      <div class="dirPipo" id="dirPipoCaja" title="Dirección de PIPO (pipo.local o la IP)">
        <span class="mut">PIPO en</span><input type="text" id="dirPipo" placeholder="pipo.local">
      </div>
      <span class="punto" id="conexion" title="Conexión con PIPO"></span>
    </div>
  </div>
  <nav class="tabs" id="tabs">
    <button class="tab" data-v="inicio"><span class="e">🏠</span>Inicio</button>
    <button class="tab" data-v="pipo"><span class="e">🤖</span>PIPO</button>
    <button class="tab" data-v="dia"><span class="e">☀️</span>Día a día</button>
    <button class="tab" data-v="herr"><span class="e">🧰</span>Herramientas</button>
    <button class="tab" data-v="juegos"><span class="e">🎮</span>Juegos</button>
  </nav>
</header>

<main>
<!-- ============================ INICIO ============================ -->
<section class="vista" id="v-inicio">
  <div class="card charla">
    <div class="ladoPipo">
      <div class="pantalla" id="previaVoz"></div>
      <div class="estadoVoz" id="estadoVoz">Tocá el micrófono para que te escuche</div>
      <button class="mic" id="mic" title="Prender el micrófono">🎤</button>
      <div class="mut" style="text-align:center;max-width:200px">Con el micrófono prendido, empezá siempre con <b>"PIPO..."</b></div>
    </div>
    <div class="conversa">
      <div class="cab"><span class="ico" style="--t:#22d3ee">💬</span><h2 id="saludoVoz">Hablá con PIPO</h2><span class="extra" id="cerebroTxt">⚡ comandos de voz</span></div>
      <div id="log"></div>
      <div class="ayudaMic oculto" id="ayudaMic"></div>
      <div class="fila">
        <input type="text" id="escribir" maxlength="200" placeholder="Escribile a PIPO...">
        <button class="btn pri" id="escribirEnviar">Enviar</button>
      </div>
      <div class="ejemplos" id="ejemplos">
        <button>¿qué hay en la lista?</button><button>¿cuánto está el dólar?</button><button>¿va a llover?</button><button>poné los ojos verdes</button><button>timer de 5 minutos</button>
      </div>
    </div>
  </div>

  <div class="atajos">
    <button class="btn" id="aTimer">⏲️ Timer 5'</button>
    <button class="btn" id="aDolar">💵 Dólar en PIPO</button>
    <button class="btn" id="aDormir">😴 A dormir</button>
    <button class="btn" id="aDespertar">🌞 Despertar</button>
  </div>

  <div class="tiles">
    <button class="tile" data-ir="pipo"><div class="k">🕒 Hora</div><div class="v" id="eHora">-</div><div class="d" id="eClima">-</div></button>
    <button class="tile" data-ir="dia"><div class="k">🌧️ Próximas horas</div><div class="v" id="tHoras">-</div><div class="d" id="tAlerta">-</div></button>
    <button class="tile" data-ir="dia"><div class="k">💵 Dólar blue</div><div class="v" id="tDolar">-</div><div class="d" id="tDolarD">-</div></button>
    <button class="tile" data-ir="dia"><div class="k">🛒 Lista</div><div class="v" id="tLista">-</div><div class="d" id="tListaD">-</div></button>
    <button class="tile" data-ir="dia"><div class="k">📝 Notas</div><div class="v" id="tNotas">-</div><div class="d" id="tNotasD">-</div></button>
    <button class="tile oculto" data-ir="herr" id="tTool"><div class="k">⏱️ En curso</div><div class="v" id="tToolV">-</div><div class="d" id="tToolD">-</div></button>
  </div>
</section>

<!-- ============================ PIPO ============================ -->
<section class="vista" id="v-pipo">
  <div class="grid">
    <div class="card ancho">
      <div class="cab"><span class="ico" style="--t:#facc15">😊</span><h2>Humor</h2><span class="extra" id="humorActual"></span></div>
      <div class="humores" id="humores">
        <button data-h="normal">Normal</button>
        <button data-h="feliz">Feliz</button>
        <button data-h="enojado">Enojado</button>
        <button data-h="triste">Triste</button>
        <button data-h="cansado">Cansado</button>
        <button data-h="sorprendido">Sorprendido</button>
        <button data-h="durmiendo">Dormir</button>
      </div>
      <label class="sw"><input type="checkbox" id="auto"> Cambiar de humor solo</label>
    </div>

    <div class="card">
      <div class="cab"><span class="ico" style="--t:#22d3ee">📺</span><h2>Pantalla</h2></div>
      <div class="seg modos">
        <button data-m="mascota"><span class="e">🐾</span>Mascota</button>
        <button data-m="reloj"><span class="e">🕒</span>Reloj</button>
        <button data-m="juego"><span class="e">🎮</span>Juego</button>
        <button data-m="imagen"><span class="e">🖼️</span>Imagen</button>
      </div>
      <div class="fila">
        <input type="text" class="msgPantalla" maxlength="60" placeholder="Mostrar un texto en su pantalla..." style="flex-basis:100%">
        <button class="btn enviarPantalla">Mostrar</button>
        <button class="btn rosa btnMimo" title="Darle un mimo">💖 Mimo</button>
      </div>
    </div>


    <div class="card">
      <div class="cab"><span class="ico" style="--t:#a78bfa">🎙️</span><h2>Voz de PIPO</h2></div>
      <div class="calc">
        <label style="grid-column:1/-1">Voz del navegador<select id="vVoz"></select></label>
        <label>Estilo<select id="vEstilo"><option value="tierno">😎 Chill</option><option value="robotito">🤖 Robotito</option><option value="normal">🙂 Normal</option><option value="propio">🎛️ A mano</option></select></label>
        <label>Tono <b id="vTonoV"></b><input type="range" id="vTono" min="0.5" max="2" step="0.05"></label>
        <label>Velocidad <b id="vVelV"></b><input type="range" id="vVel" min="0.6" max="1.5" step="0.05"></label>
      </div>
      <div class="fila"><button class="btn" id="vProbar">🔊 Probar voz</button></div>
    </div>

    <div class="card">
      <div class="cab"><span class="ico" style="--t:#a78bfa">🎨</span><h2>Color de ojos</h2></div>
      <div class="colores" id="colores">
        <button class="color" data-c="00e6ff" style="background:#00e6ff" title="Celeste"></button>
        <button class="color" data-c="ff4fa0" style="background:#ff4fa0" title="Rosa"></button>
        <button class="color" data-c="2ee66b" style="background:#2ee66b" title="Verde"></button>
        <button class="color" data-c="a66bff" style="background:#a66bff" title="Violeta"></button>
        <button class="color" data-c="ff8c1a" style="background:#ff8c1a" title="Naranja"></button>
        <button class="color" data-c="ffd60a" style="background:#ffd60a" title="Amarillo"></button>
        <button class="color" data-c="f2f2f2" style="background:#f2f2f2" title="Blanco"></button>
        <button class="color" data-c="ff3b3b" style="background:#ff3b3b" title="Rojo"></button>
      </div>
      <div class="fila"><input type="color" id="colorLibre" value="#00e6ff"><span class="mut">O elegí cualquier color</span></div>
    </div>

    <div class="card">
      <div class="cab"><span class="ico" style="--t:#fbbf24">🔆</span><h2>Brillo de la pantalla</h2></div>
      <div class="fila" style="margin-top:0"><span class="mut">🌙</span><input type="range" id="brillo" min="10" max="255" style="flex:1"><span class="mut">☀️</span><span class="valor" id="brilloV"></span></div>
      <p class="mut" style="margin:12px 0 0">Para el día, alto. De noche, bajito y no molesta.</p>
    </div>
  </div>
</section>

<!-- ============================ DÍA A DÍA ============================ -->
<section class="vista" id="v-dia">
  <div class="grid fijo">
    <div class="card">
      <div class="cab"><span class="ico" style="--t:#60a5fa">🌧️</span><h2>Próximas horas</h2></div>
      <div class="horas" id="horas"></div>
      <div class="aviso nada" id="alertaTxt">Esperando el clima...</div>
      <label class="sw"><input type="checkbox" id="alClima"> Avisar si va a llover o baja la temperatura</label>
      <div class="fila"><button class="btn" id="alertaMostrar">Mostrar en PIPO</button></div>
    </div>

    <div class="card">
      <div class="cab"><span class="ico" style="--t:#34d399">💵</span><h2>Dólar blue</h2><span class="extra" id="dolarInfo">Esperando datos...</span></div>
      <div class="grande" id="dolarVenta">-</div>
      <div class="mut">venta</div>
      <label class="sw"><input type="checkbox" id="avDolar"> Avisar si se mueve más de
        <input type="number" id="dolUmbral" min="0.5" max="20" step="0.5" style="width:66px"> %</label>
      <div class="fila"><button class="btn" id="dolarMostrar">Mostrar en PIPO</button></div>
    </div>

    <div class="card">
      <div class="cab"><span class="ico" style="--t:#f472b6">🛒</span><h2>Lista de compras</h2><span class="extra" id="comprasCant"></span></div>
      <div class="fila" style="margin-top:0"><input type="text" id="comprasTxt" maxlength="46" placeholder="Ej: yerba"><button class="btn pri" id="comprasAgregar">Agregar</button></div>
      <ul class="lista" id="comprasLista"></ul>
      <div class="fila"><button class="btn" id="comprasMostrar">Mostrar en PIPO</button><button class="btn" id="comprasVaciar">Vaciar</button></div>
    </div>

    <div class="card">
      <div class="cab"><span class="ico" style="--t:#facc15">📝</span><h2>Notas rápidas</h2><span class="extra" id="notasCant"></span></div>
      <div class="fila" style="margin-top:0"><input type="text" id="notasTxt" maxlength="46" placeholder="Ej: llamar al dentista"><button class="btn pri" id="notasAgregar">Anotar</button></div>
      <ul class="lista" id="notasLista"></ul>
      <div class="fila"><button class="btn" id="notasMostrar">Mostrar en PIPO</button></div>
    </div>


    <div class="card">
      <div class="cab"><span class="ico" style="--t:#f87171">🏷️</span><h2>Día de súper</h2></div>
      <p class="mut">El día de descuentos de <b id="superNombre">tu súper</b>, a la mañana (8 a 13 h), PIPO muestra un carrito, te avisa y te recuerda la lista de compras.</p>
      <label class="sw"><input type="checkbox" id="super"> Recordarme los
        <select id="superDia"><option value="0">domingos</option><option value="1">lunes</option><option value="2">martes</option><option value="3">miércoles</option><option value="4">jueves</option><option value="5">viernes</option><option value="6">sábados</option></select></label>
      <div class="fila"><button class="btn" id="superMostrar">Probar ahora</button></div>
    </div>
  </div>
</section>

<!-- ============================ HERRAMIENTAS ============================ -->
<section class="vista" id="v-herr">
  <h3 class="sec">Tiempos</h3>
  <div class="grid fijo">

    <div class="card">
      <div class="cab"><span class="ico" style="--t:#22d3ee">⏲️</span><h2>Temporizador</h2></div>
      <div class="calc">
        <label>Minutos<input type="number" id="timerM" value="5" min="0" max="360"></label>
        <label>Segundos<input type="number" id="timerS" value="0" min="0" max="59"></label>
      </div>
      <div class="fila"><input type="text" id="timerE" maxlength="20" placeholder="Etiqueta (ej: fideos)"></div>
      <div class="fila"><button class="btn pri" id="timerIniciar">Iniciar</button><button class="btn" id="timerCancelar">Cancelar</button></div>
      <div class="estado" id="timerEstado"></div>
    </div>

  </div>

  <div class="grid fijo">
  </div>

  <div class="grid fijo">



  </div>
</section>

<!-- ============================ JUEGOS E IMÁGENES ============================ -->
<section class="vista" id="v-juegos">
  <div class="grid">
    <div class="card">
      <div class="cab"><span class="ico" style="--t:#22d3ee">🎮</span><h2>Juegos</h2></div>
      <div class="juego">
        <div><b>Flappy PIPO</b><br><span class="mut">Récord: <b id="record">0</b></span></div>
        <button class="btn" id="jugar">Jugar</button>
      </div>
      <button class="btn pri full" id="volar">⬆️ Volar</button>
      <p class="mut" style="margin:10px 0 0">También podés usar la tecla <kbd>Espacio</kbd> mientras el juego está activo.</p>
    </div>

    <div class="card" style="grid-column:span 2">
      <div class="cab"><span class="ico" style="--t:#f472b6">🖼️</span><h2>Imágenes</h2><span class="extra" id="espacio"></span></div>
      <div class="subir">
        <canvas id="previaImg" width="240" height="240"></canvas>
        <div class="col">
          <label class="archivo"><input type="file" id="archivo" accept="image/*">📁 Elegir una imagen</label>
          <label class="sw" style="margin:0"><input type="checkbox" id="recortar" checked> Recortar para llenar la pantalla</label>
          <input type="text" id="nombre" placeholder="nombre (ej: gatito)" maxlength="24">
          <button class="btn pri" id="subir" disabled>Subir a PIPO y mostrar</button>
        </div>
      </div>
      <div class="galeria" id="galeria"></div>
    </div>
  </div>
</section>
</main>
<div id="toast"></div>

<script>
const $ = s => document.querySelector(s);
const $$ = s => document.querySelectorAll(s);
let estado = {};

function toast(t){ const e=$('#toast'); e.textContent=t; e.classList.add('ver'); clearTimeout(e._t); e._t=setTimeout(()=>e.classList.remove('ver'),1800); }

// El panel vive adentro de PIPO (pipo.local). Si lo abrís como archivo suelto en la PC,
// cada pedido va a la dirección que se elija arriba.
const DENTRO_DE_PIPO = location.protocol.startsWith('http') && !['localhost', '127.0.0.1'].includes(location.hostname);
let BASE = '';
if (!DENTRO_DE_PIPO) {
  let dir = 'pipo.local'; try { dir = localStorage.getItem('pipoDir') || dir; } catch (e) {}
  BASE = 'http://' + dir;
  $('#dirPipo').value = dir;
  $('#dirPipoCaja').style.display = 'flex';
  $('#dirPipo').onchange = e => {
    const d = e.target.value.trim().replace(/^https?:\/\//, '').replace(/\/+$/, '') || 'pipo.local';
    e.target.value = d; BASE = 'http://' + d;
    try { localStorage.setItem('pipoDir', d); } catch (err) {}
    actualizar(); cargarGaleria();
  };
}

async function api(url, metodo='POST', cuerpo=null){
  try{
    const r = await fetch(BASE + url,{method:metodo, body:cuerpo});
    $('#conexion').classList.add('ok');
    return await r.json();
  }catch(e){ $('#conexion').classList.remove('ok'); toast('PIPO no responde'); return null; }
}

// Sin tildes ni eñes (la pantalla de PIPO no las tiene)
const limpiar = t => t.normalize('NFD').replace(/[̀-ͯ]/g,'').replace(/[¡¿]/g,'');
const guardarLocal = (k, v) => { try { localStorage.setItem(k, v); } catch (e) {} };
const leerLocal = (k, d) => { try { return localStorage.getItem(k) || d; } catch (e) { return d; } };

// ---------- los ojos de PIPO en SVG (para los botones y la vista previa) ----------
function ojos(h){
  const R = (x, y, w, alto, r) => `<rect x="${x}" y="${y}" width="${w}" height="${alto}" rx="${r}"/>`;
  const P = d => `<path d="${d}"/>`;
  const par = f => f(17) + f(57);           // ojo izquierdo arranca en x=17, derecho en x=57
  let c;
  switch (h) {
    case 'feliz':       c = par(x => P(`M${x} 40 V24 Q${x} 12 ${x+13} 12 Q${x+26} 12 ${x+26} 24 V40 Q${x+13} 28 ${x} 40Z`)); break;
    case 'enojado':     c = P('M17 18 L43 28 V44 Q43 48 39 48 H21 Q17 48 17 44Z') + P('M57 28 L83 18 V44 Q83 48 79 48 H61 Q57 48 57 44Z'); break;
    case 'triste':      c = P('M17 28 L43 18 V44 Q43 48 39 48 H21 Q17 48 17 44Z') + P('M57 18 L83 28 V44 Q83 48 79 48 H61 Q57 48 57 44Z'); break;
    case 'cansado':     c = par(x => R(x, 30, 26, 16, 6)); break;
    case 'sorprendido': c = par(x => R(x - 3, 9, 32, 40, 14)); break;
    case 'durmiendo':   c = par(x => R(x, 34, 26, 6, 3)); break;
    case 'concentrado': c = par(x => R(x, 25, 26, 13, 5)); break;
    case 'pensando':    c = par(x => R(x + 6, 8, 22, 26, 8)); break;
    case 'escuchando':  c = par(x => R(x - 2, 10, 30, 38, 10)); break;
    default:            c = par(x => R(x, 12, 26, 34, 9));
  }
  return `<svg viewBox="0 0 100 60" fill="currentColor"><g class="cara">${c}</g></svg>`;
}
$$('#humores button').forEach(b => { b.innerHTML = ojos(b.dataset.h) + b.textContent; });

const NOMBRE_HUMOR = { normal:'tranqui', feliz:'feliz', enojado:'enojado', triste:'triste', cansado:'cansado', sorprendido:'sorprendido',
  durmiendo:'durmiendo', concentrado:'concentrado', pensando:'pensando', escuchando:'escuchando', hablando:'hablando' };

function pintarPrevia(e){ pintarEn($('#previaVoz'), e); }
function pintarEn(p, e){
  let html;
  if (e.modo === 'mascota') html = `<div style="color:var(--ojo)">${ojos(e.humor)}</div>`;
  else if (e.modo === 'reloj') html = `<div class="otro">${e.hora || '--:--'}<small>${e.climaOk ? Math.round(e.temp) + '° · ' + e.clima : ''}</small></div>`;
  else if (e.modo === 'imagen') html = e.imagen && e.imagen !== 'logo' ? `<img src="${BASE}/img?n=${encodeURIComponent(e.imagen)}" alt="">` : `<div class="otro">PIPO</div>`;
  else if (e.modo === 'juego') html = `<div class="otro">🎮<small>Récord ${e.record}</small></div>`;
  else html = `<div class="otro">⏲️<small>Temporizador</small></div>`;
  if (p._html !== html) { p.innerHTML = html; p._html = html; }
}

async function actualizar(){
  const e = await api('/api/estado','GET'); if(!e) return; estado = e;
  document.documentElement.style.setProperty('--ojo', e.color || '#00e6ff');
  $('#humorActual').textContent = e.modo === 'mascota' ? (NOMBRE_HUMOR[e.humor] || e.humor) : '';
  pintarPrevia(e);
  $('#eHora').textContent = e.hora || '--:--';
  $('#eClima').textContent = e.climaOk ? `${Math.round(e.temp)}° · ${e.clima}` : 'sin clima todavía';
  $('#record').textContent = e.record;
  $('#auto').checked = e.auto;
  if(document.activeElement !== $('#brillo')){ $('#brillo').value = e.brillo; $('#brilloV').textContent = Math.round(e.brillo / 2.55) + '%'; }
  $$('.modos button').forEach(b=>b.classList.toggle('activo', b.dataset.m===e.modo));
  $$('#humores button').forEach(b=>b.classList.toggle('activo', e.modo==='mascota' && b.dataset.h===e.humor));
  $$('.foto').forEach(f=>f.classList.toggle('activo', e.modo==='imagen' && f.dataset.n===e.imagen));
  const col = (e.color||'').toLowerCase();
  $$('#colores .color').forEach(b=>b.classList.toggle('activo', '#'+b.dataset.c===col));
  if(col && document.activeElement !== $('#colorLibre')) $('#colorLibre').value = col;
  $('#espacio').textContent = e.fs ? `${e.libreKB} KB libres` : 'Sin memoria (revisá el Partition Scheme)';
  actualizarTimer(e.timer);
  actualizarUtil(e.util);
}

$$('.modos button').forEach(b=>b.onclick=async()=>{ await api('/api/modo?m='+b.dataset.m); actualizar(); });
$$('#humores button').forEach(b=>b.onclick=async()=>{ await api('/api/humor?h='+b.dataset.h); actualizar(); });
$('#auto').onchange = e => api('/api/auto?on='+(e.target.checked?1:0));
$$('.btnMimo').forEach(b => b.onclick = async()=>{ await api('/api/mimo'); toast('💖'); actualizar(); });
$('#brillo').oninput = e => { $('#brilloV').textContent = Math.round(e.target.value / 2.55) + '%'; };
$('#brillo').onchange = e => api('/api/brillo?v='+e.target.value);

async function ponerColor(c){ await api('/api/color?c='+c.replace('#','')); actualizar(); }
$$('#colores .color').forEach(b=>b.onclick=()=>ponerColor(b.dataset.c));
$('#colorLibre').onchange = e => ponerColor(e.target.value);

// "Decile algo": muestra el texto en la pantalla de PIPO
$$('.msgPantalla').forEach(inp => {
  const boton = inp.parentElement.querySelector('.enviarPantalla');
  const enviar = async () => {
    const t = limpiar(inp.value.trim()); if(!t) return;
    await api('/api/mensaje?t='+encodeURIComponent(t)); inp.value=''; toast('En la pantalla de PIPO');
  };
  boton.onclick = enviar;
  inp.onkeydown = e => { if(e.key==='Enter') enviar(); };
});

$('#jugar').onclick = async()=>{ await api('/api/modo?m=juego'); actualizar(); };
const volar = () => api('/api/saltar');
$('#volar').onclick = volar;
document.addEventListener('keydown', e=>{
  if(e.code==='Space' && estado.modo==='juego' && document.activeElement.tagName!=='INPUT'){ e.preventDefault(); volar(); }
});

// ---------- atajos del inicio ----------
$('#aTimer').onclick = async () => { await api('/api/timer?accion=iniciar&seg=300&etiqueta='); toast('⏲️ 5 minutos'); actualizar(); };
$('#aDolar').onclick = () => api('/api/util?que=dolar');
$('#aDormir').onclick = async () => { await api('/api/humor?h=durmiendo'); actualizar(); };
$('#aDespertar').onclick = async () => { await api('/api/humor?h=feliz'); actualizar(); };

// ---------- pestañas ----------
function irA(v){
  const b = document.querySelector(`.tab[data-v="${v}"]`);
  if (!b || b.classList.contains('oculto')) v = 'inicio';
  $$('.tab').forEach(t => t.classList.toggle('activo', t.dataset.v === v));
  $$('.vista').forEach(s => s.classList.toggle('activa', s.id === 'v-' + v));
  guardarLocal('pipoTab', v);
  window.scrollTo({ top: 0 });
}
$$('.tab').forEach(t => t.onclick = () => irA(t.dataset.v));
$$('[data-ir]').forEach(t => t.onclick = () => irA(t.dataset.ir));

// ---------- imágenes ----------
let imgCargada = null;
function dibujarPrevia(){
  const c=$('#previaImg'), x=c.getContext('2d');
  x.fillStyle='#000'; x.fillRect(0,0,240,240);
  if(!imgCargada) return;
  const iw=imgCargada.width, ih=imgCargada.height;
  const s = $('#recortar').checked ? Math.max(240/iw,240/ih) : Math.min(240/iw,240/ih);
  const w=iw*s, h=ih*s;
  x.imageSmoothingQuality='high';
  x.drawImage(imgCargada,(240-w)/2,(240-h)/2,w,h);
}
$('#archivo').onchange = e => {
  const f = e.target.files[0]; if(!f) return;
  const img = new Image();
  img.onload = () => { imgCargada = img; dibujarPrevia(); $('#subir').disabled = false; };
  img.src = URL.createObjectURL(f);
  if(!$('#nombre').value) $('#nombre').value = limpiar(f.name.replace(/\.[^.]+$/,'')).toLowerCase().replace(/[^a-z0-9_-]+/g,'_').slice(0,24);
};
$('#recortar').onchange = dibujarPrevia;
$('#subir').onclick = () => {
  let n = limpiar($('#nombre').value || 'imagen').toLowerCase().replace(/[^a-z0-9_-]+/g,'_').slice(0,24) || 'imagen';
  $('#subir').disabled = true; toast('Subiendo...');
  $('#previaImg').toBlob(async b => {
    const fd = new FormData(); fd.append('archivo', b, n+'.png');
    const r = await api('/api/subir','POST',fd);
    $('#subir').disabled = false;
    if(r && r.ok){ await api('/api/mostrar?img='+encodeURIComponent(n+'.png')); toast('¡Listo!'); cargarGaleria(); actualizar(); }
    else toast(r && r.error ? r.error : 'No se pudo subir');
  }, 'image/png');
};

async function cargarGaleria(){
  const lista = await api('/api/imagenes','GET'); if(!lista) return;
  const g = $('#galeria'); g.innerHTML='';
  const tarjeta = (n, contenido, borrable) => {
    const d=document.createElement('div'); d.className='foto'; d.dataset.n=n;
    d.innerHTML = contenido;
    const nom=document.createElement('span'); nom.textContent=n.replace(/\.png$/,''); d.appendChild(nom);
    const f=document.createElement('div'); f.className='fila';
    const ver=document.createElement('button'); ver.className='btn chico'; ver.textContent='Mostrar';
    ver.onclick=async()=>{ await api('/api/mostrar?img='+encodeURIComponent(n)); actualizar(); };
    f.appendChild(ver);
    if(borrable){
      const del=document.createElement('button'); del.className='btn chico'; del.textContent='🗑'; del.title='Borrar';
      del.onclick=async()=>{ if(confirm('¿Borrar '+n+'?')){ await api('/api/borrar?img='+encodeURIComponent(n)); cargarGaleria(); } };
      f.appendChild(del);
    }
    d.appendChild(f); g.appendChild(d);
  };
  tarjeta('logo','<div class="logoMini">PIPO</div>',false);
  lista.imagenes.forEach(i => tarjeta(i.n, `<img loading="lazy" alt="" src="${BASE}/img?n=${encodeURIComponent(i.n)}">`, true));
  actualizar();
}

const mmss = s => s >= 3600 ? `${Math.floor(s/3600)} h ${Math.floor(s/60)%60} min` : `${Math.floor(s/60)}:${String(s%60).padStart(2,'0')}`;

// ---------- temporizador ----------
$('#timerIniciar').onclick = async () => {
  const seg = (+$('#timerM').value || 0) * 60 + (+$('#timerS').value || 0);
  if (seg <= 0) { toast('Poné un tiempo'); return; }
  await api(`/api/timer?accion=iniciar&seg=${seg}&etiqueta=${encodeURIComponent(limpiar($('#timerE').value.trim()))}`); actualizar();
};
$('#timerCancelar').onclick = async () => { await api('/api/timer?accion=cancelar'); actualizar(); };

function itemVacio(ul, texto){ const li = document.createElement('li'); li.className = 'vacia'; li.textContent = texto; ul.appendChild(li); }

function actualizarTimer(T){
  if (!T) return;
  $('#timerEstado').textContent = T.activo ? (T.fin ? '⏰ ¡Terminó!' : `Faltan ${mmss(T.rest)}${T.etq ? ' · ' + T.etq : ''}`) : 'Sin temporizador';
  // mosaico "En curso" del inicio
  $('#tTool').classList.toggle('oculto', !T.activo);
  if (T.activo) { $('#tToolV').textContent = T.fin ? '¡Terminó!' : mmss(T.rest); $('#tToolD').textContent = '⏲️ ' + (T.etq || 'Temporizador'); }
}

// ---------- Día a día: dólar, clima por hora, listas y súper ----------
const peso = n => '$' + Math.round(n).toLocaleString('es-AR');
const ajuste = (k, v) => api(`/api/ajustes?${k}=${encodeURIComponent(v)}`);
['avDolar', 'alClima', 'super'].forEach(id => $('#' + id).onchange = e => ajuste(id, e.target.checked ? 1 : 0));
$('#dolUmbral').onchange = e => ajuste('dolUmbral', e.target.value);
$('#superDia').onchange = e => ajuste('superDia', e.target.value);
const util = q => api('/api/util?que=' + q);
$('#dolarMostrar').onclick = () => util('dolar');
$('#alertaMostrar').onclick = () => util('alerta');
$('#superMostrar').onclick = () => util('super');

async function lista(l, accion, extra = ''){
  const r = await api(`/api/lista?l=${l}&accion=${accion}${extra}`);
  if (r && !r.ok) toast(r.error || 'No se pudo');
  actualizar();
}
['compras', 'notas'].forEach(l => {
  const agregar = () => {
    const t = limpiar($(`#${l}Txt`).value.trim());
    if (!t) return;
    $(`#${l}Txt`).value = '';
    lista(l, 'agregar', '&t=' + encodeURIComponent(t));
  };
  $(`#${l}Agregar`).onclick = agregar;
  $(`#${l}Txt`).onkeydown = e => { if (e.key === 'Enter') agregar(); };
  $(`#${l}Mostrar`).onclick = () => lista(l, 'mostrar');
});
$('#comprasVaciar').onclick = () => { if (confirm('¿Vaciar la lista de compras?')) lista('compras', 'vaciar'); };

function pintarLista(id, l, items){
  const ul = $(id), firma = JSON.stringify(items);
  if (ul._firma === firma) return;            // no redibuja si no cambió (no molesta al escribir)
  ul._firma = firma; ul.innerHTML = '';
  if (!items.length) { itemVacio(ul, l === 'compras' ? 'La lista está vacía' : 'Nada anotado'); return; }
  items.forEach((t, i) => {
    const li = document.createElement('li'); const sp = document.createElement('span');
    sp.textContent = t; li.appendChild(sp);
    const b = document.createElement('button'); b.className = 'btn chico'; b.textContent = '✓';
    b.title = 'Listo (borrar)'; b.onclick = () => lista(l, 'borrar', '&i=' + i);
    li.appendChild(b); ul.appendChild(li);
  });
}

function actualizarUtil(U){
  if (!U) return;
  const quieto = el => document.activeElement !== el;
  // dólar
  $('#dolarVenta').textContent = U.dolarOk ? peso(U.venta) : '-';
  $('#dolarInfo').textContent = U.dolarOk ? `compra ${peso(U.compra)} · hace ${U.dolarMin} min` : 'Esperando datos...';
  $('#tDolar').textContent = U.dolarOk ? peso(U.venta) : '-';
  $('#tDolarD').textContent = U.dolarOk ? `compra ${peso(U.compra)}` : 'esperando...';
  [['#avDolar', U.avDolar], ['#alClima', U.alClima], ['#super', U.super]]
    .forEach(([id, v]) => { if (quieto($(id))) $(id).checked = v; });
  if (quieto($('#dolUmbral'))) $('#dolUmbral').value = U.dolUmbral;
  if (quieto($('#superDia'))) $('#superDia').value = U.superDia;
  if (U.superNombre) $('#superNombre').textContent = U.superNombre;
  // clima por hora
  const hs = $('#horas'), firma = JSON.stringify(U.horas);
  if (hs._firma !== firma) {
    hs._firma = firma; hs.innerHTML = '';
    U.horas.forEach((h, k) => {
      const d = document.createElement('div');
      d.innerHTML = `${k === 0 ? 'Ahora' : (h.h >= 0 ? h.h + ' h' : '+' + k + ' h')}<b>${Math.round(h.t)}°</b><span class="${h.ll >= 40 ? 'lluvia' : ''}">💧${h.ll}%</span>`;
      d.title = h.c; hs.appendChild(d);
    });
  }
  const al = $('#alertaTxt');
  al.textContent = U.alerta ? '⚠️ ' + U.alerta : (U.horas.length ? 'Sin alertas para las próximas horas' : 'Esperando el clima...');
  al.classList.toggle('nada', !U.alerta);
  if (U.horas.length > 1) {
    const ult = U.horas[U.horas.length - 1], maxLl = Math.max(...U.horas.map(h => h.ll));
    $('#tHoras').textContent = `${Math.round(U.horas[0].t)}° → ${Math.round(ult.t)}°`;
    $('#tAlerta').textContent = U.alerta || `lluvia máx. ${maxLl}%`;
  }
  // listas
  pintarLista('#comprasLista', 'compras', U.compras);
  pintarLista('#notasLista', 'notas', U.notas);
  $('#comprasCant').textContent = U.compras.length ? U.compras.length + (U.compras.length === 1 ? ' cosa' : ' cosas') : '';
  $('#notasCant').textContent = U.notas.length ? U.notas.length + (U.notas.length === 1 ? ' nota' : ' notas') : '';
  $('#tLista').textContent = U.compras.length || 'Vacía';
  $('#tListaD').textContent = U.compras.slice(0, 3).join(', ') || 'nada para comprar';
  $('#tNotas').textContent = U.notas.length || '0';
  $('#tNotasD').textContent = U.notas[0] || 'todo tranqui';
}


// =====================================================================
//  CHARLA CON PIPO: micrófono y voz del navegador + comandos fijos (sin IA)
// =====================================================================
const PALABRAS_CLAVE = ['pipo','pippo','bipo','pibo','pepo','pipou'];   // así suele entender Chrome "PIPO"
const SEGUNDOS_DE_CHARLA = 10;

const sinTildes = t => t.normalize('NFD').replace(/[̀-ͯ]/g, '').replace(/[¡¿]/g, '');
const esperar = ms => new Promise(r => setTimeout(r, ms));
const gv = (k, d) => leerLocal('pipoVoz_' + k, d);
const sv = (k, v) => guardarLocal('pipoVoz_' + k, v);

function anotar(quien, texto){
  const d = document.createElement('div');
  d.className = 'msg ' + quien; d.textContent = texto;
  $('#log').appendChild(d); $('#log').scrollTop = 1e9;
}
function ponerEstado(clase, texto){
  ['escuchando', 'pensando', 'hablando'].forEach(c => $('#previaVoz').classList.toggle(c, c === clase));
  $('#estadoVoz').textContent = texto;
}

// Avisos a PIPO (caras y globitos). No muestran error si falla.
function pipo(ruta, params){ fetch(BASE + ruta + (params ? '?' + new URLSearchParams(params) : ''), { method: 'POST' }).catch(() => {}); }
async function estadoPipo(){ try { const r = await fetch(BASE + '/api/estado'); return await r.json(); } catch (e) { return null; } }
const ACCIONES = {
  feliz: ['/api/humor', {h: 'feliz'}], triste: ['/api/humor', {h: 'triste'}], enojado: ['/api/humor', {h: 'enojado'}],
  sorprendido: ['/api/humor', {h: 'sorprendido'}], cansado: ['/api/humor', {h: 'cansado'}], dormir: ['/api/humor', {h: 'durmiendo'}],
  reloj: ['/api/modo', {m: 'reloj'}], juego: ['/api/modo', {m: 'juego'}], mascota: ['/api/modo', {m: 'mascota'}],
};
function separarEtiquetas(texto){
  const etiquetas = [...texto.matchAll(/\[(\w+)\]/g)].map(m => m[1].toLowerCase()).filter(e => ACCIONES[e]);
  const limpio = texto.replace(/\[\w+\]/g, '').replace(/[*_#`]/g, '').trim();
  return { limpio, etiquetas };
}

// ------------------------ COMANDOS FIJOS (sin IA) ----------------------
// Se busca un comando conocido; si no hay, PIPO contesta algo simple (no usa inteligencia artificial).
// Cada tarea acepta muchas formas de pedirla (vos, tú, infinitivo, con o sin "por favor"...).
const pesos = n => '$' + Math.round(n).toLocaleString('es-AR');
const unirY = xs => xs.length <= 1 ? (xs[0] || '') : xs.slice(0, -1).join(', ') + ' y ' + xs[xs.length - 1];
const SIN_PIPO = 'No encuentro a PIPO. ¿Está prendido y en el mismo wifi? [triste]';

// Saca muletillas y cortesías: "che pipo, ¿me podés anotar yerba por favor?" -> "anotar yerba"
const RELLENO = /^(?:pipo|pippo|bipo|pibo|pepo|oye|oi|che|hey|eh|ey|hola|bueno|dale|ok|okay|a ver|mira|escucha|porfa|porfis|por favor|me (?:podes|podrias|puedes|queres|quieres|harias)|(?:podes|podrias|puedes|queres|quieres|vas a|vos podes|tu puedes)|quiero que|necesito que|te pido que|me gustaria que|haceme el favor de|hace el favor de|hazme el favor de|ayudame a|ayudame)\b ?/;
function normalizar(texto){
  let p = sinTildes(texto.toLowerCase()).replace(/[.;:!?"]/g, ' ').replace(/,/g, ' , ').replace(/\b(por favor|porfa|porfis|gracias)\b/g, ' ').replace(/\s+/g, ' ').trim();
  let antes;
  do { antes = p; p = p.replace(/^, ?/, '').replace(RELLENO, '').trim(); } while (p !== antes);
  // las comas que quedan separan cosas ("yerba, leche y pan" -> "yerba y leche y pan")
  return p.replace(/ , (?:y |e )?/g, ' y ').replace(/ ,$/, '').replace(/\s+/g, ' ').trim();
}
function sacarRelleno(t){
  return t.replace(/^(a |en )?(la |mi )?lista( de (las )?compras| del super(mercado)?)?\s*/, '')
          .replace(/\s*(a|en|de|para) (la |mi )?lista( de (las )?compras| del super(mercado)?)?$/, '')
          .replace(/\s*(en|a) (las |mis )?notas$/, '')
          .replace(/^(que |de |el |la |los |las |un |una |unos |unas |algo de |un poco de |mas )+/, '').trim();
}
const separarCosas = t => sacarRelleno(t).split(/,| y | e /).map(x => sacarRelleno(x.trim())).filter(Boolean);

// Números escritos con palabras ("cinco minutos", "media hora")
const NUMS = { un: 1, uno: 1, una: 1, dos: 2, tres: 3, cuatro: 4, cinco: 5, seis: 6, siete: 7, ocho: 8, nueve: 9, diez: 10, once: 11, doce: 12,
  trece: 13, catorce: 14, quince: 15, veinte: 20, veinticinco: 25, treinta: 30, cuarenta: 40, cuarenta_y_cinco: 45, cincuenta: 50, sesenta: 60, noventa: 90 };
const numero = t => { t = t.replace(/ /g, '_'); return /^\d+([.,]\d+)?$/.test(t) ? parseFloat(t.replace(',', '.')) : NUMS[t]; };
const PAL_NUM = '(\\d+(?:[.,]\\d+)?|un|uno|una|dos|tres|cuatro|cinco|seis|siete|ocho|nueve|diez|once|doce|trece|catorce|quince|veinte|veinticinco|treinta|cuarenta y cinco|cuarenta|cincuenta|sesenta|noventa)';
// Duración en segundos ("en 10 minutos", "media hora", "1 hora y media"), o 0 si no hay
function duracion(p){
  let s = 0, m;
  if (/media hora/.test(p) && !/hora y media/.test(p)) s += 1800;
  if (/cuarto de hora/.test(p)) s += 900;
  if ((m = p.match(new RegExp(PAL_NUM + ' ?(horas?|hs|h)\\b')))) s += numero(m[1]) * 3600 + (/y media/.test(p) ? 1800 : 0);
  if ((m = p.match(new RegExp(PAL_NUM + ' ?(minutos?|min|mins)\\b')))) s += numero(m[1]) * 60;
  if ((m = p.match(new RegExp(PAL_NUM + ' ?(segundos?|seg|segs)\\b')))) s += numero(m[1]);
  return Math.round(s);
}
// Hora del día ("a las 18", "a las 6 y media de la tarde", "a las 18:30") -> "HH:MM", o null
function horaDelDia(p){
  const m = p.match(/a las? (\d{1,2}|una|dos|tres|cuatro|cinco|seis|siete|ocho|nueve|diez|once|doce)(?:[: ](\d{2}))?( y media| y cuarto| menos cuarto)?( de la (?:manana|tarde|noche)| pm| am)?/);
  if (!m) return null;
  let h = numero(m[1]), min = m[2] ? +m[2] : 0;
  if (m[3] === ' y media') min = 30; else if (m[3] === ' y cuarto') min = 15; else if (m[3] === ' menos cuarto') { h -= 1; min = 45; }
  if (/tarde|noche|pm/.test(m[4] || '') && h < 12) h += 12;
  return `${String(h % 24).padStart(2, '0')}:${String(min).padStart(2, '0')}`;
}
const sacarTiempo = t => t.replace(/\b(en|dentro de|por|de)? ?(\d+|un|una|media|dos|tres|cuatro|cinco|diez|quince|veinte|treinta)? ?(horas?|minutos?|min|segundos?|seg|cuarto de hora|hora y media)\b/g, ' ')
                          .replace(/\ba las? \S+( \d{2}\b)?( y media| y cuarto| menos cuarto)?( de la (manana|tarde|noche)| pm| am)?/g, ' ').replace(/\s+/g, ' ').trim();
const textoTiempo = s => s >= 3600 ? `${Math.floor(s / 3600)} hora${s >= 7200 ? 's' : ''}${s % 3600 ? ' y ' + Math.round((s % 3600) / 60) + ' minutos' : ''}`
                       : s >= 60 ? `${Math.round(s / 60)} minuto${s >= 120 ? 's' : ''}` : `${s} segundos`;

// Verbos (vos / tú / infinitivo / con pronombre)
const V_ANOTAR   = '(?:anota|anotame|anotalo|anotar|anotes|apunta|apuntame|apuntar|agrega|agregame|agregale|agregar|agregues|sumale|suma a|escribi|escribime|escribe|escribir|guarda|guardame|guardar|mete|metele|meter|pone|poneme|pon|ponme|poner)';
const V_RECORDAR = '(?:recordame|recuerdame|recordarme|recorda|acordate|acordame|acuerdate|no te olvides|no olvides|no me dejes olvidar|tene en cuenta|ten en cuenta)';
const V_SACAR    = '(?:saca|sacale|sacar|quita|quitale|quitar|borra|borrale|borrar|elimina|eliminar|tacha|tachar|tachame)';
const V_VACIAR   = '(?:borra|borrar|vacia|vaciar|limpia|limpiar|elimina|eliminar|resetea|reinicia)';
const V_MOSTRAR  = '(?:mostrame|muestrame|mostra|muestra|mostrar|pone|poneme|pon|ponme|poner|cambia a|pasa a|activa|quiero ver)';
const V_LEER     = '(?:leeme|lee|leer|decime|dime|deci|pasame|pasa|mostrame|muestrame|mostra|repasa|repasame|contame|cuentame)';

// Colores de ojos que entiende (en singular; también acepta plurales: "rojos", "azules")
const COLORES = {
  celeste: '00e6ff', 'de siempre': '00e6ff', original: '00e6ff', normal: '00e6ff', 'el de antes': '00e6ff',
  azul: '2f6bff', turquesa: '00d6b4', cian: '00e6ff', aqua: '00e6ff',
  verde: '2ee66b', 'verde manzana': '9be22e', lima: 'b8f22a', esmeralda: '10c878',
  amarillo: 'ffd60a', dorado: 'ffc23a', oro: 'ffc23a',
  naranja: 'ff8c1a', anaranjado: 'ff8c1a', 'naranja fuerte': 'ff6a00',
  rojo: 'ff3b3b', bordo: 'c0213a', coral: 'ff6f61',
  rosa: 'ff4fa0', rosado: 'ff7ab8', 'rosa claro': 'ff9fcf', fucsia: 'ff2bb3', magenta: 'ff2bd6',
  violeta: 'a66bff', morado: '9a4dff', lila: 'c39bff', purpura: '8f3bff',
  blanco: 'f2f2f2', gris: '9aa3ad', plateado: 'c9d1d9',
};
const COLOR_RE = new RegExp('\\b(' + [...Object.keys(COLORES).sort((a, b) => b.length - a.length).map(k => k + '(?:es|s)?'),
  'al azar', 'cualquiera', 'sorprendeme', 'otro color', 'aleatorio'].join('|') + ')\\b');

async function comandosFijos(pregunta){
  const p = normalizar(pregunta);
  if (!p) return null;
  let m;

  // ---------- aviso con tiempo: "recordame en 20 minutos que saque la ropa" -> temporizador con etiqueta ----------
  const reAviso = new RegExp('^(?:' + V_RECORDAR.slice(3, -1) + '|avisame|avisarme|avisa)\\b');
  if (reAviso.test(p) && (duracion(p) || horaDelDia(p))) {
    let seg = duracion(p);
    const hora = horaDelDia(p);
    if (!seg && hora) {                                   // "a las 18:30": cuánto falta desde ahora
      const [hh, mm] = hora.split(':').map(Number), a = new Date(), objetivo = new Date(a);
      objetivo.setHours(hh, mm, 0, 0);
      if (objetivo <= a) objetivo.setDate(objetivo.getDate() + 1);
      seg = Math.round((objetivo - a) / 1000);
    }
    const texto = sacarTiempo(p.replace(reAviso, '')).replace(/^(que|de|para) /, '').trim().slice(0, 20);
    pipo('/api/timer', { accion: 'iniciar', seg, etiqueta: texto });
    return (hora ? `Va, a las ${hora} te aviso` : `Va, te aviso en ${textoTiempo(seg)}`) + (texto ? ': ' + texto : '') + '. [feliz]';
  }

  // ---------- temporizador ----------
  if (/\b(timer|temporizador|cronometro|cuenta regresiva)\b/.test(p) && new RegExp('^(?:para|pausa|frena|cancela|cancelar|apaga|apagar|saca|deten|corta|termina|quita|borra)').test(p)) {
    pipo('/api/timer', { accion: 'cancelar' });
    return 'Listo, cancelé el temporizador.';
  }
  if (/\b(timer|temporizador|cronometro|cuenta regresiva)\b|^(?:conta|contame|cuenta|medime|mide|avisame cuando pasen) /.test(p)) {
    const seg = duracion(p);
    if (seg > 0) {
      const pm = sacarTiempo(p).match(/\bpara (?:los |las |el |la |la |mi |mis )?([a-z ]{2,20})$/);
      const etiqueta = pm ? pm[1].trim() : '';
      pipo('/api/timer', { accion: 'iniciar', seg, etiqueta });
      return `Arranqué un temporizador de ${textoTiempo(seg)}${etiqueta ? ' para ' + etiqueta : ''}. [feliz]`;
    }
    if (/\b(timer|temporizador)\b/.test(p)) return '¿De cuánto tiempo? Por ejemplo: "pon un timer de 10 minutos".';
  }

  // ---------- color de ojos: "poné los ojos rojos", "cambiá el color a violeta" ----------
  const cDicho = p.match(COLOR_RE);
  if (cDicho && (/\b(ojos?|ojitos|color|colores)\b/.test(p) || /^(?:ponete|ponte|vestite|pintate|cambia|cambiate|cambialos|pone|pon|poneme|quiero|dale)\b/.test(p))) {
    let clave = cDicho[1];
    if (/^(al azar|azar|cualquiera|sorprendeme|otro color|otro|aleatorio)$/.test(clave)) {
      const lindos = ['azul', 'turquesa', 'verde', 'lima', 'amarillo', 'naranja', 'rojo', 'rosa', 'fucsia', 'violeta', 'lila', 'dorado'];
      clave = lindos[Math.floor(Math.random() * lindos.length)];
    }
    const singular = COLORES[clave] ? clave : COLORES[clave.replace(/es$/, '')] ? clave.replace(/es$/, '') : clave.replace(/s$/, '');
    const hex = COLORES[singular];
    if (hex) {
      pipo('/api/color', { c: hex });
      if (/^(de siempre|original|normal|el de antes)$/.test(singular)) return 'Listo, volví a mis ojos celestes de siempre. [feliz]';
      return `Listo, ahora tengo los ojos color ${singular}. ¿Cómo me quedan? [feliz]`;
    }
  }

  // ---------- pantalla y humor ----------
  if (new RegExp('^' + V_MOSTRAR + ' (?:el |la )?(?:reloj|hora en (?:la )?pantalla)|^modo reloj|^reloj$').test(p)) { pipo('/api/modo', { m: 'reloj' }); return 'Va, aquí tienes el reloj.'; }
  if (/^(?:quiero jugar|vamos a jugar|juguemos|a jugar|modo juego|pone el juego|pon el juego|poneme el juego|abri el juego|flappy)/.test(p)) { pipo('/api/modo', { m: 'juego' }); return 'Dale, a jugar. Toca Volar en el panel o la barra espaciadora.'; }
  if (/^(?:modo mascota|volve|volve a la normalidad|mostrame tu cara|muestrame tu cara|mostra tu cara|tu cara|tus ojos|mostrame tus ojos|sali del (?:reloj|juego))/.test(p)) { pipo('/api/modo', { m: 'mascota' }); return 'Aquí estoy de nuevo. [feliz]'; }
  if (/^(?:a dormir|anda a dormir|andate a dormir|vete a dormir|ve a dormir|dormite|duermete|dormi|duerme|hora de dormir|buenas noches|descansa|apagate|a la cama)\b/.test(p)) {
    pipo('/api/humor', { h: 'durmiendo' }); return 'Buenas noches. Me voy a recargar un rato. [dormir]';
  }
  if (/^(?:despertate|despierta|desperta|despertar|arriba|levantate|levantarse|buen dia|buenos dias|hora de despertar)\b/.test(p)) {
    pipo('/api/humor', { h: 'feliz' }); return 'Buen día. Aquí estoy, listo para lo que venga. [feliz]';
  }
  if (/^(?:ponete|ponte|estas|sonrei|sonrie|alegrate|alegrate un poco|se feliz|ponete contento|ponte contento)\b.*\b(feliz|contento|alegre|sonri|sonrie)/.test(p) || /^(?:sonrei|sonrie)$/.test(p)) {
    pipo('/api/humor', { h: 'feliz' }); return 'Ahí va mi mejor cara. [feliz]';
  }
  if (/\b(te quiero|te amo|te adoro|sos (?:un |el )?(?:genio|genial|lo mas|crack|groso|el mejor)|eres (?:un |el )?(?:genio|genial|lo mas|el mejor)|buen robot|que buen robot|mimo|caricia|abrazo)\b/.test(p)) {
    pipo('/api/mimo'); return 'Gracias, me hiciste el día. Tú también eres genial. [feliz]';
  }

  // ---------- brillo ----------
  if (/\bbrillo\b|\b(?:mas|menos) (?:luz|brillante)\b|\bpantalla (?:mas|menos) (?:fuerte|brillante|oscura)\b/.test(p)) {
    const e = await estadoPipo(); if (!e) return SIN_PIPO;
    let v = e.brillo, pc;
    if ((m = p.match(/(\d{1,3}) ?(%|por ?ciento)/))) pc = Math.min(100, +m[1]);
    else if (/(maximo|full|todo|a tope)/.test(p)) pc = 100;
    else if (/(minimo|lo mas bajo)/.test(p)) pc = 5;
    if (pc !== undefined) v = Math.round(pc * 2.55);
    else if (/(baja|bajale|menos|oscur|bajo)/.test(p)) v -= 60;
    else if (/(subi|sube|subile|aumenta|mas|alto|fuerte)/.test(p)) v += 60;
    else return `El brillo está al ${Math.round(e.brillo / 2.55)} por ciento.`;
    v = Math.max(10, Math.min(255, v));
    pipo('/api/brillo', { v });
    return `Listo, brillo al ${Math.round(v / 2.55)} por ciento.`;
  }

  // ---------- notas y lista de compras: vaciar ----------
  if (new RegExp('^' + V_VACIAR + ' (?:toda |todas |todo )?(?:las |mis )?notas').test(p)) {
    pipo('/api/lista', { l: 'notas', accion: 'vaciar' }); return 'Listo, borré todas las notas.';
  }
  if (new RegExp('^' + V_VACIAR + ' (?:toda |todo )?(?:la |mi )?(?:lista|compras)').test(p) || /^ya compre todo/.test(p)) {
    pipo('/api/lista', { l: 'compras', accion: 'vaciar' }); return 'Listo, la lista de compras quedó vacía.';
  }

  // ---------- notas: terminar una ("ya hice lo del dentista") ----------
  if ((m = p.match(/^(?:ya hice|ya termine|ya llame a|ya llame al|ya mande|ya pague|listo lo de(?:l)?|hecho lo de(?:l)?|borra la nota|saca la nota|tacha la nota|elimina la nota) (?:lo de(?:l)? |la de(?:l)? |de(?:l)? |de la |el |la )?(.+?)(?: de las notas)?$/))) {
    const e = await estadoPipo(); if (!e || !e.util) return SIN_PIPO;
    const buscado = sacarRelleno(m[1]);
    const i = e.util.notas.findIndex(x => sinTildes(x.toLowerCase()).includes(buscado) || buscado.includes(sinTildes(x.toLowerCase())));
    if (i >= 0) { pipo('/api/lista', { l: 'notas', accion: 'borrar', i }); return `Genial, saqué "${e.util.notas[i]}" de las notas. [feliz]`; }
    if (/nota/.test(p)) return `No encontré ninguna nota sobre ${buscado}.`;
  }

  // ---------- lista de compras: sacar ("ya compré la yerba") ----------
  if ((m = p.match(new RegExp('^(?:ya compre|ya tengo|ya hay|ya no hace falta|ya no necesito|no hace falta|' + V_SACAR.slice(3, -1) + ') (.+?)(?: de la lista.*| de las compras)?$'))) && !/^(la |mi )?(lista|notas?)$/.test(m[1])) {
    const e = await estadoPipo(); if (!e || !e.util) return SIN_PIPO;
    const buscado = sacarRelleno(m[1]);
    const i = e.util.compras.findIndex(x => sinTildes(x.toLowerCase()).includes(buscado) || buscado.includes(sinTildes(x.toLowerCase())));
    if (i >= 0) { pipo('/api/lista', { l: 'compras', accion: 'borrar', i }); return `Hecho, saqué ${e.util.compras[i]} de la lista. [feliz]`; }
    const j = e.util.notas.findIndex(x => sinTildes(x.toLowerCase()).includes(buscado));
    if (j >= 0) { pipo('/api/lista', { l: 'notas', accion: 'borrar', i: j }); return `Hecho, saqué "${e.util.notas[j]}" de las notas. [feliz]`; }
    return `No encontré ${buscado} en la lista.`;
  }

  // ---------- notas: agregar ("anotá que…", "recordame que…", "tengo que llamar a Juan") ----------
  const reNota = new RegExp('^(?:' + V_ANOTAR.slice(3, -1) + ')(?: (?:en|a) (?:las |mis )?notas)? (?:una nota |la nota |nota )?que (.+)$|^(?:' + V_ANOTAR.slice(3, -1) + ') (?:una |la )?nota:? (.+)$|^(?:' +
                            V_RECORDAR.slice(3, -1) + ') (?:que |de )?(.+)$|^nota:? (.+)$|^(?:tengo|tenemos) que (?!comprar)(.+)$');
  if ((m = p.match(reNota))) {
    const nota = (m[1] || m[2] || m[3] || m[4] || (m[5] ? 'tengo que ' + m[5] : '')).replace(/^que /, '').trim();
    if (/^(?:tengo|tenemos|hay) que comprar (.+)$/.test(nota)) {
      const cosas = separarCosas(nota.replace(/^(?:tengo|tenemos|hay) que comprar /, ''));
      cosas.forEach(c => pipo('/api/lista', { l: 'compras', accion: 'agregar', t: c.slice(0, 46) }));
      return `Listo, agregué ${unirY(cosas)} a la lista. [feliz]`;
    }
    if (!nota) return '¿Qué quieres que anote?';
    pipo('/api/lista', { l: 'notas', accion: 'agregar', t: nota.slice(0, 46) });
    return `Listo, lo anoté: ${nota}. [feliz]`;
  }

  // ---------- lista de compras: agregar ----------
  const reCompra = new RegExp('^(?:(?:tengo|tenemos|hay) que comprar|necesito comprar|necesitamos comprar|hay que reponer|compra|compra |comprame|comprar|falta|faltan|se acabo|se acabaron|se termino|se terminaron|no (?:queda|quedan|hay mas|hay) ) ?(.+)$');
  const reAnotar = new RegExp('^(?:' + V_ANOTAR.slice(3, -1) + ') (.+)$');
  if ((m = p.match(reCompra)) || ((m = p.match(reAnotar)) && (/\b(lista|compras|super)\b/.test(p) || /^(?:anota|anotame|anotalo|anotar|anotes|apunta|apuntame|apuntar|agrega|agregame|agregale|agregar|agregues)\b/.test(p)))) {
    const cosas = separarCosas(m[1]);
    if (!cosas.length) return '¿Qué agrego a la lista?';
    cosas.forEach(c => pipo('/api/lista', { l: 'compras', accion: 'agregar', t: c.slice(0, 46) }));
    return `Listo, agregué ${unirY(cosas)} a la lista. [feliz]`;
  }

  // ---------- leer la lista de compras ----------
  if (/\blista\b/.test(p) && !/\b(notas?)\b/.test(p) && (new RegExp('^' + V_LEER + '\\b').test(p) || /\b(que|cual|cuales|como|hay|tenemos|tengo|tienes|tenes)\b/.test(p) || /^(?:la |mi )?lista( de (las )?compras)?$/.test(p))
      || /\bque (?:tengo|hay|tenemos|necesito|necesitamos|me falta|nos falta|falta|hace falta) (?:que |para )?comprar\b|\bque compro\b|\bque traigo del super\b/.test(p)) {
    const e = await estadoPipo(); if (!e || !e.util) return SIN_PIPO;
    const c = e.util.compras;
    pipo('/api/lista', { l: 'compras', accion: 'mostrar' });
    return c.length ? `En la lista tienes ${unirY(c)}.` : 'La lista de compras está vacía. [feliz]';
  }

  // ---------- leer las notas ----------
  if (/\bnotas?\b|anotad[oa]s?|\bpendientes?\b|\bque (?:tengo|tenia|habia|tenemos) que hacer\b|\bde que me (?:tenia|tengo) que acordar\b|\bque me (?:tenias|tienes|tenes) que recordar\b|\bque (?:te )?(?:pedi|dije) que (?:anotaras|anotes|recordaras)\b/.test(p)) {
    const e = await estadoPipo(); if (!e || !e.util) return SIN_PIPO;
    const n = e.util.notas;
    pipo('/api/lista', { l: 'notas', accion: 'mostrar' });
    return n.length ? `Tienes ${n.length === 1 ? 'una nota' : n.length + ' notas'}: ${unirY(n)}.` : 'No tienes nada anotado. Todo tranqui. [feliz]';
  }

  // ---------- dólar ----------
  if (/\b(dolar|dolares|blue|cotizacion|verde)\b/.test(p) && !/\b(color|ojos|semaforo)\b/.test(p)) {
    const e = await estadoPipo(); if (!e || !e.util) return SIN_PIPO;
    if (!e.util.dolarOk) return 'Todavía no tengo el precio del dólar, dame un minuto.';
    pipo('/api/util', { que: 'dolar' });
    return `El blue está a ${pesos(e.util.venta)} para la venta y ${pesos(e.util.compra)} para la compra.`;
  }

  // ---------- hora y fecha ----------
  if (/\bque hora (?:es|son)\b|\b(?:decime|dime|sabes|me decis|me dices) la hora\b|^(?:la )?hora$|\bhora es\b/.test(p)) {
    const a = new Date();
    return `Son las ${a.getHours()} y ${String(a.getMinutes()).padStart(2, '0')}.`;
  }
  if (/\bque (?:dia|fecha) (?:es|estamos|es hoy)\b|\b(?:dia|fecha) de hoy\b|\ba cuanto estamos\b|\bque dia es\b/.test(p)) {
    const a = new Date();
    return `Hoy es ${a.toLocaleDateString('es-AR', { weekday: 'long', day: 'numeric', month: 'long' })}.`;
  }

  // ---------- clima ----------
  if (/\b(clima|temperatura|llueve|llover|lluvia|llovizna|frio|calor|paraguas|campera|chaqueta|parka|abrigo|pronostico|grados)\b|\bel tiempo\b|\bque tiempo hace\b/.test(p) && !/\b(por que|explica|que es|cuanto tiempo|a tiempo)\b/.test(p)) {
    const e = await estadoPipo(); if (!e) return SIN_PIPO;
    if (!e.climaOk) return 'Todavía no sé el clima, dame un minuto.';
    const c = e.clima.toLowerCase();
    const llueve = /lluvia|llovizna|tormenta/.test(c);
    const como = /despejado|nublado|variable/.test(c) ? `está ${c}` : `hay ${c}`;
    const alerta = e.util && e.util.alerta ? ' ' + e.util.alerta + '.' : (llueve ? '' : ' Por ahora no viene lluvia.');
    return `Hace ${Math.round(e.temp)} grados y ${como}.${alerta}`;
  }

  return null;     // no es un comando
}

// ------------------------- charla simple (sin IA) -----------------------
let nChiste = 0;
const CHISTES = [
  '¿Sabes por qué los robots nunca se pierden? ¡Porque siempre siguen el circuito! [feliz]',
  'Iba a contarte un chiste de electricidad, pero no tuvo corriente. [cansado]',
  'Mi comida favorita son los microchips con dip. [feliz]',
  'Le pregunté a la impresora 3D cómo estaba y me dijo: tranqui, capa por capa. [sorprendido]',
];
function charlaSimple(pregunta){
  const p = sinTildes(pregunta.toLowerCase());
  if (/chiste/.test(p)) return CHISTES[(nChiste++) % CHISTES.length];
  if (/\b(hola|como andas|como estas|que onda|que tal)\b/.test(p)) return 'Hola. Todo tranqui por aquí, pensando ideas. ¿En qué te ayudo? [feliz]';
  if (/\b(gracias|genial|buenisimo)\b/.test(p)) return 'De nada, para eso estoy. [feliz]';
  if (/\b(quien sos|quien eres|como te llamas|que sos|que eres)\b/.test(p)) return 'Soy PIPO, un robot mascota de escritorio. Te ayudo con la lista, las notas, el clima, el dólar y el temporizador. [feliz]';
  if (/\b(que (?:sabes|podes|puedes) hacer|ayuda|comandos)\b/.test(p)) return 'Puedo anotar cosas, armar la lista de compras, decirte el clima y el dólar, poner un temporizador, cambiar mis ojos y mi cara. [feliz]';
  return 'Eso todavía no lo sé hacer. Prueba con la lista, las notas, el clima, el dólar o un temporizador. [sorprendido]';
}

// -------------------------------- VOZ ----------------------------------
let voces = [];
function cargarVoces(){
  if (!window.speechSynthesis) return;
  voces = speechSynthesis.getVoices().filter(v => v.lang.toLowerCase().startsWith('es'));
  const region = { 'es-MX': 0, 'es-US': 0, 'es-419': 1, 'es-CO': 1, 'es-ES': 2 };
  const orden = v => (/natural|online/i.test(v.name) ? 0 : 10) + (region[v.lang] ?? 3);
  voces.sort((a, b) => orden(a) - orden(b));
  const sel = $('#vVoz'), elegida = gv('voz', '');
  sel.innerHTML = '';
  voces.forEach(v => { const o = document.createElement('option'); o.value = v.name; o.textContent = `${v.name} (${v.lang})`; sel.appendChild(o); });
  if (!voces.length){ const o = document.createElement('option'); o.textContent = 'No hay voces en español'; sel.appendChild(o); }
  if (elegida && voces.some(v => v.name === elegida)) sel.value = elegida;
}
if (window.speechSynthesis) { speechSynthesis.onvoiceschanged = cargarVoces; cargarVoces(); }

const ESTILOS = { tierno: [1.15, 0.97], robotito: [1.8, 1.05], normal: [1.1, 1] };
function mostrarAjustesVoz(){ $('#vTonoV').textContent = $('#vTono').value; $('#vVelV').textContent = $('#vVel').value; }
function aplicarEstilo(nombre){
  if (ESTILOS[nombre]) { [$('#vTono').value, $('#vVel').value] = ESTILOS[nombre]; }
  sv('estilo', nombre); sv('tono', $('#vTono').value); sv('vel', $('#vVel').value); mostrarAjustesVoz();
}
$('#vEstilo').value = gv('estilo', 'tierno');
$('#vTono').value = gv('tono', ESTILOS.tierno[0]); $('#vVel').value = gv('vel', ESTILOS.tierno[1]);
mostrarAjustesVoz();
$('#vVoz').onchange = e => sv('voz', e.target.value);
$('#vEstilo').onchange = e => aplicarEstilo(e.target.value);
$('#vTono').oninput = $('#vVel').oninput = () => { $('#vEstilo').value = 'propio'; aplicarEstilo('propio'); };

// ---- voz del navegador ----
let audioCtx = null;
function contextoAudio(){ try { audioCtx = audioCtx || new (window.AudioContext || window.webkitAudioContext)(); audioCtx.resume(); } catch (e) {} return audioCtx; }
function prepararVoz(texto){
  const n = Math.max(1, texto.split(/\s+/).length);
  return { dur: n / 2.6 / (parseFloat($('#vVel').value) || 1), play: () => decirNavegador(texto) };
}
function decirNavegador(texto){
  return new Promise(resolve => {
    if (!texto || !window.speechSynthesis){ resolve(); return; }
    const u = new SpeechSynthesisUtterance(texto);
    const v = voces.find(x => x.name === $('#vVoz').value);
    if (v){ u.voice = v; u.lang = v.lang; } else u.lang = 'es-AR';
    u.rate = parseFloat($('#vVel').value) || 0.97; u.pitch = parseFloat($('#vTono').value) || 1.15;
    u.onend = resolve; u.onerror = resolve;
    speechSynthesis.cancel(); speechSynthesis.speak(u);
  });
}
async function decir(texto){ await prepararVoz(texto).play(); }
async function hablar(texto){
  // globitos en PIPO al ritmo de la voz
  const palabras = sinTildes(texto).split(/\s+/).filter(Boolean);
  const pedazos = []; let actual = '';
  for (const p of palabras){
    if ((actual + ' ' + p).trim().length > 56){ pedazos.push(actual); actual = p; } else actual = (actual + ' ' + p).trim();
  }
  if (actual) pedazos.push(actual);
  const voz = prepararVoz(texto);
  let seguir = true;
  (async () => {
    for (const p of pedazos){
      if (!seguir) break;
      const seg = Math.max(2, Math.round(voz.dur * p.split(' ').length / palabras.length));
      pipo('/api/voz', { estado: 'hablando', texto: p, seg });
      await esperar(seg * 1000);
    }
  })();
  await voz.play();
  seguir = false;
}
$('#vProbar').onclick = async () => {
  const b = $('#vProbar'); if (b.disabled) return;
  b.disabled = true; contextoAudio();
  try { await hablar('Hola, soy PIPO. Así sueno. ¿Qué hacemos hoy?'); } finally { b.disabled = false; }
};

// ---------------------- responder (por voz o escrito) -------------------
let ocupado = false;
async function responder(pregunta, porVoz){
  ocupado = true;
  ponerEstado('pensando', 'Pensando...');
  pipo('/api/voz', { estado: 'pensando' });
  const fijo = await comandosFijos(pregunta);
  if (fijo) anotar('sis', '⚡ comando (sin IA)');
  const respuesta = fijo ?? charlaSimple(pregunta);
  const { limpio, etiquetas } = separarEtiquetas(respuesta);
  anotar('pipo', limpio);
  ponerEstado('hablando', 'Hablando...');
  await hablar(limpio);
  for (const e of etiquetas){ const [ruta, params] = ACCIONES[e]; pipo(ruta, params); }
  ignorarHasta = Date.now() + 700;          // descarta el eco de su propia voz
  ocupado = false;
  setTimeout(actualizar, 400);
  pipo('/api/voz', { estado: 'fin' });
  ponerEstado('', escuchando ? 'Decí "PIPO" y lo que necesitás' : 'Tocá el micrófono para que te escuche');
}
async function enviarEscrito(){
  const t = $('#escribir').value.trim(); if (!t || ocupado) return;
  $('#escribir').value = ''; contextoAudio();
  anotar('yo', t);
  await responder(t, false);
}
$('#escribirEnviar').onclick = enviarEscrito;
$('#escribir').onkeydown = e => { if (e.key === 'Enter') enviarEscrito(); };
$$('#ejemplos button').forEach(b => b.onclick = () => { $('#escribir').value = b.textContent; enviarEscrito(); });

// ------------------------------ escuchar --------------------------------
const Reconocimiento = window.SpeechRecognition || window.webkitSpeechRecognition;
const MIC_POSIBLE = !!Reconocimiento && window.isSecureContext;
let rec = null, escuchando = false, ignorarHasta = 0, charlandoHasta = 0, timerCharla = null;

function buscarPalabraClave(frase){
  const palabras = frase.toLowerCase().match(/[\wáéíóúñü]+/g) || [];
  for (let i = 0; i < Math.min(3, palabras.length); i++){
    if (PALABRAS_CLAVE.includes(sinTildes(palabras[i]))) return palabras.slice(i + 1).join(' ');
  }
  return null;
}
function empezarCharla(){
  charlandoHasta = Date.now() + SEGUNDOS_DE_CHARLA * 1000;
  ponerEstado('escuchando', 'Te escucho...');
  pipo('/api/voz', { estado: 'escuchando' });
  clearTimeout(timerCharla);
  timerCharla = setTimeout(() => {
    if (Date.now() < charlandoHasta || ocupado) return;
    charlandoHasta = 0;
    pipo('/api/voz', { estado: 'fin' });
    if (escuchando) ponerEstado('', 'Decí "PIPO" y lo que necesitás');
  }, SEGUNDOS_DE_CHARLA * 1000 + 200);
}
async function alEscuchar(frase){
  if (ocupado || !frase || Date.now() < ignorarHasta) return;
  const enCharla = Date.now() < charlandoHasta;      // dijo "PIPO" solo y está por decir algo
  const resto = buscarPalabraClave(frase);
  if (resto === null && !enCharla) return;          // sin "PIPO" no responde
  charlandoHasta = 0; clearTimeout(timerCharla);
  const pregunta = (resto !== null ? resto : frase).trim();
  anotar('yo', frase);
  if (!pregunta){ ocupado = true; ponerEstado('hablando', 'Hablando...'); await decir('¿Sí?'); ocupado = false; ignorarHasta = Date.now() + 500; empezarCharla(); return; }
  await responder(pregunta, true);
}
function crearReconocimiento(){
  const r = new Reconocimiento();
  r.lang = 'es-AR'; r.continuous = true; r.interimResults = false;
  r.onresult = ev => { for (let i = ev.resultIndex; i < ev.results.length; i++) if (ev.results[i].isFinal) alEscuchar(ev.results[i][0].transcript.trim()); };
  r.onend = () => { if (escuchando) setTimeout(() => { try { rec.start(); } catch (e) {} }, 250); };
  r.onerror = ev => {
    if (ev.error === 'not-allowed' || ev.error === 'service-not-allowed'){
      anotar('sis', 'Chrome no deja usar el micrófono. Tocá el candado de la barra de direcciones y permitilo.');
      detenerEscucha();
    } else if (ev.error === 'network') anotar('sis', 'El reconocimiento de voz necesita internet.');
  };
  return r;
}
function empezarEscucha(){
  contextoAudio();
  rec = rec || crearReconocimiento();
  escuchando = true;
  $('#mic').classList.add('on'); $('#mic').textContent = '⏹'; $('#mic').title = 'Apagar el micrófono';
  try { rec.start(); } catch (e) {}
  ponerEstado('', 'Decí "PIPO" y lo que necesitás');
}
function detenerEscucha(){
  escuchando = false; clearTimeout(timerCharla); charlandoHasta = 0;
  try { rec && rec.stop(); } catch (e) {}
  $('#mic').classList.remove('on'); $('#mic').textContent = '🎤'; $('#mic').title = 'Prender el micrófono';
  if (!ocupado) { ponerEstado('', 'Tocá el micrófono para que te escuche'); pipo('/api/voz', { estado: 'fin' }); }
}
function ayudaMicrofono(){
  const origenes = [...new Set([location.origin.startsWith('http') ? location.origin : 'http://pipo.local', 'http://pipo.local'])].join(',');
  const box = $('#ayudaMic');
  box.innerHTML = !Reconocimiento
    ? '🎤 Este navegador no tiene reconocimiento de voz. Usá <b>Google Chrome</b> (en la compu o en el celu). Mientras, podés escribirle.'
    : `🔒 <b>Chrome solo presta el micrófono a páginas seguras</b>, y PIPO usa una dirección común (http). Se arregla una sola vez:
       <ol>
         <li>Abrí una pestaña nueva, pegá esto arriba (donde escribís las páginas) y apretá Enter: <code>chrome://flags/#unsafely-treat-insecure-origin-as-secure</code> <button class="btn chico" data-copiar="chrome://flags/#unsafely-treat-insecure-origin-as-secure">Copiar</button></li>
         <li>Se abre una página en inglés con una opción en amarillo. En su cuadro de texto escribí: <code>${origenes}</code> <button class="btn chico" data-copiar="${origenes}">Copiar</button></li>
         <li>A la derecha de esa opción cambiá <b>Disabled</b> por <b>Enabled</b> y tocá el botón azul <b>Relaunch</b> (Chrome se reinicia solo).</li>
         <li>Volvé acá, tocá el micrófono y elegí <b>"Permitir"</b>. En el celu es igual, desde Chrome.</li>
       </ol>
       Mientras tanto, podés <b>escribirle</b>: te responde con voz igual.`;
  box.classList.remove('oculto');
  box.querySelectorAll('[data-copiar]').forEach(b => b.onclick = () => {
    navigator.clipboard?.writeText(b.dataset.copiar).then(() => toast('Copiado'), () => toast('Seleccionalo y copialo a mano'));
  });
}
if (!MIC_POSIBLE) { $('#mic').classList.add('bloqueado'); $('#mic').textContent = '🔒'; $('#estadoVoz').textContent = 'Micrófono bloqueado: tocá el candado'; }
$('#mic').onclick = () => {
  if (!MIC_POSIBLE) { ayudaMicrofono(); return; }
  if (escuchando) detenerEscucha(); else empezarEscucha();
};
anotar('sis', MIC_POSIBLE ? 'Prendé el micrófono y hablale empezando con "PIPO...", o escribile abajo.' : 'Escribile abajo. Para hablarle con la voz tocá el 🔒.');

irA(leerLocal('pipoTab', 'inicio'));
cargarGaleria();
setInterval(actualizar, 2000);
</script>
</body>
</html>
)PIPO";
