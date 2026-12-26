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
<meta name="theme-color" content="#040507">
<title>PIPO</title>
<link rel="icon" type="image/svg+xml" href="data:image/svg+xml,<svg xmlns='http://www.w3.org/2000/svg' viewBox='0 0 64 64'><rect width='64' height='64' rx='14' fill='%230b0e13'/><rect x='12' y='18' width='16' height='26' rx='6' fill='%2322d3ee'/><rect x='36' y='18' width='16' height='26' rx='6' fill='%2322d3ee'/></svg>">
<style>
  :root{
    --bg:#040507; --surf:#0d1016; --surf2:#141922; --surf3:#1c222d; --line:rgba(255,255,255,.08); --line2:rgba(255,255,255,.15);
    --txt:#f4f6fb; --mut:#8b93a7; --ok:#30d158; --mal:#ff5a5a; --rosa:#e83e83;
    --ojo:#00e6ff; --acc:#00e6ff; --acc-t:#041217; --r:22px;
  }
  *{box-sizing:border-box}
  html{-webkit-text-size-adjust:100%;color-scheme:dark}
  body{margin:0;background:var(--bg);color:var(--txt);font:15px/1.5 system-ui,-apple-system,"Segoe UI",Roboto,sans-serif;
       background-image:radial-gradient(60rem 26rem at 50% -8rem,color-mix(in srgb,var(--ojo) 11%,transparent),transparent 70%);background-repeat:no-repeat}
  button,input,select{font:inherit;color:inherit}
  button{-webkit-tap-highlight-color:transparent}
  :focus-visible{outline:2px solid var(--acc);outline-offset:2px}
  .oculto{display:none!important}
  .i{width:20px;height:20px;fill:none;stroke:currentColor;stroke-width:2;stroke-linecap:round;stroke-linejoin:round;flex:none}

  /* ---------- encabezado y pestañas ---------- */
  header{position:sticky;top:0;z-index:20;background:color-mix(in srgb,var(--bg) 76%,transparent);backdrop-filter:blur(16px);-webkit-backdrop-filter:blur(16px)}
  .barra{max-width:1120px;margin:0 auto;padding:14px 18px 10px;display:flex;align-items:center;gap:12px;flex-wrap:wrap}
  .marca{display:flex;align-items:center;gap:10px;font-weight:800;font-size:20px;letter-spacing:.5px}
  .marca .ojitos{display:flex;gap:4px;padding:8px;background:#000;border-radius:12px;border:1px solid var(--line2)}
  .marca .ojitos i{width:8px;height:12px;border-radius:3px;background:var(--ojo);box-shadow:0 0 8px var(--ojo);display:block}
  .chipDia{background:color-mix(in srgb,var(--acc) 16%,transparent);color:var(--acc);font-weight:800;border-radius:999px;padding:3px 11px;font-size:12px;display:none}
  .derecha{margin-left:auto;display:flex;align-items:center;gap:10px;flex-wrap:wrap}
  .dirPipo{display:none;align-items:center;gap:6px}
  .dirPipo input{width:140px}
  .estadoCon{display:flex;align-items:center;gap:8px;font-size:12.5px;color:var(--mut);background:var(--surf);border:1px solid var(--line);border-radius:999px;padding:6px 12px}
  .punto{width:8px;height:8px;border-radius:50%;background:#4b5563;flex:none}
  .punto.ok{background:var(--ok);box-shadow:0 0 0 3px rgba(48,209,88,.18)}
  nav.tabs{width:max-content;max-width:calc(100% - 24px);margin:0 auto 10px;padding:5px;display:flex;gap:4px;background:var(--surf);border:1px solid var(--line);border-radius:999px}
  .tab{display:flex;align-items:center;justify-content:center;gap:8px;min-height:40px;padding:8px 18px;border-radius:999px;border:0;background:none;cursor:pointer;color:var(--mut);font-weight:600;white-space:nowrap;transition:background .18s,color .18s}
  .tab:hover{color:var(--txt)}
  .tab.activo{background:var(--acc);color:var(--acc-t)}

  main{max-width:1120px;margin:0 auto;padding:10px 18px 40px}
  .vista{display:none;animation:entrar .28s cubic-bezier(.2,.8,.2,1)}
  .vista.activa{display:block}
  @keyframes entrar{from{opacity:0;transform:translateY(8px)}to{opacity:1;transform:none}}
  .grid{display:grid;gap:16px;grid-template-columns:repeat(auto-fit,minmax(300px,1fr));align-items:start}
  .ancho{grid-column:1/-1}
  .doble{grid-column:span 2}
  .grid.fijo{grid-template-columns:repeat(auto-fill,minmax(300px,1fr))}

  /* ---------- tarjetas ---------- */
  .card{background:linear-gradient(180deg,var(--surf),#090b10);border:1px solid var(--line);border-radius:var(--r);padding:18px;min-width:0}
  .cab{display:flex;align-items:center;gap:12px;margin:0 0 16px}
  .cab h2{margin:0;font-size:16px;font-weight:700}
  .cab .extra{margin-left:auto;color:var(--mut);font-size:13px;text-align:right}
  .ico{width:36px;height:36px;border-radius:12px;display:grid;place-items:center;flex:none;color:var(--t,var(--acc));
       background:color-mix(in srgb,var(--t,var(--acc)) 14%,transparent)}
  .mut{color:var(--mut);font-size:13px}
  p.mut{margin:0 0 12px}
  .fila{display:flex;gap:8px;align-items:center;margin-top:12px;flex-wrap:wrap}
  .fila > input[type=text],.fila > input[type=password]{flex:1;min-width:120px}
  .grande{font-size:40px;font-weight:800;letter-spacing:-1px;line-height:1.1;font-variant-numeric:tabular-nums}

  /* ---------- controles ---------- */
  .btn{display:inline-flex;align-items:center;justify-content:center;gap:8px;min-height:44px;background:var(--surf3);border:1px solid var(--line);border-radius:14px;padding:8px 16px;cursor:pointer;font-weight:600;transition:transform .12s,border-color .15s,filter .15s}
  .btn:hover{border-color:var(--line2);filter:brightness(1.12)}
  .btn:active{transform:scale(.97)}
  .btn.pri{background:var(--acc);border-color:transparent;color:var(--acc-t)}
  .btn.rosa{background:var(--rosa);border-color:transparent;color:#fff}
  .btn.chico{min-height:36px;padding:5px 11px;font-size:13px;border-radius:11px}
  .btn.full{width:100%;min-height:52px;font-size:16px}
  .btn:disabled{opacity:.4;cursor:not-allowed;transform:none}
  input[type=text],input[type=password],input[type=number],input[type=time],select{min-height:44px;background:#06080b;border:1px solid var(--line2);border-radius:14px;padding:8px 14px;outline:none;min-width:0}
  input[type=text]:focus,input[type=password]:focus,input[type=number]:focus,input[type=time]:focus,select:focus{border-color:var(--acc)}
  input[type=number]{width:80px}
  input[type=range]{width:100%;height:28px;accent-color:var(--acc)}
  input[type=color]{width:52px;height:44px;border:1px solid var(--line2);border-radius:14px;background:#06080b;padding:4px;cursor:pointer}
  /* interruptor */
  .sw{display:flex;align-items:center;gap:10px;margin-top:14px;cursor:pointer;font-size:14px}
  .sw input{appearance:none;-webkit-appearance:none;width:44px;height:26px;border-radius:999px;background:#2b3340;position:relative;cursor:pointer;flex:none;transition:.2s;margin:0}
  .sw input::after{content:"";position:absolute;top:3px;left:3px;width:20px;height:20px;border-radius:50%;background:#fff;transition:.2s}
  .sw input:checked{background:var(--acc)}
  .sw input:checked::after{left:21px}
  .seg{display:grid;gap:8px;grid-template-columns:repeat(4,1fr)}
  .seg button{display:flex;flex-direction:column;align-items:center;gap:6px;padding:14px 4px 10px;border-radius:16px;background:var(--surf2);border:1px solid var(--line);cursor:pointer;font-size:13px;font-weight:600;color:var(--mut);transition:.15s}
  .seg button .i{width:24px;height:24px}
  .seg button:hover{color:var(--txt);border-color:var(--line2)}
  .seg button.activo{background:color-mix(in srgb,var(--acc) 16%,transparent);border-color:color-mix(in srgb,var(--acc) 60%,transparent);color:var(--acc)}

  /* ---------- charla con PIPO ---------- */
  .charla{display:grid;grid-template-columns:230px 1fr;gap:24px;align-items:stretch}
  .ladoPipo{display:flex;flex-direction:column;align-items:center;gap:14px}
  /* la pantalla de PIPO en chiquito: barra, dibujo y menú, como en la placa */
  .pantalla{width:170px;height:283px;flex:none;border-radius:26px;background:#000;border:6px solid #1a1f27;outline:1px solid var(--line2);display:flex;flex-direction:column;overflow:hidden;
            box-shadow:0 30px 60px -32px color-mix(in srgb,var(--ojo) 70%,transparent);transition:box-shadow .2s,outline-color .2s}
  .pTop{height:50px;display:flex;align-items:center;justify-content:space-between;padding:0 14px;font-size:15px;font-weight:800}
  .pTop small{font-size:12px;color:var(--mut);font-weight:700}
  .pMid{height:158px;display:grid;place-items:center;overflow:hidden}
  .pMid svg.ojos{width:132px;height:auto}
  .pMid img{width:100%;height:100%;object-fit:cover;border-radius:14px}
  .pantalla .cara{transform-origin:50% 50%;animation:pestaneo 5s infinite}
  @keyframes pestaneo{0%,93%,100%{transform:scaleY(1)}95%{transform:scaleY(.1)}}
  .pantalla .otro{color:var(--ojo);font-weight:800;font-size:38px;text-align:center;line-height:1.1;font-variant-numeric:tabular-nums;display:flex;flex-direction:column;align-items:center;padding:0 6px}
  .pantalla .otro .i{width:64px;height:64px}
  .pantalla .otro small{font-size:12px;color:var(--mut);font-weight:600;margin-top:6px}
  .pDock{margin:auto 7px 7px;height:44px;border-radius:15px;background:#141722;display:flex;align-items:center;justify-content:space-around;color:var(--mut)}
  .pDock .i{width:17px;height:17px}
  .pDock .i.activo{color:var(--ojo)}
  .pantalla.escuchando{outline:2px solid var(--acc);box-shadow:0 0 44px -8px var(--acc)}
  .pantalla.pensando{outline:2px solid #a78bfa;box-shadow:0 0 44px -8px #a78bfa}
  .pantalla.hablando{outline:2px solid var(--ok);box-shadow:0 0 44px -8px var(--ok)}
  .estadoVoz{font-weight:700;color:var(--mut);text-align:center;min-height:22px}
  .mic{width:72px;height:72px;flex:none;border-radius:50%;border:0;cursor:pointer;display:grid;place-items:center;background:var(--acc);color:var(--acc-t);box-shadow:0 12px 30px -10px var(--acc);transition:transform .15s}
  .mic .i{width:30px;height:30px}
  .mic:hover{transform:scale(1.05)}
  .mic.on{background:var(--mal);color:#fff;animation:latido 1.6s infinite}
  .mic.bloqueado{background:var(--surf3);color:var(--mut);box-shadow:none;border:1px solid var(--line2)}
  @keyframes latido{0%{box-shadow:0 0 0 0 rgba(255,90,90,.55)}70%{box-shadow:0 0 0 18px rgba(255,90,90,0)}100%{box-shadow:0 0 0 0 rgba(255,90,90,0)}}
  .conversa{display:flex;flex-direction:column;min-width:0}
  .conversa .cab{margin-bottom:12px}
  .conversa .fila .btn{padding:8px 18px}
  #log{flex:1;min-height:300px;max-height:420px;overflow-y:auto;display:flex;flex-direction:column;gap:8px;padding:14px;background:#06080b;border:1px solid var(--line);border-radius:18px}
  .msg{padding:10px 14px;border-radius:18px;max-width:82%;overflow-wrap:anywhere;font-size:14.5px;animation:entrar .2s ease}
  .msg.yo{align-self:flex-end;background:var(--acc);color:var(--acc-t);border-bottom-right-radius:6px}
  .msg.pipo{align-self:flex-start;background:var(--surf3);border-bottom-left-radius:6px}
  .msg.sis{align-self:center;background:none;color:var(--mut);font-size:12.5px;padding:2px 8px;text-align:center}
  .ayudaMic{margin-top:10px;padding:14px;border-radius:16px;border:1px solid color-mix(in srgb,#fbbf24 40%,transparent);background:color-mix(in srgb,#fbbf24 9%,transparent);font-size:13.5px}
  .ayudaMic ol{margin:8px 0 0;padding-left:20px}
  .ayudaMic li{margin:6px 0}
  .ayudaMic code{background:#06080b;border:1px solid var(--line2);border-radius:6px;padding:2px 6px;font-size:12.5px;overflow-wrap:anywhere}
  .ejemplos{display:flex;gap:6px;flex-wrap:wrap;margin-top:10px}
  .ejemplos button{background:var(--surf2);border:1px solid var(--line);border-radius:999px;padding:6px 13px;color:var(--mut);cursor:pointer;font-size:13px}
  .ejemplos button:hover{color:var(--txt);border-color:var(--acc)}

  /* ---------- accesos del inicio ---------- */
  .atajos{display:grid;grid-template-columns:repeat(4,1fr);gap:10px;margin-top:16px}
  .atajos .btn{flex-direction:column;gap:6px;min-height:80px;padding:10px 6px;font-size:13px;line-height:1.25;text-align:center;border-radius:20px;background:var(--surf)}
  .atajos .btn .i{color:var(--acc);width:24px;height:24px}
  .tiles{display:grid;gap:10px;grid-template-columns:repeat(auto-fill,minmax(180px,1fr));margin-top:10px}
  .tile{background:var(--surf);border:1px solid var(--line);border-radius:20px;padding:14px 16px;cursor:pointer;transition:.15s;text-align:left;min-width:0}
  .tile:hover{border-color:var(--line2);transform:translateY(-2px)}
  .tile .k{color:var(--mut);font-size:13px;display:flex;align-items:center;gap:8px;font-weight:600}
  .tile .k .i{width:17px;height:17px;color:var(--acc)}
  .tile .v{font-size:24px;font-weight:800;margin-top:6px;white-space:nowrap;overflow:hidden;text-overflow:ellipsis;font-variant-numeric:tabular-nums}
  .tile .d{color:var(--mut);font-size:13px;white-space:nowrap;overflow:hidden;text-overflow:ellipsis}

  /* ---------- humores, colores ---------- */
  .humores{display:grid;gap:8px;grid-template-columns:repeat(auto-fit,minmax(92px,1fr))}
  .humores button{display:flex;flex-direction:column;align-items:center;gap:8px;padding:14px 4px 10px;border-radius:16px;background:#000;border:1px solid var(--line);cursor:pointer;font-size:13px;font-weight:600;color:var(--mut);transition:.15s}
  .humores button svg{width:52px;height:31px;color:var(--ojo)}
  .humores button:hover{border-color:var(--line2);color:var(--txt)}
  .humores button.activo{border-color:var(--acc);color:var(--txt);background:color-mix(in srgb,var(--acc) 12%,#000)}
  .colores{display:flex;flex-wrap:wrap;gap:12px}
  .color{width:40px;height:40px;border-radius:50%;border:3px solid var(--surf);box-shadow:0 0 0 1px var(--line2);cursor:pointer;padding:0;transition:transform .12s}
  .color:hover{transform:scale(1.1)}
  .color.activo{box-shadow:0 0 0 2px #fff}
  .valor{color:var(--txt);font-weight:700;min-width:40px;text-align:right}

  /* ---------- listas y datos ---------- */
  .lista{list-style:none;padding:0;margin:12px 0 0;display:flex;flex-direction:column;gap:6px}
  .lista li{display:flex;align-items:center;gap:8px;padding:6px 6px 6px 14px;border:1px solid var(--line);border-radius:14px;background:#06080b}
  .lista li span{flex:1;min-width:0;overflow-wrap:anywhere}
  .lista li.vacia{color:var(--mut);justify-content:center;border-style:dashed;background:none;padding:12px}
  .horas{display:grid;grid-template-columns:repeat(4,1fr);gap:8px}
  .horas div{background:#06080b;border:1px solid var(--line);border-radius:16px;padding:10px 4px;text-align:center;font-size:12px;color:var(--mut)}
  .horas b{display:block;font-size:22px;color:var(--txt);margin:2px 0}
  .horas span{display:inline-flex;align-items:center;gap:3px}
  .horas .i{width:12px;height:12px}
  .horas .lluvia{color:#60a5fa}
  .aviso{margin-top:12px;padding:11px 14px;border-radius:14px;background:color-mix(in srgb,#60a5fa 12%,transparent);border:1px solid color-mix(in srgb,#60a5fa 30%,transparent);font-size:14px}
  .aviso.nada{background:none;border-style:dashed;border-color:var(--line2);color:var(--mut)}
  .calc{display:grid;grid-template-columns:repeat(auto-fit,minmax(120px,1fr));gap:10px}
  .calc label{display:flex;flex-direction:column;gap:5px;color:var(--mut);font-size:12px}
  .calc input,.calc select{width:100%;color:var(--txt);font-size:15px}

  /* ---------- temporizador ---------- */
  .timerCard{display:grid;grid-template-columns:minmax(220px,300px) 1fr;gap:32px;align-items:center;max-width:760px;margin:0 auto}
  .anillo{position:relative;width:100%;max-width:280px;margin:0 auto;aspect-ratio:1;border-radius:50%}
  .anillo svg{width:100%;height:100%;transform:rotate(-90deg)}
  .anillo circle{fill:none;stroke-width:8;stroke-linecap:round}
  .anillo .fondo{stroke:color-mix(in srgb,var(--acc) 15%,transparent)}
  .anillo .avance{stroke:var(--acc);stroke-dasharray:326.73;stroke-dashoffset:326.73;transition:stroke-dashoffset .25s linear}
  .anillo.fin{animation:latido 1.2s infinite}
  .anilloTxt{position:absolute;inset:0;display:flex;flex-direction:column;align-items:center;justify-content:center;text-align:center;padding:0 28px}
  .anilloTxt b{font-size:46px;font-weight:800;letter-spacing:-1px;line-height:1.1;font-variant-numeric:tabular-nums}
  .anilloTxt span{color:var(--mut);font-size:13px;margin-top:4px}
  .chips{display:grid;grid-template-columns:repeat(3,1fr);gap:8px;margin-bottom:14px}
  .timerCard .fila > .btn{flex:1}

  /* ---------- juegos e imágenes ---------- */
  .juego{display:flex;justify-content:space-between;align-items:center;gap:10px;padding:14px;border:1px solid var(--line);border-radius:16px;margin-bottom:10px;background:#06080b}
  .subir{display:grid;grid-template-columns:150px 1fr;gap:16px;align-items:start}
  canvas{width:150px;height:150px;border-radius:18px;background:#000;border:1px solid var(--line2)}
  .subir .col{display:flex;flex-direction:column;gap:10px;min-width:0}
  .archivo{display:flex;align-items:center;justify-content:center;gap:8px;min-height:48px;border:1px dashed var(--line2);border-radius:14px;cursor:pointer;color:var(--mut)}
  .archivo:hover{border-color:var(--acc);color:var(--txt)}
  .archivo input{display:none}
  .galeria{display:grid;gap:10px;grid-template-columns:repeat(auto-fill,minmax(112px,1fr));margin-top:16px}
  .foto{background:#06080b;border:1px solid var(--line);border-radius:16px;padding:7px;text-align:center}
  .foto.activo{border-color:var(--acc);box-shadow:0 0 0 1px var(--acc)}
  .foto img,.foto .logoMini{width:100%;aspect-ratio:1;border-radius:11px;background:#000;display:block;object-fit:cover}
  .logoMini{display:flex!important;align-items:center;justify-content:center;color:var(--ojo);font-weight:800;font-size:22px}
  .foto span{display:block;font-size:12px;color:var(--mut);overflow:hidden;text-overflow:ellipsis;white-space:nowrap;margin:6px 0}
  .foto .fila{margin-top:0;justify-content:center;gap:4px;flex-wrap:nowrap}
  kbd{background:#06080b;border:1px solid var(--line2);border-radius:6px;padding:1px 6px;font-size:12px}

  #toast{position:fixed;left:50%;bottom:24px;transform:translate(-50%,20px);background:var(--surf3);border:1px solid var(--line2);padding:11px 18px;border-radius:999px;opacity:0;transition:.25s;pointer-events:none;z-index:50;box-shadow:0 12px 32px rgba(0,0,0,.55);white-space:nowrap}
  #toast.ver{opacity:1;transform:translate(-50%,0)}

  /* ---------- celular: menú flotante abajo ---------- */
  @media (max-width:720px){
    header{backdrop-filter:none;-webkit-backdrop-filter:none;background:var(--bg)}
    .barra{padding:10px 14px}
    .marca{font-size:18px}
    nav.tabs{position:fixed;left:10px;right:10px;bottom:calc(10px + env(safe-area-inset-bottom));z-index:30;width:auto;max-width:none;margin:0;padding:6px;gap:2px;border-radius:26px;background:#10141c;box-shadow:0 14px 40px rgba(0,0,0,.7)}
    .tab{flex:1;flex-direction:column;gap:2px;min-height:52px;padding:6px 2px;font-size:11px;border-radius:20px;min-width:0}
    .tab .i{width:22px;height:22px}
    .tab.activo{background:color-mix(in srgb,var(--acc) 16%,transparent);color:var(--acc)}
    main{padding:8px 12px calc(104px + env(safe-area-inset-bottom))}
    .grid,.grid.fijo{grid-template-columns:minmax(0,1fr)}
    .doble{grid-column:auto}
    .charla{grid-template-columns:minmax(0,1fr)}
    #log{min-height:220px;max-height:300px}
    .msg{max-width:90%}
    .ejemplos{flex-wrap:nowrap;overflow-x:auto;scrollbar-width:none}
    .ejemplos button{white-space:nowrap}
    .tiles{grid-template-columns:1fr 1fr}
    .atajos{gap:8px}
    .timerCard{grid-template-columns:minmax(0,1fr);gap:20px}
    .subir{grid-template-columns:minmax(0,1fr);justify-items:center}
    .subir .col{width:100%}
    #toast{bottom:104px}
  }
  @media (prefers-reduced-motion:reduce){*{animation:none!important;transition:none!important}}
</style>
</head>
<body>
<svg xmlns="http://www.w3.org/2000/svg" style="display:none">
<symbol id="i-home" viewBox="0 0 24 24"><path d="M3 10.5 12 3l9 7.5"/><path d="M5 9.5V21h14V9.5"/><path d="M10 21v-6h4v6"/></symbol>
<symbol id="i-face" viewBox="0 0 24 24"><rect x="2.5" y="4.5" width="19" height="15" rx="5"/><path d="M9 10.5v3M15 10.5v3"/></symbol>
<symbol id="i-sun" viewBox="0 0 24 24"><circle cx="12" cy="12" r="4"/><path d="M12 2v2M12 20v2M4.9 4.9l1.4 1.4M17.7 17.7l1.4 1.4M2 12h2M20 12h2M4.9 19.1l1.4-1.4M17.7 6.3l1.4-1.4"/></symbol>
<symbol id="i-timer" viewBox="0 0 24 24"><circle cx="12" cy="14" r="7.5"/><path d="M12 14v-4M10 2.5h4M18.5 7.5 20 6"/></symbol>
<symbol id="i-gamepad" viewBox="0 0 24 24"><rect x="2.5" y="7" width="19" height="11" rx="5.5"/><path d="M7.5 10.5v4M5.5 12.5h4M15.5 14h.01M18 11h.01"/></symbol>
<symbol id="i-chat" viewBox="0 0 24 24"><path d="M21 12a8.5 8.5 0 0 1-12.4 7.6L3 21l1.4-5.6A8.5 8.5 0 1 1 21 12z"/></symbol>
<symbol id="i-mic" viewBox="0 0 24 24"><rect x="9" y="2.5" width="6" height="11" rx="3"/><path d="M5 11a7 7 0 0 0 14 0M12 18v3.5"/></symbol>
<symbol id="i-stop" viewBox="0 0 24 24"><rect x="6.5" y="6.5" width="11" height="11" rx="2.5" fill="currentColor"/></symbol>
<symbol id="i-lock" viewBox="0 0 24 24"><rect x="5" y="10.5" width="14" height="10" rx="2.5"/><path d="M8 10.5v-3a4 4 0 0 1 8 0v3"/></symbol>
<symbol id="i-send" viewBox="0 0 24 24"><path d="M5 12h13M13 6l6 6-6 6"/></symbol>
<symbol id="i-dollar" viewBox="0 0 24 24"><path d="M12 2.5v19M16.5 6.5H10a3 3 0 0 0 0 6h4a3 3 0 0 1 0 6H7"/></symbol>
<symbol id="i-moon" viewBox="0 0 24 24"><path d="M20 14.5A8.5 8.5 0 0 1 9.5 4a8.5 8.5 0 1 0 10.5 10.5z"/></symbol>
<symbol id="i-clock" viewBox="0 0 24 24"><circle cx="12" cy="12" r="9"/><path d="M12 7v5l3.5 2"/></symbol>
<symbol id="i-rain" viewBox="0 0 24 24"><path d="M7 15a4.5 4.5 0 0 1-.5-9A6 6 0 0 1 18 7.5a3.8 3.8 0 0 1-1 7.5"/><path d="m8 18-1 3M12.5 18l-1 3M17 18l-1 3"/></symbol>
<symbol id="i-cart" viewBox="0 0 24 24"><path d="M3 4h2.2l2 11h10.6l2.2-8H6"/><circle cx="9" cy="19.5" r="1.4"/><circle cx="17" cy="19.5" r="1.4"/></symbol>
<symbol id="i-note" viewBox="0 0 24 24"><path d="M5 4h14v11l-5 5H5z"/><path d="M14 20v-5h5M8.5 9h7M8.5 12.5h4"/></symbol>
<symbol id="i-smile" viewBox="0 0 24 24"><circle cx="12" cy="12" r="9"/><path d="M8 14.5c1 1.4 2.3 2 4 2s3-.6 4-2M9 9.5v.5M15 9.5v.5"/></symbol>
<symbol id="i-screen" viewBox="0 0 24 24"><rect x="6" y="2.5" width="12" height="19" rx="3"/><path d="M10.5 18.5h3"/></symbol>
<symbol id="i-image" viewBox="0 0 24 24"><rect x="3" y="4" width="18" height="16" rx="3"/><circle cx="8.5" cy="9.5" r="1.5"/><path d="m4 18 5.5-5.5 4 4 2.5-2.5 4 4"/></symbol>
<symbol id="i-heart" viewBox="0 0 24 24"><path d="M12 20s-7.5-4.6-9-9.3C1.9 7 4.6 4.5 7.5 4.5c2 0 3.5 1.2 4.5 2.7 1-1.5 2.5-2.7 4.5-2.7 2.9 0 5.6 2.5 4.5 6.2-1.5 4.7-9 9.3-9 9.3z"/></symbol>
<symbol id="i-volume" viewBox="0 0 24 24"><path d="M4 9.5h3.5L12 5.5v13l-4.5-4H4z"/><path d="M15.5 9a4 4 0 0 1 0 6M18 6.5a8 8 0 0 1 0 11"/></symbol>
<symbol id="i-palette" viewBox="0 0 24 24"><path d="M12 3a9 9 0 1 0 0 18c1.5 0 2-1 2-2s-.8-1.3-.8-2.3c0-1 .8-1.7 2-1.7h2A3.8 3.8 0 0 0 21 11c0-4.4-4-8-9-8z"/><path d="M7.5 11h.01M10.5 7.5h.01M15 8h.01"/></symbol>
<symbol id="i-tag" viewBox="0 0 24 24"><path d="M3 12V4h8l10 10-8 8z"/><path d="M8 9h.01"/></symbol>
<symbol id="i-upload" viewBox="0 0 24 24"><path d="M12 16V4.5M7.5 9 12 4.5 16.5 9M5 19.5h14"/></symbol>
<symbol id="i-up" viewBox="0 0 24 24"><path d="M12 19V5M6 11l6-6 6 6"/></symbol>
<symbol id="i-trash" viewBox="0 0 24 24"><path d="M4 7h16M9 7V4.5h6V7M6 7l1 13h10l1-13M10 11v5M14 11v5"/></symbol>
<symbol id="i-check" viewBox="0 0 24 24"><path d="m5 12.5 4.5 4.5L19 7.5"/></symbol>
<symbol id="i-drop" viewBox="0 0 24 24"><path d="M12 3.5s6 6.3 6 10.5a6 6 0 0 1-12 0c0-4.2 6-10.5 6-10.5z"/></symbol>
<symbol id="i-mas" viewBox="0 0 24 24"><rect x="4" y="4" width="6.5" height="6.5" rx="1.5"/><rect x="13.5" y="4" width="6.5" height="6.5" rx="1.5"/><rect x="4" y="13.5" width="6.5" height="6.5" rx="1.5"/><rect x="13.5" y="13.5" width="6.5" height="6.5" rx="1.5"/></symbol>
</svg>
<header>
  <div class="barra">
    <div class="marca"><span class="ojitos"><i></i><i></i></span>PIPO</div>
    <span class="chipDia" id="chipDia" style="display:inline-block">DÍA 2</span>
    <div class="derecha">
      <div class="dirPipo" id="dirPipoCaja" title="Dirección de PIPO (pipo.local o la IP)">
        <span class="mut">PIPO en</span><input type="text" id="dirPipo" placeholder="pipo.local">
      </div>
      <span class="estadoCon"><span class="punto" id="conexion"></span><span id="conexionTxt">Conectando</span></span>
    </div>
  </div>
  <nav class="tabs" id="tabs">
    <button class="tab" data-v="inicio"><svg class="i" aria-hidden="true"><use href="#i-home"/></svg><span>Inicio</span></button>
    <button class="tab" data-v="pipo"><svg class="i" aria-hidden="true"><use href="#i-face"/></svg><span>PIPO</span></button>
    <button class="tab" data-v="dia"><svg class="i" aria-hidden="true"><use href="#i-sun"/></svg><span>Día a día</span></button>
    <button class="tab" data-v="herr"><svg class="i" aria-hidden="true"><use href="#i-timer"/></svg><span>Timer</span></button>
    <button class="tab" data-v="juegos"><svg class="i" aria-hidden="true"><use href="#i-gamepad"/></svg><span>Juegos</span></button>
  </nav>
</header>

<main>
<!-- ============================ INICIO ============================ -->
<section class="vista" id="v-inicio">
  <div class="card charla">
    <div class="ladoPipo">
      <div class="pantalla" id="previaVoz"></div>
      <div class="estadoVoz" id="estadoVoz">Toca el micrófono para que te escuche</div>
      <button class="mic" id="mic" title="Encender el micrófono" aria-label="Micrófono"><svg class="i" aria-hidden="true"><use href="#i-mic"/></svg></button>
      <div class="mut" style="text-align:center;max-width:200px">Con el micrófono encendido, empieza siempre con <b>"PIPO..."</b></div>
    </div>
    <div class="conversa">
      <div class="cab"><span class="ico"><svg class="i" aria-hidden="true"><use href="#i-chat"/></svg></span><h2 id="saludoVoz">Habla con PIPO</h2><span class="extra" id="cerebroTxt">comandos de voz</span></div>
      <div id="log"></div>
      <div class="ayudaMic oculto" id="ayudaMic"></div>
      <div class="fila">
        <input type="text" id="escribir" maxlength="200" placeholder="Escríbele a PIPO..." aria-label="Escríbele a PIPO">
        <button class="btn pri" id="escribirEnviar" aria-label="Enviar"><svg class="i" aria-hidden="true"><use href="#i-send"/></svg></button>
      </div>
      <div class="ejemplos" id="ejemplos">
        <button>¿qué hay en la lista?</button><button>¿cuánto está el dólar?</button><button>¿va a llover?</button><button>pon los ojos verdes</button><button>timer de 5 minutos</button>
      </div>
    </div>
  </div>

  <div class="atajos">
    <button class="btn" id="aTimer"><svg class="i" aria-hidden="true"><use href="#i-timer"/></svg>Timer 5 min</button>
    <button class="btn" id="aDolar"><svg class="i" aria-hidden="true"><use href="#i-dollar"/></svg>Dólar en PIPO</button>
    <button class="btn" id="aDormir"><svg class="i" aria-hidden="true"><use href="#i-moon"/></svg>A dormir</button>
    <button class="btn" id="aDespertar"><svg class="i" aria-hidden="true"><use href="#i-sun"/></svg>Despertar</button>
  </div>

  <div class="tiles">
    <button class="tile" data-ir="pipo"><div class="k"><svg class="i" aria-hidden="true"><use href="#i-clock"/></svg>Hora</div><div class="v" id="eHora">-</div><div class="d" id="eClima">-</div></button>
    <button class="tile" data-ir="dia"><div class="k"><svg class="i" aria-hidden="true"><use href="#i-rain"/></svg>Próximas horas</div><div class="v" id="tHoras">-</div><div class="d" id="tAlerta">-</div></button>
    <button class="tile" data-ir="dia"><div class="k"><svg class="i" aria-hidden="true"><use href="#i-dollar"/></svg>Dólar</div><div class="v" id="tDolar">-</div><div class="d" id="tDolarD">-</div></button>
    <button class="tile" data-ir="dia"><div class="k"><svg class="i" aria-hidden="true"><use href="#i-cart"/></svg>Lista</div><div class="v" id="tLista">-</div><div class="d" id="tListaD">-</div></button>
    <button class="tile" data-ir="dia"><div class="k"><svg class="i" aria-hidden="true"><use href="#i-note"/></svg>Notas</div><div class="v" id="tNotas">-</div><div class="d" id="tNotasD">-</div></button>
    <button class="tile oculto" data-ir="herr" id="tTool"><div class="k"><svg class="i" aria-hidden="true"><use href="#i-timer"/></svg>En curso</div><div class="v" id="tToolV">-</div><div class="d" id="tToolD">-</div></button>
  </div>
</section>

<!-- ============================ PIPO ============================ -->
<section class="vista" id="v-pipo">
  <div class="grid">
    <div class="card ancho">
      <div class="cab"><span class="ico"><svg class="i" aria-hidden="true"><use href="#i-smile"/></svg></span><h2>Humor</h2><span class="extra" id="humorActual"></span></div>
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
      <div class="cab"><span class="ico"><svg class="i" aria-hidden="true"><use href="#i-screen"/></svg></span><h2>Pantalla</h2></div>
      <div class="seg modos">
        <button data-m="mascota"><svg class="i" aria-hidden="true"><use href="#i-face"/></svg>Cara</button>
        <button data-m="reloj"><svg class="i" aria-hidden="true"><use href="#i-clock"/></svg>Reloj</button>
        <button data-m="juego"><svg class="i" aria-hidden="true"><use href="#i-gamepad"/></svg>Juego</button>
        <button data-m="imagen"><svg class="i" aria-hidden="true"><use href="#i-image"/></svg>Fotos</button>
      </div>
      <div class="fila">
        <input type="text" class="msgPantalla" maxlength="60" placeholder="Mostrar un texto en su pantalla..." style="flex-basis:100%">
        <button class="btn enviarPantalla" style="flex:1">Mostrar</button>
        <button class="btn rosa btnMimo" title="Darle un mimo"><svg class="i" aria-hidden="true"><use href="#i-heart"/></svg>Mimo</button>
      </div>
    </div>

    <div class="card">
      <div class="cab"><span class="ico"><svg class="i" aria-hidden="true"><use href="#i-palette"/></svg></span><h2>Color de ojos</h2></div>
      <div class="colores" id="colores">
        <button class="color" data-c="00e6ff" style="background:#00e6ff" title="Celeste" aria-label="Celeste"></button>
        <button class="color" data-c="3b82f6" style="background:#3b82f6" title="Azul" aria-label="Azul"></button>
        <button class="color" data-c="a855f7" style="background:#a855f7" title="Violeta" aria-label="Violeta"></button>
        <button class="color" data-c="ff5fa2" style="background:#ff5fa2" title="Rosa" aria-label="Rosa"></button>
        <button class="color" data-c="ff5a5a" style="background:#ff5a5a" title="Rojo" aria-label="Rojo"></button>
        <button class="color" data-c="ff9f0a" style="background:#ff9f0a" title="Naranja" aria-label="Naranja"></button>
        <button class="color" data-c="ffd60a" style="background:#ffd60a" title="Amarillo" aria-label="Amarillo"></button>
        <button class="color" data-c="30d158" style="background:#30d158" title="Verde" aria-label="Verde"></button>
        <button class="color" data-c="f2f2f2" style="background:#f2f2f2" title="Blanco" aria-label="Blanco"></button>
      </div>
      <div class="fila"><input type="color" id="colorLibre" value="#00e6ff" aria-label="Cualquier color"><span class="mut">O elige cualquier color</span></div>
    </div>

    <div class="card">
      <div class="cab"><span class="ico"><svg class="i" aria-hidden="true"><use href="#i-sun"/></svg></span><h2>Brillo de la pantalla</h2></div>
      <div class="fila" style="margin-top:0;flex-wrap:nowrap"><span class="mut"><svg class="i" aria-hidden="true"><use href="#i-moon"/></svg></span><input type="range" id="brillo" min="10" max="255" style="flex:1" aria-label="Brillo"><span class="mut"><svg class="i" aria-hidden="true"><use href="#i-sun"/></svg></span><span class="valor" id="brilloV"></span></div>
      <p class="mut" style="margin:12px 0 0">Para el día, alto. De noche, bajito y no molesta.</p>
    </div>

    <div class="card">
      <div class="cab"><span class="ico"><svg class="i" aria-hidden="true"><use href="#i-volume"/></svg></span><h2>Voz de PIPO</h2></div>
      <div class="calc">
        <label style="grid-column:1/-1">Voz del navegador<select id="vVoz"></select></label>
        <label>Estilo<select id="vEstilo"><option value="tierno">Chill</option><option value="robotito">Robotito</option><option value="normal">Normal</option><option value="propio">A mano</option></select></label>
        <label>Tono <b id="vTonoV"></b><input type="range" id="vTono" min="0.5" max="2" step="0.05"></label>
        <label>Velocidad <b id="vVelV"></b><input type="range" id="vVel" min="0.6" max="1.5" step="0.05"></label>
      </div>
      <div class="fila"><button class="btn" id="vProbar"><svg class="i" aria-hidden="true"><use href="#i-volume"/></svg>Probar voz</button></div>
    </div>

    <div class="card">
      <div class="cab"><span class="ico"><svg class="i" aria-hidden="true"><use href="#i-mic"/></svg></span><h2>Oído de PIPO</h2><span class="extra" id="oidoTxt"></span></div>
      <p class="mut">Para hablarle sin el celular: deja el dedo en su cara, habla y suelta. Lo que digas ahí se envía a Groq para pasarlo a texto. Crea una clave gratis en console.groq.com y pégala aquí; queda guardada solo en PIPO.</p>
      <div class="fila"><input type="password" id="vozClave" placeholder="gsk_..." autocomplete="off" aria-label="Clave de Groq"><button class="btn pri" id="vozGuardar">Guardar</button></div>
      <div class="fila"><button class="btn" id="sonidoProbar"><svg class="i" aria-hidden="true"><use href="#i-volume"/></svg>Probar sonido</button></div>
    </div>
  </div>
</section>

<!-- ============================ DÍA A DÍA ============================ -->
<section class="vista" id="v-dia">
  <div class="grid fijo">
    <div class="card">
      <div class="cab"><span class="ico" style="--t:#60a5fa"><svg class="i" aria-hidden="true"><use href="#i-rain"/></svg></span><h2>Próximas horas</h2></div>
      <div class="horas" id="horas"></div>
      <div class="aviso nada" id="alertaTxt">Esperando el clima...</div>
      <label class="sw"><input type="checkbox" id="alClima"> Avisar si va a llover o baja la temperatura</label>
      <div class="fila"><button class="btn" id="alertaMostrar">Mostrar en PIPO</button></div>
    </div>

    <div class="card">
      <div class="cab"><span class="ico" style="--t:#30d158"><svg class="i" aria-hidden="true"><use href="#i-dollar"/></svg></span><h2>Dólar</h2><span class="extra" id="dolarInfo">Esperando datos...</span></div>
      <div class="grande" id="dolarVenta">-</div>
      <div class="mut">venta</div>
      <label class="sw"><input type="checkbox" id="avDolar"> Avisar si se mueve más de
        <input type="number" id="dolUmbral" min="0.5" max="20" step="0.5" style="width:74px"> %</label>
      <div class="fila"><button class="btn" id="dolarMostrar">Mostrar en PIPO</button></div>
    </div>

    <div class="card">
      <div class="cab"><span class="ico" style="--t:#ff5fa2"><svg class="i" aria-hidden="true"><use href="#i-cart"/></svg></span><h2>Lista de compras</h2><span class="extra" id="comprasCant"></span></div>
      <div class="fila" style="margin-top:0"><input type="text" id="comprasTxt" maxlength="46" placeholder="Ej: yerba" aria-label="Agregar a la lista"><button class="btn pri" id="comprasAgregar">Agregar</button></div>
      <ul class="lista" id="comprasLista"></ul>
      <div class="fila"><button class="btn" id="comprasMostrar">Mostrar en PIPO</button><button class="btn" id="comprasVaciar">Vaciar</button></div>
    </div>

    <div class="card">
      <div class="cab"><span class="ico" style="--t:#ffd60a"><svg class="i" aria-hidden="true"><use href="#i-note"/></svg></span><h2>Notas rápidas</h2><span class="extra" id="notasCant"></span></div>
      <div class="fila" style="margin-top:0"><input type="text" id="notasTxt" maxlength="46" placeholder="Ej: llamar al dentista" aria-label="Nueva nota"><button class="btn pri" id="notasAgregar">Anotar</button></div>
      <ul class="lista" id="notasLista"></ul>
      <div class="fila"><button class="btn" id="notasMostrar">Mostrar en PIPO</button></div>
    </div>

    <div class="card">
      <div class="cab"><span class="ico" style="--t:#ff5a5a"><svg class="i" aria-hidden="true"><use href="#i-tag"/></svg></span><h2>Día de súper</h2></div>
      <p class="mut">El día de descuentos de <b id="superNombre">tu súper</b>, a la mañana (8 a 13 h), PIPO muestra un carrito, te avisa y te recuerda la lista de compras.</p>
      <label class="sw"><input type="checkbox" id="super"> Recordarme los
        <select id="superDia"><option value="0">domingos</option><option value="1">lunes</option><option value="2">martes</option><option value="3">miércoles</option><option value="4">jueves</option><option value="5">viernes</option><option value="6">sábados</option></select></label>
      <div class="fila"><button class="btn" id="superMostrar">Probar ahora</button></div>
    </div>
  </div>
</section>

<!-- ============================ TEMPORIZADOR ============================ -->
<section class="vista" id="v-herr">
  <div class="card timerCard">
    <div class="anillo" id="anillo">
      <svg viewBox="0 0 120 120" aria-hidden="true"><circle class="fondo" cx="60" cy="60" r="52"/><circle class="avance" id="avance" cx="60" cy="60" r="52"/></svg>
      <div class="anilloTxt"><b id="timerGrande">00:00</b><span id="timerEstado">Sin temporizador</span></div>
    </div>
    <div>
      <div class="chips" id="presets"><button class="btn" data-min="1">1 min</button><button class="btn" data-min="3">3 min</button><button class="btn" data-min="5">5 min</button><button class="btn" data-min="10">10 min</button><button class="btn" data-min="15">15 min</button><button class="btn" data-min="25">25 min</button></div>
      <div class="calc">
        <label>Minutos<input type="number" id="timerM" value="5" min="0" max="360"></label>
        <label>Segundos<input type="number" id="timerS" value="0" min="0" max="59"></label>
      </div>
      <div class="fila"><input type="text" id="timerE" maxlength="20" placeholder="Etiqueta (ej: fideos)" aria-label="Etiqueta"></div>
      <div class="fila"><button class="btn pri" id="timerIniciar">Iniciar</button><button class="btn" id="timerCancelar">Cancelar</button></div>
    </div>
  </div>
</section>

<!-- ============================ JUEGOS E IMÁGENES ============================ -->
<section class="vista" id="v-juegos">
  <div class="grid">
    <div class="card">
      <div class="cab"><span class="ico"><svg class="i" aria-hidden="true"><use href="#i-gamepad"/></svg></span><h2>Juegos</h2></div>
      <div class="juego">
        <div><b>Flappy PIPO</b><br><span class="mut">Récord: <b id="record">0</b></span></div>
        <button class="btn" id="jugar">Jugar</button>
      </div>
      <button class="btn pri full" id="volar"><svg class="i" aria-hidden="true"><use href="#i-up"/></svg>Volar</button>
      <p class="mut" style="margin:10px 0 0">También puedes usar la tecla <kbd>Espacio</kbd> mientras el juego está activo.</p>
    </div>

    <div class="card doble">
      <div class="cab"><span class="ico" style="--t:#ff5fa2"><svg class="i" aria-hidden="true"><use href="#i-image"/></svg></span><h2>Imágenes</h2><span class="extra" id="espacio"></span></div>
      <div class="subir">
        <canvas id="previaImg" width="240" height="240"></canvas>
        <div class="col">
          <label class="archivo"><input type="file" id="archivo" accept="image/*"><svg class="i" aria-hidden="true"><use href="#i-upload"/></svg>Elegir una imagen</label>
          <label class="sw" style="margin:0"><input type="checkbox" id="recortar" checked> Recortar para llenar la pantalla</label>
          <input type="text" id="nombre" placeholder="nombre (ej: gatito)" maxlength="24" aria-label="Nombre de la imagen">
          <button class="btn pri" id="subir" disabled>Subir a PIPO y mostrar</button>
        </div>
      </div>
      <div class="galeria" id="galeria"></div>
    </div>
  </div>
</section>
</main>
<div id="toast" role="status"></div>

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
    $('#conexion').classList.add('ok'); $('#conexionTxt').textContent = 'En línea';
    return await r.json();
  }catch(e){ $('#conexion').classList.remove('ok'); $('#conexionTxt').textContent = 'Sin conexión'; toast('PIPO no responde'); return null; }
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
  return `<svg class="ojos" viewBox="0 0 100 60" fill="currentColor"><g class="cara">${c}</g></svg>`;
}
const ico = (n, c = '') => `<svg class="i ${c}" aria-hidden="true"><use href="#i-${n}"/></svg>`;
// El color de los ojos es también el color del panel (aclarado si es muy oscuro)
function pintarAcento(c){
  let rgb = [1, 3, 5].map(i => parseInt(c.slice(i, i + 2), 16));
  const luz = () => (0.2126 * rgb[0] + 0.7152 * rgb[1] + 0.0722 * rgb[2]) / 255;
  while (luz() < 0.45) rgb = rgb.map(v => Math.min(255, v + 24));   // el texto sobre el acento es oscuro
  const s = document.documentElement.style;
  s.setProperty('--ojo', c);
  s.setProperty('--acc', `rgb(${rgb})`);
}
$$('#humores button').forEach(b => { b.innerHTML = ojos(b.dataset.h) + b.textContent; });

const NOMBRE_HUMOR = { normal:'tranqui', feliz:'feliz', enojado:'enojado', triste:'triste', cansado:'cansado', sorprendido:'sorprendido',
  durmiendo:'durmiendo', concentrado:'concentrado', pensando:'pensando', escuchando:'escuchando', hablando:'hablando' };

function pintarPrevia(e){ pintarEn($('#previaVoz'), e); }
function pintarEn(p, e){
  const temp = e.climaOk ? Math.round(e.temp) + '°' : '';
  let medio;
  if (e.modo === 'mascota') medio = `<div style="color:var(--ojo)">${ojos(e.humor)}</div>`;
  else if (e.modo === 'reloj') medio = `<div class="otro">${e.hora || '--:--'}<small>${e.climaOk ? temp + ' · ' + e.clima : ''}</small></div>`;
  else if (e.modo === 'imagen') medio = e.imagen && e.imagen !== 'logo' ? `<img src="${BASE}/img?n=${encodeURIComponent(e.imagen)}" alt="">` : `<div class="otro">PIPO</div>`;
  else if (e.modo === 'juego') medio = `<div class="otro">${ico('gamepad')}<small>Récord ${e.record}</small></div>`;
  else medio = `<div class="otro">${e.timer && e.timer.activo ? (e.timer.fin ? '¡Tiempo!' : mmss(e.timer.rest)) : '--:--'}<small>Temporizador</small></div>`;
  const arriba = e.modo === 'reloj' ? '<span>PIPO</span>' : `<span>${e.hora || '--:--'}</span><small>${temp}</small>`;
  const menu = [['mascota', 'face'], ['reloj', 'clock'], ['juego', 'gamepad'], ['imagen', 'image']]
    .map(([m, i]) => ico(i, e.modo === m ? 'activo' : '')).join('') + ico('mas');
  const html = `<div class="pTop">${arriba}</div><div class="pMid">${medio}</div><div class="pDock">${menu}</div>`;
  if (p._html !== html) { p.innerHTML = html; p._html = html; }
}

async function actualizar(){
  const e = await api('/api/estado','GET'); if(!e) return; estado = e;
  pintarAcento(e.color || '#00e6ff');
  $('#humorActual').textContent = e.modo === 'mascota' ? (NOMBRE_HUMOR[e.humor] || e.humor) : '';
  pintarPrevia(e);
  $('#eHora').textContent = e.hora || '--:--';
  $('#eClima').textContent = e.climaOk ? `${Math.round(e.temp)}° · ${e.clima}` : 'sin clima todavía';
  $('#record').textContent = e.record;
  $('#oidoTxt').textContent = !e.audio ? 'sin audio' : e.oido ? 'clave guardada' : 'sin clave';
  $('#auto').checked = e.auto;
  if(document.activeElement !== $('#brillo')){ $('#brillo').value = e.brillo; $('#brilloV').textContent = Math.round(e.brillo / 2.55) + '%'; }
  $$('.modos button').forEach(b=>b.classList.toggle('activo', b.dataset.m===e.modo));
  $$('#humores button').forEach(b=>b.classList.toggle('activo', e.modo==='mascota' && b.dataset.h===e.humor));
  $$('.foto').forEach(f=>f.classList.toggle('activo', e.modo==='imagen' && f.dataset.n===e.imagen));
  const col = (e.color||'').toLowerCase();
  $$('#colores .color').forEach(b=>b.classList.toggle('activo', '#'+b.dataset.c===col));
  if(col && document.activeElement !== $('#colorLibre')) $('#colorLibre').value = col;
  $('#espacio').textContent = e.fs ? `${e.libreKB} KB libres` : 'Sin memoria (revisa el Partition Scheme)';
  actualizarTimer(e.timer);
  actualizarUtil(e.util);
}

$$('.modos button').forEach(b=>b.onclick=async()=>{ await api('/api/modo?m='+b.dataset.m); actualizar(); });
$$('#humores button').forEach(b=>b.onclick=async()=>{ await api('/api/humor?h='+b.dataset.h); actualizar(); });
$('#auto').onchange = e => api('/api/auto?on='+(e.target.checked?1:0));
$$('.btnMimo').forEach(b => b.onclick = async()=>{ await api('/api/mimo'); toast('Mimo enviado'); actualizar(); });
$('#brillo').oninput = e => { $('#brilloV').textContent = Math.round(e.target.value / 2.55) + '%'; };
$('#brillo').onchange = e => api('/api/brillo?v='+e.target.value);
$('#vozGuardar').onclick = async () => {
  const clave = $('#vozClave').value.trim();
  const r = await api('/api/ajustes', 'POST', new URLSearchParams({ vozClave: clave }));
  if (r && r.ok) { $('#vozClave').value = ''; toast(clave ? 'Clave guardada en PIPO' : 'Clave borrada'); actualizar(); }
};
$('#sonidoProbar').onclick = async () => {
  const r = await api('/api/util?que=sonido');
  if (r) toast(r.ok ? 'Debería sonar en el parlante' : 'PIPO no encuentra su audio');
};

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
$('#aTimer').onclick = async () => { await api('/api/timer?accion=iniciar&seg=300&etiqueta='); toast('Timer de 5 minutos'); actualizar(); };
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
      const del=document.createElement('button'); del.className='btn chico'; del.innerHTML=ico('trash'); del.title='Borrar'; del.setAttribute('aria-label','Borrar');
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
async function iniciarTimer(seg){
  await api(`/api/timer?accion=iniciar&seg=${seg}&etiqueta=${encodeURIComponent(limpiar($('#timerE').value.trim()))}`); actualizar();
}
$('#timerIniciar').onclick = () => {
  const seg = (+$('#timerM').value || 0) * 60 + (+$('#timerS').value || 0);
  if (seg <= 0) { toast('Pon un tiempo'); return; }
  iniciarTimer(seg);
};
$$('#presets button').forEach(b => b.onclick = () => iniciarTimer(b.dataset.min * 60));
$('#timerCancelar').onclick = async () => { await api('/api/timer?accion=cancelar'); actualizar(); };

// el anillo sigue bajando entre una consulta y la siguiente
let cuentaHasta = 0;
function pintarAnillo(){
  const T = estado.timer || {};
  const queda = T.activo && !T.fin ? Math.max(0, (cuentaHasta - Date.now()) / 1000) : 0;
  const parte = !T.activo ? 0 : (T.fin ? 1 : Math.min(1, queda / (T.dur || 1)));
  $('#timerGrande').textContent = !T.activo ? '00:00' : (T.fin ? '¡Tiempo!' : mmss(Math.ceil(queda)));
  $('#avance').style.strokeDashoffset = 326.73 * (1 - parte);
  $('#avance').style.opacity = parte > 0 ? 1 : 0;
  $('#anillo').classList.toggle('fin', !!(T.activo && T.fin));
}
setInterval(pintarAnillo, 250);

function itemVacio(ul, texto){ const li = document.createElement('li'); li.className = 'vacia'; li.textContent = texto; ul.appendChild(li); }

function actualizarTimer(T){
  if (!T) return;
  const hasta = Date.now() + T.rest * 1000;
  if (Math.abs(hasta - cuentaHasta) > 1500) cuentaHasta = hasta;
  $('#timerEstado').textContent = !T.activo ? 'Sin temporizador' : (T.fin ? 'Terminó' : (T.etq || 'Falta'));
  // mosaico "En curso" del inicio
  $('#tTool').classList.toggle('oculto', !T.activo);
  if (T.activo) { $('#tToolV').textContent = T.fin ? '¡Terminó!' : mmss(T.rest); $('#tToolD').textContent = T.etq || 'Temporizador'; }
  pintarAnillo();
}

// ---------- Día a día: dólar, clima por hora, listas y súper ----------
const peso = n => '$' + Math.round(n).toLocaleString('es-CL');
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
    const b = document.createElement('button'); b.className = 'btn chico'; b.innerHTML = ico('check');
    b.title = 'Listo (borrar)'; b.setAttribute('aria-label', 'Listo (borrar)'); b.onclick = () => lista(l, 'borrar', '&i=' + i);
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
      d.innerHTML = `${k === 0 ? 'Ahora' : (h.h >= 0 ? h.h + ' h' : '+' + k + ' h')}<b>${Math.round(h.t)}°</b><span class="${h.ll >= 40 ? 'lluvia' : ''}">${ico('drop')}${h.ll}%</span>`;
      d.title = h.c; hs.appendChild(d);
    });
  }
  const al = $('#alertaTxt');
  al.textContent = U.alerta ? U.alerta : (U.horas.length ? 'Sin alertas para las próximas horas' : 'Esperando el clima...');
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
const pesos = n => '$' + Math.round(n).toLocaleString('es-CL');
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
  if (/\b(dolar|dolares|cotizacion|verde)\b/.test(p) && !/\b(color|ojos|semaforo)\b/.test(p)) {
    const e = await estadoPipo(); if (!e || !e.util) return SIN_PIPO;
    if (!e.util.dolarOk) return 'Todavía no tengo el precio del dólar, dame un minuto.';
    pipo('/api/util', { que: 'dolar' });
    return `El dólar está a ${pesos(e.util.venta)} para la venta y ${pesos(e.util.compra)} para la compra.`;
  }

  // ---------- hora y fecha ----------
  if (/\bque hora (?:es|son)\b|\b(?:decime|dime|sabes|me decis|me dices) la hora\b|^(?:la )?hora$|\bhora es\b/.test(p)) {
    const a = new Date();
    return `Son las ${a.getHours()} y ${String(a.getMinutes()).padStart(2, '0')}.`;
  }
  if (/\bque (?:dia|fecha) (?:es|estamos|es hoy)\b|\b(?:dia|fecha) de hoy\b|\ba cuanto estamos\b|\bque dia es\b/.test(p)) {
    const a = new Date();
    return `Hoy es ${a.toLocaleDateString('es-CL', { weekday: 'long', day: 'numeric', month: 'long' })}.`;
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
  const region = { 'es-CL': 0, 'es-MX': 0, 'es-US': 0, 'es-419': 1, 'es-CO': 1, 'es-ES': 2 };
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
    if (v){ u.voice = v; u.lang = v.lang; } else u.lang = 'es-CL';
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
  if (fijo) anotar('sis', 'comando (sin IA)');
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
  ponerEstado('', escuchando ? 'Di "PIPO" y lo que necesites' : 'Toca el micrófono para que te escuche');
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
    if (escuchando) ponerEstado('', 'Di "PIPO" y lo que necesites');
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
  r.lang = 'es-CL'; r.continuous = true; r.interimResults = false;
  r.onresult = ev => { for (let i = ev.resultIndex; i < ev.results.length; i++) if (ev.results[i].isFinal) alEscuchar(ev.results[i][0].transcript.trim()); };
  r.onend = () => { if (escuchando) setTimeout(() => { try { rec.start(); } catch (e) {} }, 250); };
  r.onerror = ev => {
    if (ev.error === 'not-allowed' || ev.error === 'service-not-allowed'){
      anotar('sis', 'Chrome no deja usar el micrófono. Toca el candado de la barra de direcciones y permítelo.');
      detenerEscucha();
    } else if (ev.error === 'network') anotar('sis', 'El reconocimiento de voz necesita internet.');
  };
  return r;
}
function empezarEscucha(){
  contextoAudio();
  rec = rec || crearReconocimiento();
  escuchando = true;
  $('#mic').classList.add('on'); $('#mic').innerHTML = ico('stop'); $('#mic').title = 'Apagar el micrófono';
  try { rec.start(); } catch (e) {}
  ponerEstado('', 'Di "PIPO" y lo que necesites');
}
function detenerEscucha(){
  escuchando = false; clearTimeout(timerCharla); charlandoHasta = 0;
  try { rec && rec.stop(); } catch (e) {}
  $('#mic').classList.remove('on'); $('#mic').innerHTML = ico('mic'); $('#mic').title = 'Encender el micrófono';
  if (!ocupado) { ponerEstado('', 'Toca el micrófono para que te escuche'); pipo('/api/voz', { estado: 'fin' }); }
}
function ayudaMicrofono(){
  const origenes = [...new Set([location.origin.startsWith('http') ? location.origin : 'http://pipo.local', 'http://pipo.local'])].join(',');
  const box = $('#ayudaMic');
  box.innerHTML = !Reconocimiento
    ? 'Este navegador no tiene reconocimiento de voz. Usa <b>Google Chrome</b> (en el computador o en el celular). Mientras, puedes escribirle.'
    : `<b>Chrome solo presta el micrófono a páginas seguras</b>, y PIPO usa una dirección común (http). Se arregla una sola vez:
       <ol>
         <li>Abre una pestaña nueva, pega esto arriba (donde escribes las páginas) y presiona Enter: <code>chrome://flags/#unsafely-treat-insecure-origin-as-secure</code> <button class="btn chico" data-copiar="chrome://flags/#unsafely-treat-insecure-origin-as-secure">Copiar</button></li>
         <li>Se abre una página en inglés con una opción en amarillo. En su cuadro de texto escribe: <code>${origenes}</code> <button class="btn chico" data-copiar="${origenes}">Copiar</button></li>
         <li>A la derecha de esa opción cambia <b>Disabled</b> por <b>Enabled</b> y toca el botón azul <b>Relaunch</b> (Chrome se reinicia solo).</li>
         <li>Vuelve aquí, toca el micrófono y elige <b>"Permitir"</b>. En el celular es igual, desde Chrome.</li>
       </ol>
       Mientras tanto, puedes <b>escribirle</b>: te responde con voz igual.`;
  box.classList.remove('oculto');
  box.querySelectorAll('[data-copiar]').forEach(b => b.onclick = () => {
    navigator.clipboard?.writeText(b.dataset.copiar).then(() => toast('Copiado'), () => toast('Selecciónalo y cópialo a mano'));
  });
}
if (!MIC_POSIBLE) { $('#mic').classList.add('bloqueado'); $('#mic').innerHTML = ico('lock'); $('#estadoVoz').textContent = 'Micrófono bloqueado: toca el candado'; }
$('#mic').onclick = () => {
  if (!MIC_POSIBLE) { ayudaMicrofono(); return; }
  if (escuchando) detenerEscucha(); else empezarEscucha();
};
anotar('sis', MIC_POSIBLE ? 'Enciende el micrófono y háblale empezando con "PIPO...", o escríbele abajo.' : 'Escríbele abajo. Para hablarle con la voz toca el candado.');

irA(leerLocal('pipoTab', 'inicio'));
cargarGaleria();
setInterval(actualizar, 2000);
</script>
</body>
</html>
)PIPO";
