#pragma once
#include <Arduino.h>

static const char INDEX_HTML[] PROGMEM = R"FADEC_HTML(
<!DOCTYPE html>
<html lang="en" class="dark">
<head>
  <meta charset="UTF-8" />
  <meta name="viewport" content="width=device-width, initial-scale=1.0" />
  <title>KJ66 FADEC Control Panel - Passive Telemetry Monitor</title>
  <style>
    * { box-sizing: border-box; }
    html { color-scheme: dark; }
    body { margin: 0; }
    .min-h-screen { min-height: 100vh; }
    .flex { display: flex; }
    .flex-1 { flex: 1 1 0%; }
    .flex-col { flex-direction: column; }
    .flex-wrap { flex-wrap: wrap; }
    .grid { display: grid; }
    .grid-cols-1 { grid-template-columns: repeat(1, minmax(0, 1fr)); }
    .grid-cols-2 { grid-template-columns: repeat(2, minmax(0, 1fr)); }
    .grid-cols-4 { grid-template-columns: repeat(4, minmax(0, 1fr)); }
    .items-center { align-items: center; }
    .justify-between { justify-content: space-between; }
    .justify-center { justify-content: center; }
    .gap-1\.5 { gap: .375rem; }
    .gap-2 { gap: .5rem; }
    .gap-2\.5 { gap: .625rem; }
    .gap-3 { gap: .75rem; }
    .gap-3\.5 { gap: .875rem; }
    .gap-4 { gap: 1rem; }
    .mx-auto { margin-left: auto; margin-right: auto; }
    .mb-0\.5 { margin-bottom: .125rem; }
    .mb-1 { margin-bottom: .25rem; }
    .mb-1\.5 { margin-bottom: .375rem; }
    .mb-2 { margin-bottom: .5rem; }
    .mb-2\.5 { margin-bottom: .625rem; }
    .mb-3 { margin-bottom: .75rem; }
    .mt-1\.5 { margin-top: .375rem; }
    .mt-3 { margin-top: .75rem; }
    .p-1 { padding: .25rem; }
    .p-2 { padding: .5rem; }
    .p-2\.5 { padding: .625rem; }
    .p-3 { padding: .75rem; }
    .p-3\.5 { padding: .875rem; }
    .px-1 { padding-left: .25rem; padding-right: .25rem; }
    .px-1\.5 { padding-left: .375rem; padding-right: .375rem; }
    .px-2 { padding-left: .5rem; padding-right: .5rem; }
    .px-2\.5 { padding-left: .625rem; padding-right: .625rem; }
    .px-3 { padding-left: .75rem; padding-right: .75rem; }
    .px-4 { padding-left: 1rem; padding-right: 1rem; }
    .py-0\.5 { padding-top: .125rem; padding-bottom: .125rem; }
    .py-1 { padding-top: .25rem; padding-bottom: .25rem; }
    .py-1\.5 { padding-top: .375rem; padding-bottom: .375rem; }
    .py-2 { padding-top: .5rem; padding-bottom: .5rem; }
    .py-2\.5 { padding-top: .625rem; padding-bottom: .625rem; }
    .pt-1 { padding-top: .25rem; }
    .pt-1\.5 { padding-top: .375rem; }
    .pt-2\.5 { padding-top: .625rem; }
    .pb-2 { padding-bottom: .5rem; }
    .space-y-1\.5 > :not([hidden]) ~ :not([hidden]) { margin-top: .375rem; }
    .space-y-2 > :not([hidden]) ~ :not([hidden]) { margin-top: .5rem; }
    .w-full { width: 100%; }
    .h-full { height: 100%; }
    .w-2 { width: .5rem; }
    .w-3 { width: .75rem; }
    .w-3\.5 { width: .875rem; }
    .w-6 { width: 1.5rem; }
    .w-9 { width: 2.25rem; }
    .h-1\.5 { height: .375rem; }
    .h-2 { height: .5rem; }
    .h-3\.5 { height: .875rem; }
    .h-6 { height: 1.5rem; }
    .h-9 { height: 2.25rem; }
    .aspect-square { aspect-ratio: 1 / 1; }
    .max-w-\[1600px\] { max-width: 1600px; }
    .max-w-\[230px\] { max-width: 230px; }
    .max-w-\[260px\] { max-width: 260px; }
    .w-\[82px\] { width: 82px; }
    .h-\[66px\] { height: 66px; }
    .h-\[145px\] { height: 145px; }
    .h-\[220px\] { height: 220px; }
    .w-\[12\%\] { width: 12%; }
    .w-\[34\%\] { width: 34%; }
    .relative { position: relative; }
    .sticky { position: sticky; }
    .top-0 { top: 0; }
    .z-30 { z-index: 30; }
    .overflow-hidden { overflow: hidden; }
    .hidden { display: none !important; }
    .inline-block { display: inline-block; }
    .rounded { border-radius: .25rem; }
    .rounded-sm { border-radius: .125rem; }
    .rounded-lg { border-radius: .5rem; }
    .rounded-full { border-radius: 9999px; }
    .border { border: 1px solid #253142; }
    .border-b { border-bottom: 1px solid #253142; }
    .border-t { border-top: 1px solid #253142; }
    .border-slate-600 { border-color: #475569; }
    .border-slate-700 { border-color: #334155; }
    .border-slate-800 { border-color: #1e293b; }
    .border-slate-800\/60 { border-color: rgba(30,41,59,.6); }
    .border-slate-800\/80 { border-color: rgba(30,41,59,.8); }
    .border-slate-800\/90 { border-color: rgba(30,41,59,.9); }
    .border-cyan-400\/40 { border-color: rgba(34,211,238,.4); }
    .border-cyan-500\/30 { border-color: rgba(6,182,212,.3); }
    .border-cyan-500\/40 { border-color: rgba(6,182,212,.4); }
    .border-emerald-500\/50 { border-color: rgba(16,185,129,.5); }
    .border-red-500 { border-color: #ef4444; }
    .bg-slate-800 { background-color: #1e293b; }
    .bg-slate-900\/60 { background-color: rgba(15,23,42,.6); }
    .bg-slate-900\/70 { background-color: rgba(15,23,42,.7); }
    .bg-slate-900\/80 { background-color: rgba(15,23,42,.8); }
    .bg-slate-900\/90 { background-color: rgba(15,23,42,.9); }
    .bg-slate-950\/80 { background-color: rgba(2,6,23,.8); }
    .bg-cyan-400 { background-color: #22d3ee; }
    .bg-cyan-500 { background-color: #06b6d4; }
    .bg-cyan-500\/20 { background-color: rgba(6,182,212,.2); }
    .bg-amber-400 { background-color: #fbbf24; }
    .bg-emerald-500 { background-color: #10b981; }
    .bg-emerald-950\/80 { background-color: rgba(2,44,34,.8); }
    .bg-red-500 { background-color: #ef4444; }
    .bg-red-600 { background-color: #dc2626; }
    .bg-red-950\/90 { background-color: rgba(69,10,10,.9); }
    .bg-gradient-to-b[class~="from-[#13202e]"][class~="to-[#0f1620]"] {
      background: linear-gradient(to bottom, #13202e, #0f1620);
    }
    .text-white { color: #fff; }
    .text-slate-950 { color: #020617; }
    .text-slate-200 { color: #e2e8f0; }
    .text-slate-300 { color: #cbd5e1; }
    .text-slate-400 { color: #94a3b8; }
    .text-slate-500 { color: #64748b; }
    .text-cyan-300 { color: #67e8f9; }
    .text-cyan-300\/90 { color: rgba(103,232,249,.9); }
    .text-cyan-400 { color: #22d3ee; }
    .text-emerald-300 { color: #6ee7b7; }
    .text-emerald-400 { color: #34d399; }
    .text-amber-400 { color: #fbbf24; }
    .text-red-200 { color: #fecaca; }
    .text-red-300\/80 { color: rgba(252,165,165,.8); }
    .text-red-400 { color: #f87171; }
    .text-xs { font-size: .75rem; line-height: 1rem; }
    .text-sm { font-size: .875rem; line-height: 1.25rem; }
    .text-base { font-size: 1rem; line-height: 1.5rem; }
    .text-\[9px\] { font-size: 9px; line-height: 1.25; }
    .text-\[10px\] { font-size: 10px; line-height: 1.25; }
    .text-\[11px\] { font-size: 11px; line-height: 1.35; }
    .text-center { text-align: center; }
    .font-mono { font-family: "SFMono-Regular", Consolas, "Liberation Mono", monospace; }
    .font-medium { font-weight: 500; }
    .font-semibold { font-weight: 600; }
    .font-bold { font-weight: 700; }
    .font-normal { font-weight: 400; }
    .leading-tight { line-height: 1.25; }
    .tracking-wide { letter-spacing: .025em; }
    .tracking-wider { letter-spacing: .05em; }
    .opacity-75 { opacity: .75; }
    .select-none { user-select: none; }
    .cursor-pointer { cursor: pointer; }
    .shadow-inner { box-shadow: inset 0 2px 4px rgba(0,0,0,.35); }
    .shadow-lg { box-shadow: 0 10px 15px -3px rgba(0,0,0,.35); }
    .transition { transition: color .15s, background-color .15s, border-color .15s, opacity .15s; }
    .animate-ping { animation: ping 1.5s cubic-bezier(0,0,.2,1) infinite; }
    .animate-pulse { animation: pulse 2s cubic-bezier(.4,0,.6,1) infinite; }
    @keyframes ping { 75%,100% { transform: scale(1.7); opacity: 0; } }
    @keyframes pulse { 50% { opacity: .5; } }
    [class~="hover:bg-slate-700"]:hover { background-color: #334155; }
    [class~="hover:text-white"]:hover { color: #fff; }

    @media (min-width: 640px) {
      [class~="sm:gap-3"] { gap: .75rem; }
      [class~="sm:grid-cols-6"] { grid-template-columns: repeat(6,minmax(0,1fr)); }
      [class~="sm:p-4"] { padding: 1rem; }
      [class~="sm:inline"] { display: inline; }
      [class~="sm:text-sm"] { font-size: .875rem; line-height: 1.25rem; }
      [class~="sm:text-base"] { font-size: 1rem; line-height: 1.5rem; }
      [class~="sm:text-lg"] { font-size: 1.125rem; line-height: 1.75rem; }
      [class~="sm:h-[245px]"] { height: 245px; }
    }
    @media (min-width: 768px) {
      [class~="md:inline"] { display: inline; }
    }
    @media (min-width: 1024px) {
      [class~="lg:grid-cols-12"] { grid-template-columns: repeat(12,minmax(0,1fr)); }
      [class~="lg:col-span-3"] { grid-column: span 3 / span 3; }
      [class~="lg:col-span-6"] { grid-column: span 6 / span 6; }
    }

    /* Industrial Avionics Custom Styles */
    body {
      background-color: #0b0f14;
      color: #e2e8f0;
      font-family: -apple-system, BlinkMacSystemFont, "Segoe UI", Roboto, Arial, sans-serif;
      overflow-x: hidden;
    }

    .panel-box {
      background: linear-gradient(180deg, #151c26 0%, #11161f 100%);
      border: 1px solid #253142;
      box-shadow: 0 4px 20px rgba(0, 0, 0, 0.45), inset 0 1px 0 rgba(255, 255, 255, 0.04);
      border-radius: 10px;
    }
    .panel-box.border-cyan-500\/30 {
      border-color: rgba(6,182,212,.3);
    }
    .panel-box.bg-gradient-to-b[class~="from-[#13202e]"][class~="to-[#0f1620]"] {
      background: linear-gradient(to bottom, #13202e, #0f1620);
    }

    .header-bar {
      background: linear-gradient(90deg, #102a43 0%, #163a5c 50%, #0f253a 100%);
      border-bottom: 1px solid #2a4d6e;
    }

    /* Passive Read-Only Bar for RC Throttle */
    .rc-bar-track {
      height: 10px;
      border-radius: 999px;
      background: #0b0f14;
      border: 1px solid #2c3a4f;
      overflow: hidden;
      position: relative;
    }
    .rc-bar-fill {
      height: 100%;
      width: 0%;
      background: linear-gradient(90deg, #1e90ff, #00d2ff);
      box-shadow: 0 0 10px rgba(0, 210, 255, 0.6);
      transition: width 0.15s ease-out;
    }

    /* State Machine Node Glows */
    .sm-node {
      transition: all 0.25s ease;
      border: 1px solid #2c3a4f;
      background-color: #18202c;
      color: #8b9bb4;
    }
    .sm-node.active-green {
      background-color: #10b981;
      border-color: #34d399;
      color: #06281e;
      font-weight: 700;
      box-shadow: 0 0 16px rgba(16, 185, 129, 0.55);
    }
    .sm-node.active-cyan {
      background-color: #00d2ff;
      border-color: #7dd3fc;
      color: #06202b;
      font-weight: 700;
      box-shadow: 0 0 16px rgba(0, 210, 255, 0.55);
    }
    .sm-node.active-amber {
      background-color: #f59e0b;
      border-color: #fcd34d;
      color: #271702;
      font-weight: 700;
      box-shadow: 0 0 16px rgba(245, 158, 11, 0.55);
    }
    .sm-node.active-red {
      background-color: #ef4444;
      border-color: #fca5a5;
      color: #ffffff;
      font-weight: 700;
      box-shadow: 0 0 18px rgba(239, 68, 68, 0.75);
      animation: pulseAlert 1s infinite;
    }

    @keyframes pulseAlert {
      0%, 100% { opacity: 1; }
      50% { opacity: 0.72; }
    }

    /* Custom Scrollbar */
    ::-webkit-scrollbar {
      width: 6px;
      height: 6px;
    }
    ::-webkit-scrollbar-track {
      background: #0b0f14;
    }
    ::-webkit-scrollbar-thumb {
      background: #253142;
      border-radius: 3px;
    }
  </style>
</head>
<body class="min-h-screen flex flex-col select-none">

  <!-- TOP AVIONICS HEADER BAR -->
  <header class="header-bar px-4 py-2.5 flex flex-wrap items-center justify-between gap-3 sticky top-0 z-30 shadow-lg">
    <div class="flex items-center gap-3">
      <!-- Turbine Rotor SVG Emblem -->
      <div class="w-9 h-9 rounded-lg bg-slate-900/80 border border-cyan-500/40 flex items-center justify-center shadow-inner">
        <svg id="header-rotor-icon" class="w-6 h-6 text-cyan-400" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.8">
          <circle cx="12" cy="12" r="9" stroke-opacity="0.4"/>
          <circle cx="12" cy="12" r="2.5" fill="currentColor"/>
          <path d="M12 3C13.5 6 13.5 8 12 9.5M21 12C18 13.5 16 13.5 14.5 12M12 21C10.5 18 10.5 16 12 14.5M3 12C6 10.5 8 10.5 9.5 12M18.36 5.64C16.8 8.3 15.4 9.5 13.7 10.3M18.36 18.36C15.7 16.8 14.5 15.4 13.7 13.7M5.64 18.36C7.2 15.7 8.6 14.5 10.3 13.7M5.64 5.64C8.3 7.2 9.5 8.6 10.3 10.3" stroke-linecap="round"/>
        </svg>
      </div>
      <div>
        <h1 class="text-base sm:text-lg font-bold tracking-wide text-white leading-tight">
          KJ66 FADEC Control Panel <span class="hidden md:inline font-normal text-cyan-300/90">- Passive Telemetry Monitor</span>
        </h1>
        <div class="flex items-center gap-3 text-[11px] font-mono text-slate-300">
          <span class="flex items-center gap-1.5">
            <span id="conn-dot" class="w-2 h-2 rounded-full bg-amber-400 animate-ping"></span>
            <span id="conn-label">CONNECTING ESP32 WS...</span>
          </span>
          <span class="text-slate-500">|</span>
          <span>AP: <strong class="text-cyan-300">KJ66_FADEC_AP</strong></span>
          <span class="hidden sm:inline text-slate-500">|</span>
          <span class="hidden sm:inline">RATE: <strong id="header-rate-badge" class="text-emerald-400">5 Hz (200 ms)</strong></span>
        </div>
      </div>
    </div>

    <!-- Header Passive Status & Data Source Switcher -->
    <div class="flex items-center gap-2 sm:gap-3">
      <!-- Passive Read-Only Lock Badge -->
      <div class="px-3 py-1.5 rounded-lg bg-emerald-950/80 border border-emerald-500/50 text-emerald-300 font-mono font-bold text-xs tracking-wider flex items-center gap-1.5">
        <svg class="w-3.5 h-3.5 text-emerald-400" fill="none" stroke="currentColor" stroke-width="2.2" viewBox="0 0 24 24">
          <path stroke-linecap="round" stroke-linejoin="round" d="M12 15v2m-6 4h12a2 2 0 002-2v-6a2 2 0 00-2-2H6a2 2 0 00-2 2v6a2 2 0 002 2zm10-10V7a4 4 0 00-8 0v4h8z"/>
        </svg>
        <span>PASSIVE RX ONLY</span>
      </div>

      <!-- Data Source Switcher (ESP32 Live vs Offline Demo) -->
      <div class="flex items-center bg-slate-900/90 border border-slate-700 rounded-lg p-1 text-xs font-mono">
        <button id="btn-mode-ws" onclick="setSourceMode('WS')" class="px-2.5 py-1 rounded bg-cyan-500 text-slate-950 font-bold transition cursor-pointer" title="Receive passive packets from ESP32 ws://192.168.4.1/ws">
          ESP32 WS
        </button>
        <button id="btn-mode-sim" onclick="setSourceMode('SIM')" class="px-2.5 py-1 rounded text-slate-400 hover:text-white transition cursor-pointer" title="Local passive playback demo when ESP32 is disconnected">
          OFFLINE DEMO
        </button>
      </div>
    </div>
  </header>

  <!-- ALERT BANNER (Driven Exclusively by ESP32 Core 1 Fault Telemetry) -->
  <div id="alert-banner" class="hidden bg-red-950/90 border-b border-red-500 px-4 py-2 text-xs sm:text-sm font-mono text-red-200 flex items-center justify-between">
    <div class="flex items-center gap-2">
      <span class="px-1.5 py-0.5 bg-red-600 text-white font-bold rounded text-[10px]">ESP32 FAULT</span>
      <span id="alert-message">OVERTEMP CUTOFF TRIGGERED - EGT EXCEEDED LIMIT</span>
    </div>
    <span class="text-[11px] text-red-300/80">HARDWARE INTERLOCK ACTIVE ON CORE 1</span>
  </div>

  <!-- MAIN 3-COLUMN TELEMETRY & PASSIVE MONITOR WORKSPACE -->
  <main class="flex-1 p-3 sm:p-4 max-w-[1600px] w-full mx-auto grid grid-cols-1 lg:grid-cols-12 gap-3.5">

    <!-- =================================================================== -->
    <!-- COLUMN 1 (LEFT): PRIMARY ANALOG/DIGITAL GAUGES IN <CANVAS> (3 COLS) -->
    <!-- =================================================================== -->
    <section class="lg:col-span-3 panel-box p-3.5 flex flex-col justify-between gap-3">
      <!-- Primary Main Gauge: RPM (0 - 130k) -->
      <div class="flex flex-col items-center">
        <div class="w-full flex justify-between items-center text-[11px] font-mono text-slate-400 px-1 mb-0.5">
          <span>ROTOR SPEED (PCNT)</span>
          <span>PEAK: <strong id="peak-rpm-display" class="text-cyan-400">0.0k</strong></span>
        </div>
        <div class="relative w-full max-w-[260px] aspect-square flex items-center justify-center">
          <canvas id="canvas-rpm-gauge" class="w-full h-full"></canvas>
        </div>
      </div>

      <div class="border-t border-slate-800/90"></div>

      <!-- Secondary Gauge: EGT (Exhaust Gas Temp 0 - 900 °C) -->
      <div class="flex flex-col items-center">
        <div class="w-full flex justify-between items-center text-[11px] font-mono text-slate-400 px-1 mb-0.5">
          <span>EXHAUST GAS TEMP (MAX6675)</span>
          <span>PEAK: <strong id="peak-egt-display" class="text-amber-400">25°C</strong></span>
        </div>
        <div class="relative w-full max-w-[230px] h-[145px] flex items-center justify-center">
          <canvas id="canvas-egt-gauge" class="w-full h-full"></canvas>
        </div>
      </div>

      <div class="border-t border-slate-800/90"></div>

      <!-- Mini Circular Gauges (2x2 Grid) -->
      <div class="grid grid-cols-2 gap-2.5 pt-1">
        <!-- Mini Gauge 1: Pump Voltage -->
        <div class="bg-slate-900/60 border border-slate-800 rounded-lg p-2 flex flex-col items-center">
          <span class="text-[11px] font-medium text-slate-300 mb-1">Battery Voltage (V)</span>
          <div class="w-[82px] h-[66px]">
            <canvas id="canvas-mini-volt" class="w-full h-full"></canvas>
          </div>
        </div>

        <!-- Mini Gauge 2: Battery % -->
        <div class="bg-slate-900/60 border border-slate-800 rounded-lg p-2 flex flex-col items-center">
          <span class="text-[11px] font-medium text-slate-300 mb-1">Battery (%)</span>
          <div class="w-[82px] h-[66px]">
            <canvas id="canvas-mini-batt" class="w-full h-full"></canvas>
          </div>
        </div>

        <!-- Mini Gauge 3: Radio Input % -->
        <div class="bg-slate-900/60 border border-slate-800 rounded-lg p-2 flex flex-col items-center">
          <span class="text-[11px] font-medium text-slate-300 mb-1">Radio Input (%)</span>
          <div class="w-[82px] h-[66px]">
            <canvas id="canvas-mini-rc" class="w-full h-full"></canvas>
          </div>
        </div>

        <!-- Mini Gauge 4: Pump PWM % -->
        <div class="bg-slate-900/60 border border-slate-800 rounded-lg p-2 flex flex-col items-center">
          <span class="text-[11px] font-medium text-slate-300 mb-1">Pump PWM (%)</span>
          <div class="w-[82px] h-[66px]">
            <canvas id="canvas-mini-pwm" class="w-full h-full"></canvas>
          </div>
        </div>
      </div>
    </section>

    <!-- =================================================================== -->
    <!-- COLUMN 2 (CENTER): TELEMETRY CHART, STATE MACHINE & RC MONITOR (6 COLS) -->
    <!-- =================================================================== -->
    <section class="lg:col-span-6 flex flex-col gap-3.5">

      <!-- Real-Time 60s Telemetry Chart -->
      <div class="panel-box p-3.5 flex flex-col">
        <div class="flex flex-wrap items-center justify-between gap-2 mb-2">
          <div>
            <h2 class="text-sm sm:text-base font-semibold text-white">System Status &amp; Telemetry</h2>
            <p class="text-[11px] font-mono text-slate-400">Passive Stream (200 ms / 5 Hz) • Last 60 Seconds Window</p>
          </div>
          <!-- Chart Legend -->
          <div class="flex items-center gap-4 text-xs font-mono bg-slate-900/80 px-3 py-1.5 rounded-lg border border-slate-800">
            <span class="flex items-center gap-1.5 text-cyan-400">
              <span class="w-3 h-1.5 rounded-sm bg-cyan-400 inline-block"></span>
              RPM (x1000)
            </span>
            <span class="flex items-center gap-1.5 text-red-400">
              <span class="w-3 h-1.5 rounded-sm bg-red-500 inline-block"></span>
              EGT (°C)
            </span>
          </div>
        </div>
        <div class="w-full h-[220px] sm:h-[245px] relative">
          <canvas id="canvas-telemetry-chart" class="w-full h-full rounded-lg"></canvas>
        </div>
      </div>

      <!-- Control State Machine Flowchart -->
      <div class="panel-box p-3.5">
        <div class="flex flex-wrap items-center justify-between gap-2 mb-3">
          <div>
            <h2 class="text-sm sm:text-base font-semibold text-white">Control State Machine</h2>
            <p class="text-[11px] font-mono text-slate-400">Core 1 Deterministic Execution Sequence (100 Hz Loop)</p>
          </div>
          <div class="flex items-center gap-2 font-mono text-xs">
            <span class="text-slate-400">ACTIVE STATE:</span>
            <span id="sm-badge-text" class="px-2.5 py-0.5 rounded bg-slate-800 border border-slate-600 text-cyan-300 font-bold">
              OFF / READY
            </span>
          </div>
        </div>

        <!-- Horizontal Flowchart Diagram -->
        <div class="grid grid-cols-2 sm:grid-cols-6 gap-2 items-center text-center font-mono text-[11px]">
          <div id="node-OFF" class="sm-node active-cyan rounded-lg py-2.5 px-1.5 flex flex-col items-center justify-center">
            <span class="text-[9px] opacity-75">STATE 0</span>
            <span>OFF / READY</span>
          </div>

          <div id="node-PREHEAT" class="sm-node rounded-lg py-2.5 px-1.5 flex flex-col items-center justify-center">
            <span class="text-[9px] opacity-75">STATE 1</span>
            <span>PRE-HEAT</span>
          </div>

          <div id="node-IGNITION" class="sm-node rounded-lg py-2.5 px-1.5 flex flex-col items-center justify-center">
            <span class="text-[9px] opacity-75">STATE 2</span>
            <span>IGNITION</span>
          </div>

          <div id="node-RAMPUP" class="sm-node rounded-lg py-2.5 px-1.5 flex flex-col items-center justify-center">
            <span class="text-[9px] opacity-75">STATE 3</span>
            <span>RAMP-UP</span>
          </div>

          <div id="node-RUNNING" class="sm-node rounded-lg py-2.5 px-1.5 flex flex-col items-center justify-center">
            <span class="text-[9px] opacity-75">STATE 4</span>
            <span>RUNNING</span>
          </div>

          <div id="node-COOLING" class="sm-node rounded-lg py-2.5 px-1.5 flex flex-col items-center justify-center">
            <span class="text-[9px] opacity-75">STATE 5/ERR</span>
            <span id="node-cooling-label">COOLING</span>
          </div>
        </div>

        <!-- Hardware Actuator Sub-Status Indicators -->
        <div class="grid grid-cols-4 gap-2 mt-3 pt-2.5 border-t border-slate-800/80 font-mono text-[11px]">
          <div class="bg-slate-900/70 rounded px-2.5 py-1.5 flex items-center justify-between border border-slate-800">
            <span class="text-slate-400">STARTER</span>
            <span id="act-starter" class="text-slate-500 font-bold">OFF</span>
          </div>
          <div class="bg-slate-900/70 rounded px-2.5 py-1.5 flex items-center justify-between border border-slate-800">
            <span class="text-slate-400">GLOW PLUG</span>
            <span id="act-glow" class="text-slate-500 font-bold">OFF</span>
          </div>
          <div class="bg-slate-900/70 rounded px-2.5 py-1.5 flex items-center justify-between border border-slate-800">
            <span class="text-slate-400">GAS VALVE</span>
            <span id="act-gas" class="text-slate-500 font-bold">CLOSED</span>
          </div>
          <div class="bg-slate-900/70 rounded px-2.5 py-1.5 flex items-center justify-between border border-slate-800">
            <span class="text-slate-400">FUEL PUMP</span>
            <span id="act-fuel" class="text-slate-500 font-bold">0.0%</span>
          </div>
        </div>
      </div>

      <!-- Passive RC Receiver Signal Monitor (Read-Only Telemetry Bar) -->
      <div class="panel-box p-3.5 border-cyan-500/30 bg-gradient-to-b from-[#13202e] to-[#0f1620]">
        <div class="flex flex-wrap items-center justify-between gap-2 mb-2.5">
          <div class="flex items-center gap-2">
            <span class="px-2 py-0.5 rounded bg-cyan-500/20 border border-cyan-400/40 text-cyan-300 font-mono text-[10px] font-bold">
              RC RECEIVER TELEMETRY
            </span>
            <h3 class="text-xs sm:text-sm font-semibold text-white">Physical Transmitter Stick Position (Read-Only)</h3>
          </div>
          <span class="text-[11px] font-mono text-slate-400">
            Pulse Width: <strong id="rc-pulse-us" class="text-cyan-300">1000 µs</strong>
          </span>
        </div>

        <div>
          <div class="flex justify-between text-[11px] font-mono text-slate-400 mb-1.5">
            <span>CH3 THROTTLE INPUT</span>
            <span id="rc-throttle-pct" class="text-white font-bold">0% (TRIM LOW)</span>
          </div>
          <div class="rc-bar-track">
            <div id="rc-bar-fill" class="rc-bar-fill"></div>
          </div>
          <div class="flex justify-between text-[10px] font-mono text-slate-500 mt-1.5">
            <span>1000 µs (0% Stop)</span>
            <span>1250 µs (25%)</span>
            <span>1500 µs (50%)</span>
            <span>1750 µs (75%)</span>
            <span>2000 µs (100% Max)</span>
          </div>
        </div>
      </div>

    </section>

    <!-- =================================================================== -->
    <!-- COLUMN 3 (RIGHT): FIRMWARE PROFILES (READ-ONLY) & WI-FI LINK (3 COLS) -->
    <!-- =================================================================== -->
    <section class="lg:col-span-3 flex flex-col gap-3.5">

      <!-- Firmware Calibration Parameters (Read-Only Reference) -->
      <div class="panel-box p-3.5 flex flex-col gap-2.5">
        <div class="flex items-center justify-between border-b border-slate-800 pb-2">
          <h2 class="text-sm font-semibold text-white">Firmware Limits (NVS)</h2>
          <span class="text-[10px] font-mono px-2 py-0.5 rounded bg-slate-800 text-emerald-400 border border-slate-700">
            READ-ONLY
          </span>
        </div>

        <div class="space-y-2 text-xs font-mono">
          <div class="flex items-center justify-between gap-2 py-0.5 border-b border-slate-800/60">
            <span class="text-slate-300">Pump Start PWM</span>
            <span class="text-white font-bold">18.0 %</span>
          </div>

          <div class="flex items-center justify-between gap-2 py-0.5 border-b border-slate-800/60">
            <span class="text-slate-300">Idle RPM Target</span>
            <span class="text-white font-bold">33.0 k</span>
          </div>

          <div class="flex items-center justify-between gap-2 py-0.5 border-b border-slate-800/60">
            <span class="text-slate-300">Max Governed RPM</span>
            <span class="text-white font-bold">120.0 k</span>
          </div>

          <div class="flex items-center justify-between gap-2 py-0.5 border-b border-slate-800/60">
            <span class="text-slate-300">EGT Max Cutoff</span>
            <span class="text-amber-400 font-bold">830 °C</span>
          </div>

          <div class="flex items-center justify-between gap-2 py-0.5 border-b border-slate-800/60">
            <span class="text-slate-300">Ramp Up Rate</span>
            <span class="text-white font-bold">4.2 %/s</span>
          </div>

          <div class="flex items-center justify-between gap-2 py-0.5">
            <span class="text-slate-300">Ramp Down Rate</span>
            <span class="text-white font-bold">3.5 %/s</span>
          </div>
        </div>

        <!-- Local Browser View Reset (Does NOT send anything to ESP32) -->
        <div class="pt-1.5 font-mono text-xs">
          <button onclick="resetLocalTripLog()" class="w-full py-2 px-3 rounded-lg bg-slate-800 hover:bg-slate-700 text-slate-200 font-semibold border border-slate-600 transition cursor-pointer">
            [RESET LOCAL VIEW / PEAKS]
          </button>
          <p class="text-[10px] font-mono text-slate-500 text-center mt-1.5">
            Zero-command mode: Browser never transmits to ESP32
          </p>
        </div>
      </div>

      <!-- Wi-Fi Telemetry Status & Dual-Core Architecture Card -->
      <div class="panel-box p-3.5 flex-1 flex flex-col justify-between gap-2.5">
        <div>
          <div class="flex items-center justify-between border-b border-slate-800 pb-2 mb-2.5">
            <h2 class="text-sm font-semibold text-white">Wi-Fi Telemetry Status</h2>
            <span id="wifi-status-dot" class="w-2 h-2 rounded-full bg-amber-400"></span>
          </div>

          <div class="space-y-1.5 font-mono text-xs">
            <div class="flex justify-between">
              <span class="text-slate-400">SSID:</span>
              <span class="text-white font-semibold">KJ66_FADEC_AP</span>
            </div>
            <div class="flex justify-between">
              <span class="text-slate-400">Endpoint:</span>
              <span class="text-cyan-400 font-semibold">192.168.4.1/ws</span>
            </div>
            <div class="flex justify-between">
              <span class="text-slate-400">Packets Rx:</span>
              <span id="rx-packet-count" class="text-emerald-400 font-semibold">0</span>
            </div>
            <div class="flex justify-between">
              <span class="text-slate-400">Last Packet Age:</span>
              <span id="rx-packet-age" class="text-slate-300 font-semibold">-- ms</span>
            </div>
            <div class="flex justify-between">
              <span class="text-slate-400">Stream Period:</span>
              <span class="text-cyan-300 font-bold">200 ms (5 Hz)</span>
            </div>
          </div>
        </div>

        <!-- Dual-Core Architecture Load Telemetry -->
        <div class="bg-slate-950/80 border border-slate-800 rounded-lg p-2.5 font-mono text-[10px] space-y-1.5">
          <div class="flex justify-between items-center">
            <span class="text-emerald-400 font-bold">CORE 1 (APP_CPU)</span>
            <span class="text-slate-300">FADEC RT + OLED: 100 Hz</span>
          </div>
          <div class="w-full bg-slate-800 h-1.5 rounded-full overflow-hidden">
            <div class="bg-emerald-500 h-full w-[34%]"></div>
          </div>

          <div class="flex justify-between items-center pt-1">
            <span class="text-cyan-400 font-bold">CORE 0 (PRO_CPU)</span>
            <span class="text-slate-300">AP + Passive WS (200ms)</span>
          </div>
          <div class="w-full bg-slate-800 h-1.5 rounded-full overflow-hidden">
            <div class="bg-cyan-500 h-full w-[12%]"></div>
          </div>
        </div>
      </div>

    </section>
  </main>

  <!-- ======================================================================= -->
  <!-- JAVASCRIPT ENGINE: PASSIVE WEBSOCKET CLIENT & <CANVAS> GAUGE RENDERER   -->
  <!-- ======================================================================= -->
  <script>
    /**
     * =========================================================================
     * 1. SYSTEM STATE (Passive Mirror of ESP32 Core 1 TelemetrySnapshot)
     * =========================================================================
     */
    const FADEC_STATES = {
      OFF: 'OFF',
      PREHEAT: 'PREHEAT',
      IGNITION: 'IGNITION',
      RAMPUP: 'RAMPUP',
      RUNNING: 'RUNNING',
      COOLING: 'COOLING',
      ERROR: 'ERROR'
    };

    const EGT_MAX_CUTOFF = 830;

    // Real-time Telemetry Data Structure (Updated strictly by incoming WS JSON)
    let telemetry = {
      rpm: 0,              // Actual RPM (0 - 130,000)
      egt: 25.0,           // Exhaust Gas Temperature (°C)
      pumpVoltage: 11.8,   // 3S LiPo Voltage (V)
      batteryPct: 82,      // Battery State of Charge (%)
      radioInputPct: 0,    // RC Pulse 1000-2000us mapped to 0-100%
      rcPulseUs: 1000,     // Raw RC pulse width in microseconds
      pumpPwm: 0.0,        // Current fuel pump PWM duty cycle (%)
      state: FADEC_STATES.OFF,
      faultReason: '',
      actuators: {
        starter: false,
        glow: false,
        gas: false
      },
      peakRpm: 0,
      peakEgt: 25.0
    };

    // History buffer for 60-second chart (1 sample per second = 60 points)
    const HISTORY_SECONDS = 60;
    let historyBuffer = {
      rpmK: new Array(HISTORY_SECONDS).fill(0),
      egt: new Array(HISTORY_SECONDS).fill(25)
    };

    // Passive Runtime & Connection Variables
    let sourceMode = 'WS'; // 'WS' (ESP32 Live Passive) or 'SIM' (Offline Playback Demo)
    let ws = null;
    let wsReconnectTimer = null;
    let rxPacketCount = 0;
    let lastRxTimeMs = 0;
    let lastChartPushTime = 0;
    let demoPhase = 0;

    /**
     * =========================================================================
     * 2. INITIALIZATION
     * =========================================================================
     */
    window.addEventListener('DOMContentLoaded', () => {
      setupHighDPICanvases();
      window.addEventListener('resize', setupHighDPICanvases);

      // Connect immediately in Passive ESP32 WebSocket mode
      connectWebSocket();

      // Render loop synchronized with 200 ms (5 Hz) telemetry cadence
      setInterval(() => {
        if (sourceMode === 'SIM') {
          stepOfflinePassiveDemo();
        }
        renderAllVisuals();
      }, 200);
    });

    function resetLocalTripLog() {
      telemetry.peakRpm = telemetry.rpm;
      telemetry.peakEgt = telemetry.egt;
      historyBuffer.rpmK = new Array(HISTORY_SECONDS).fill(telemetry.rpm / 1000);
      historyBuffer.egt = new Array(HISTORY_SECONDS).fill(telemetry.egt);
      renderAllVisuals();
    }

    /**
     * =========================================================================
     * 3. PASSIVE ESP32 WEBSOCKET CLIENT (Zero Outgoing Commands)
     * =========================================================================
     */
    function setSourceMode(mode) {
      sourceMode = mode;
      const btnSim = document.getElementById('btn-mode-sim');
      const btnWs = document.getElementById('btn-mode-ws');
      const connDot = document.getElementById('conn-dot');
      const connLabel = document.getElementById('conn-label');
      const wifiDot = document.getElementById('wifi-status-dot');

      if (mode === 'SIM') {
        clearTimeout(wsReconnectTimer);
        if (ws) { ws.close(); ws = null; }
        btnSim.className = 'px-2.5 py-1 rounded bg-cyan-500 text-slate-950 font-bold transition cursor-pointer';
        btnWs.className = 'px-2.5 py-1 rounded text-slate-400 hover:text-white transition cursor-pointer';
        connDot.className = 'w-2 h-2 rounded-full bg-cyan-400 animate-pulse';
        wifiDot.className = 'w-2 h-2 rounded-full bg-cyan-400';
        connLabel.textContent = 'OFFLINE PASSIVE DEMO';
      } else {
        btnWs.className = 'px-2.5 py-1 rounded bg-cyan-500 text-slate-950 font-bold transition cursor-pointer';
        btnSim.className = 'px-2.5 py-1 rounded text-slate-400 hover:text-white transition cursor-pointer';
        connectWebSocket();
      }
    }

    function connectWebSocket() {
      if (sourceMode !== 'WS') return;
      clearTimeout(wsReconnectTimer);

      const host = window.location.hostname || '192.168.4.1';
      const dynamicWsUrl = `ws://${host}/ws`;

      const connDot = document.getElementById('conn-dot');
      const connLabel = document.getElementById('conn-label');
      const wifiDot = document.getElementById('wifi-status-dot');

      connDot.className = 'w-2 h-2 rounded-full bg-amber-400 animate-ping';
      wifiDot.className = 'w-2 h-2 rounded-full bg-amber-400';
      connLabel.textContent = `CONNECTING ws://${host}/ws...`;

      try {
        ws = new WebSocket(dynamicWsUrl);

        ws.onopen = () => {
          connDot.className = 'w-2 h-2 rounded-full bg-emerald-400';
          wifiDot.className = 'w-2 h-2 rounded-full bg-emerald-400';
          connLabel.textContent = `ESP32 LIVE PASSIVE (${host})`;
        };

        ws.onmessage = (event) => {
          try {
            const data = JSON.parse(event.data);
            if (typeof data.rpm === 'number') telemetry.rpm = data.rpm;
            if (typeof data.egt === 'number') telemetry.egt = data.egt;
            if (typeof data.vbat === 'number') telemetry.pumpVoltage = data.vbat;
            if (typeof data.batt === 'number') telemetry.batteryPct = data.batt;
            if (typeof data.rc === 'number') telemetry.radioInputPct = data.rc;
            if (typeof data.rcUs === 'number') telemetry.rcPulseUs = data.rcUs;
            if (typeof data.pwm === 'number') telemetry.pumpPwm = data.pwm;
            if (data.state) telemetry.state = data.state;
            telemetry.faultReason = data.fault || '';
            if (data.act) telemetry.actuators = data.act;

            // Track local peaks
            if (telemetry.rpm > telemetry.peakRpm) telemetry.peakRpm = telemetry.rpm;
            if (telemetry.egt > telemetry.peakEgt) telemetry.peakEgt = telemetry.egt;

            rxPacketCount++;
            lastRxTimeMs = Date.now();
            document.getElementById('rx-packet-count').textContent = rxPacketCount;
          } catch (err) {
            console.error('Invalid telemetry JSON:', err);
          }
        };

        ws.onerror = () => {
          ws.close();
        };

        ws.onclose = () => {
          if (sourceMode === 'WS') {
            connDot.className = 'w-2 h-2 rounded-full bg-red-500';
            wifiDot.className = 'w-2 h-2 rounded-full bg-red-500';
            connLabel.textContent = 'ESP32 DISCONNECTED — RETRYING...';
            wsReconnectTimer = setTimeout(connectWebSocket, 1500);
          }
        };
      } catch (e) {
        connDot.className = 'w-2 h-2 rounded-full bg-red-500';
        wifiDot.className = 'w-2 h-2 rounded-full bg-red-500';
        connLabel.textContent = 'WS CONNECTION ERROR';
        wsReconnectTimer = setTimeout(connectWebSocket, 2000);
      }
    }

    /**
     * =========================================================================
     * 4. OFFLINE PASSIVE PLAYBACK DEMO (For Visual Verification Without ESP32)
     * =========================================================================
     */
    function stepOfflinePassiveDemo() {
      demoPhase = (demoPhase + 0.2) % 42;

      if (demoPhase < 4) {
        telemetry.state = FADEC_STATES.PREHEAT;
        telemetry.rpm = 4200;
        telemetry.egt = 54;
        telemetry.pumpPwm = 0;
        telemetry.radioInputPct = 0;
        telemetry.rcPulseUs = 1000;
        telemetry.actuators = { starter: true, glow: true, gas: false };
      } else if (demoPhase < 8) {
        telemetry.state = FADEC_STATES.IGNITION;
        telemetry.rpm = 6400;
        telemetry.egt = 185;
        telemetry.pumpPwm = 18;
        telemetry.actuators = { starter: true, glow: true, gas: true };
      } else if (demoPhase < 16) {
        telemetry.state = FADEC_STATES.RAMPUP;
        const f = (demoPhase - 8) / 8;
        telemetry.rpm = 6400 + f * 26600;
        telemetry.egt = 510 + Math.sin(f * Math.PI) * 145;
        telemetry.pumpPwm = 18 + f * 8.5;
        telemetry.actuators = { starter: telemetry.rpm < 24000, glow: false, gas: false };
      } else if (demoPhase < 34) {
        telemetry.state = FADEC_STATES.RUNNING;
        const thr = clamp(25 + Math.sin((demoPhase - 16) * 0.38) * 65, 0, 100);
        telemetry.radioInputPct = thr;
        telemetry.rcPulseUs = Math.round(1000 + thr * 10);
        telemetry.rpm = 33000 + (thr / 100) * 84000;
        telemetry.egt = 490 + (thr / 100) * 240;
        telemetry.pumpPwm = 26.5 + (thr / 100) * 64.5;
        telemetry.actuators = { starter: false, glow: false, gas: false };
      } else {
        telemetry.state = FADEC_STATES.COOLING;
        telemetry.rpm = 4800;
        telemetry.egt = Math.max(82, telemetry.egt - 26);
        telemetry.pumpPwm = 0;
        telemetry.radioInputPct = 0;
        telemetry.rcPulseUs = 1000;
        telemetry.actuators = { starter: true, glow: false, gas: false };
      }

      if (telemetry.rpm > telemetry.peakRpm) telemetry.peakRpm = telemetry.rpm;
      if (telemetry.egt > telemetry.peakEgt) telemetry.peakEgt = telemetry.egt;

      rxPacketCount++;
      lastRxTimeMs = Date.now();
      document.getElementById('rx-packet-count').textContent = rxPacketCount;
    }

    /**
     * =========================================================================
     * 5. HIGH-DPI <CANVAS> GAUGES & TELEMETRY PLOTTER RENDERING
     * =========================================================================
     */
    function setupHighDPICanvases() {
      const ids = [
        'canvas-rpm-gauge',
        'canvas-egt-gauge',
        'canvas-mini-volt',
        'canvas-mini-batt',
        'canvas-mini-rc',
        'canvas-mini-pwm',
        'canvas-telemetry-chart'
      ];
      const dpr = window.devicePixelRatio || 1;
      ids.forEach(id => {
        const canvas = document.getElementById(id);
        if (!canvas) return;
        const rect = canvas.getBoundingClientRect();
        canvas.width = Math.max(1, Math.floor(rect.width * dpr));
        canvas.height = Math.max(1, Math.floor(rect.height * dpr));
        const ctx = canvas.getContext('2d');
        ctx.setTransform(dpr, 0, 0, dpr, 0, 0);
      });
      renderAllVisuals();
    }

    function renderAllVisuals() {
      // 1. Update 60-second history chart buffer once per second
      const now = Date.now();
      if (now - lastChartPushTime >= 1000) {
        lastChartPushTime = now;
        historyBuffer.rpmK.push(telemetry.rpm / 1000);
        historyBuffer.rpmK.shift();
        historyBuffer.egt.push(telemetry.egt);
        historyBuffer.egt.shift();
      }

      // 2. Render Primary RPM Gauge
      drawRpmGauge();

      // 3. Render Secondary EGT Gauge
      drawEgtGauge();

      // 4. Render 2x2 Mini Gauges
      drawMiniGauge('canvas-mini-volt', telemetry.pumpVoltage, 9.0, 13.0, telemetry.pumpVoltage.toFixed(1) + 'V', '#1e90ff');
      drawMiniGauge('canvas-mini-batt', telemetry.batteryPct, 0, 100, Math.round(telemetry.batteryPct) + '%', telemetry.batteryPct < 25 ? '#ef4444' : '#00d2ff');
      drawMiniGauge('canvas-mini-rc', telemetry.radioInputPct, 0, 100, Math.round(telemetry.radioInputPct) + '%', '#00d2ff');
      drawMiniGauge('canvas-mini-pwm', telemetry.pumpPwm, 0, 100, Math.round(telemetry.pumpPwm) + '%', '#10b981');

      // 5. Render 60s Telemetry Chart
      drawTelemetryChart();

      // 6. Update State Machine DOM, RC Monitor Bar & Header Rotor Spin
      updateStateMachineUI();
      updateRcMonitorUI();
      updatePeakDisplays();
    }

    /**
     * Primary Main Gauge: 0 - 130k RPM with Segmented Industrial Arc & Digital Readout
     */
    function drawRpmGauge() {
      const canvas = document.getElementById('canvas-rpm-gauge');
      if (!canvas) return;
      const ctx = canvas.getContext('2d');
      const rect = canvas.getBoundingClientRect();
      const w = rect.width;
      const h = rect.height;
      const cx = w / 2;
      const cy = h / 2 + 6;
      const radius = Math.min(w, h) * 0.41;

      ctx.clearRect(0, 0, w, h);

      const startAngle = Math.PI * 0.78;
      const endAngle = Math.PI * 2.22;
      const totalAngle = endAngle - startAngle;
      const maxVal = 130; // 130k RPM
      const currentValK = clamp(telemetry.rpm / 1000, 0, maxVal);

      // Outer subtle bezel ring
      ctx.beginPath();
      ctx.arc(cx, cy, radius + 14, 0, Math.PI * 2);
      ctx.strokeStyle = '#1e293b';
      ctx.lineWidth = 2;
      ctx.stroke();

      // Background Track Arc
      ctx.beginPath();
      ctx.arc(cx, cy, radius, startAngle, endAngle);
      ctx.strokeStyle = '#1b2432';
      ctx.lineWidth = 14;
      ctx.lineCap = 'butt';
      ctx.stroke();

      // Color Zone Band (Blue: 0-35k, Green: 35k-115k, Red: 115k-130k)
      const angle35 = startAngle + (35 / maxVal) * totalAngle;
      const angle115 = startAngle + (115 / maxVal) * totalAngle;

      ctx.beginPath();
      ctx.arc(cx, cy, radius + 9, startAngle, angle35);
      ctx.strokeStyle = '#1e90ff';
      ctx.lineWidth = 3.5;
      ctx.stroke();

      ctx.beginPath();
      ctx.arc(cx, cy, radius + 9, angle35, angle115);
      ctx.strokeStyle = '#10b981';
      ctx.lineWidth = 3.5;
      ctx.stroke();

      ctx.beginPath();
      ctx.arc(cx, cy, radius + 9, angle115, endAngle);
      ctx.strokeStyle = '#ef4444';
      ctx.lineWidth = 3.5;
      ctx.stroke();

      // Active Value Arc
      const valAngle = startAngle + (currentValK / maxVal) * totalAngle;
      let activeColor = '#00d2ff';
      if (currentValK >= 115) activeColor = '#ef4444';
      else if (currentValK >= 35) activeColor = '#10b981';

      if (currentValK > 0.2) {
        ctx.beginPath();
        ctx.arc(cx, cy, radius, startAngle, valAngle);
        ctx.strokeStyle = activeColor;
        ctx.lineWidth = 14;
        ctx.stroke();
      }

      // Tick Marks & Scale Labels (0 to 130 every 10k)
      ctx.font = '600 10px "JetBrains Mono", monospace';
      ctx.textAlign = 'center';
      ctx.textBaseline = 'middle';

      for (let v = 0; v <= 130; v += 5) {
        const frac = v / maxVal;
        const a = startAngle + frac * totalAngle;
        const isMajor = v % 10 === 0;
        const innerR = radius - (isMajor ? 14 : 9);
        const outerR = radius - 3;

        ctx.beginPath();
        ctx.moveTo(cx + Math.cos(a) * innerR, cy + Math.sin(a) * innerR);
        ctx.lineTo(cx + Math.cos(a) * outerR, cy + Math.sin(a) * outerR);
        ctx.strokeStyle = isMajor ? '#cbd5e1' : '#475569';
        ctx.lineWidth = isMajor ? 1.8 : 1;
        ctx.stroke();

        if (isMajor) {
          const labelR = radius - 25;
          ctx.fillStyle = v >= 120 ? '#f87171' : '#94a3b8';
          ctx.fillText(v.toString(), cx + Math.cos(a) * labelR, cy + Math.sin(a) * labelR);
        }
      }

      // Needle Pointer
      ctx.save();
      ctx.translate(cx, cy);
      ctx.rotate(valAngle);
      ctx.beginPath();
      ctx.moveTo(-10, -2.5);
      ctx.lineTo(radius - 6, 0);
      ctx.lineTo(-10, 2.5);
      ctx.closePath();
      ctx.fillStyle = '#ffffff';
      ctx.fill();
      ctx.restore();

      // Center Digital Readout Box
      ctx.fillStyle = 'rgba(11, 15, 20, 0.88)';
      ctx.beginPath();
      ctx.arc(cx, cy, radius * 0.56, 0, Math.PI * 2);
      ctx.fill();
      ctx.strokeStyle = '#253142';
      ctx.lineWidth = 1.5;
      ctx.stroke();

      ctx.fillStyle = '#94a3b8';
      ctx.font = '600 11px "Inter", sans-serif';
      ctx.fillText('TURBINE', cx, cy - 26);

      ctx.fillStyle = '#ffffff';
      ctx.font = '700 28px "JetBrains Mono", monospace';
      ctx.fillText(currentValK.toFixed(1), cx, cy + 2);

      ctx.fillStyle = '#00d2ff';
      ctx.font = '600 10px "JetBrains Mono", monospace';
      ctx.fillText('RPM (x1000)', cx, cy + 26);
    }

    /**
     * Secondary Gauge: EGT (Exhaust Gas Temperature 0 - 900 °C)
     */
    function drawEgtGauge() {
      const canvas = document.getElementById('canvas-egt-gauge');
      if (!canvas) return;
      const ctx = canvas.getContext('2d');
      const rect = canvas.getBoundingClientRect();
      const w = rect.width;
      const h = rect.height;
      const cx = w / 2;
      const cy = h * 0.62;
      const radius = Math.min(w * 0.42, h * 0.52);

      ctx.clearRect(0, 0, w, h);

      const startAngle = Math.PI * 0.85;
      const endAngle = Math.PI * 2.15;
      const totalAngle = endAngle - startAngle;
      const maxEgt = 900;
      const val = clamp(telemetry.egt, 0, maxEgt);

      ctx.beginPath();
      ctx.arc(cx, cy, radius, startAngle, endAngle);
      ctx.strokeStyle = '#1b2432';
      ctx.lineWidth = 12;
      ctx.stroke();

      const angle750 = startAngle + (750 / maxEgt) * totalAngle;
      const angleCutoff = startAngle + (EGT_MAX_CUTOFF / maxEgt) * totalAngle;

      ctx.beginPath();
      ctx.arc(cx, cy, radius + 8, startAngle, angle750);
      ctx.strokeStyle = '#00d2ff';
      ctx.lineWidth = 3;
      ctx.stroke();

      ctx.beginPath();
      ctx.arc(cx, cy, radius + 8, angle750, angleCutoff);
      ctx.strokeStyle = '#f59e0b';
      ctx.lineWidth = 3;
      ctx.stroke();

      ctx.beginPath();
      ctx.arc(cx, cy, radius + 8, angleCutoff, endAngle);
      ctx.strokeStyle = '#ef4444';
      ctx.lineWidth = 3;
      ctx.stroke();

      const valAngle = startAngle + (val / maxEgt) * totalAngle;
      let fillCol = '#00d2ff';
      if (val >= EGT_MAX_CUTOFF) fillCol = '#ef4444';
      else if (val >= 750) fillCol = '#f59e0b';

      ctx.beginPath();
      ctx.arc(cx, cy, radius, startAngle, valAngle);
      ctx.strokeStyle = fillCol;
      ctx.lineWidth = 12;
      ctx.stroke();

      ctx.font = '600 9px "JetBrains Mono", monospace';
      ctx.fillStyle = '#94a3b8';
      ctx.textAlign = 'center';
      ctx.textBaseline = 'middle';
      [0, 300, 600, 900].forEach(tick => {
        const a = startAngle + (tick / maxEgt) * totalAngle;
        const rText = radius - 18;
        ctx.fillText(tick.toString(), cx + Math.cos(a) * rText, cy + Math.sin(a) * rText);
      });

      ctx.fillStyle = '#94a3b8';
      ctx.font = '600 10px "Inter", sans-serif';
      ctx.fillText('EGT', cx, cy - 12);

      ctx.fillStyle = val >= 750 ? fillCol : '#ffffff';
      ctx.font = '700 22px "JetBrains Mono", monospace';
      ctx.fillText(Math.round(val).toString(), cx, cy + 8);

      ctx.fillStyle = '#94a3b8';
      ctx.font = '600 10px "JetBrains Mono", monospace';
      ctx.fillText('(°C)', cx, cy + 25);
    }

    /**
     * Reusable Circular Mini-Gauge Renderer (Voltage, Battery, RC %, Pump PWM %)
     */
    function drawMiniGauge(canvasId, value, minVal, maxVal, displayText, accentColor) {
      const canvas = document.getElementById(canvasId);
      if (!canvas) return;
      const ctx = canvas.getContext('2d');
      const rect = canvas.getBoundingClientRect();
      const w = rect.width;
      const h = rect.height;
      const cx = w / 2;
      const cy = h * 0.56;
      const radius = Math.min(w, h) * 0.38;

      ctx.clearRect(0, 0, w, h);

      const startAngle = Math.PI * 0.8;
      const endAngle = Math.PI * 2.2;
      const totalAngle = endAngle - startAngle;
      const frac = clamp((value - minVal) / (maxVal - minVal), 0, 1);

      ctx.beginPath();
      ctx.arc(cx, cy, radius, startAngle, endAngle);
      ctx.strokeStyle = '#1e293b';
      ctx.lineWidth = 7;
      ctx.lineCap = 'round';
      ctx.stroke();

      if (frac > 0.01) {
        ctx.beginPath();
        ctx.arc(cx, cy, radius, startAngle, startAngle + frac * totalAngle);
        ctx.strokeStyle = accentColor;
        ctx.lineWidth = 7;
        ctx.lineCap = 'round';
        ctx.stroke();
      }

      ctx.fillStyle = '#ffffff';
      ctx.font = '700 13px "JetBrains Mono", monospace';
      ctx.textAlign = 'center';
      ctx.textBaseline = 'middle';
      ctx.fillText(displayText, cx, cy + 2);
    }

    /**
     * Real-Time Dual-Trace 60-Second Telemetry Chart (RPM & EGT)
     */
    function drawTelemetryChart() {
      const canvas = document.getElementById('canvas-telemetry-chart');
      if (!canvas) return;
      const ctx = canvas.getContext('2d');
      const rect = canvas.getBoundingClientRect();
      const w = rect.width;
      const h = rect.height;

      ctx.clearRect(0, 0, w, h);

      const padLeft = 42;
      const padRight = 38;
      const padTop = 14;
      const padBottom = 24;
      const plotW = w - padLeft - padRight;
      const plotH = h - padTop - padBottom;

      ctx.fillStyle = '#0d131a';
      ctx.fillRect(padLeft, padTop, plotW, plotH);

      const rows = 5;
      ctx.font = '500 10px "JetBrains Mono", monospace';
      ctx.textBaseline = 'middle';

      for (let i = 0; i <= rows; i++) {
        const y = padTop + (i / rows) * plotH;
        ctx.beginPath();
        ctx.moveTo(padLeft, y);
        ctx.lineTo(padLeft + plotW, y);
        ctx.strokeStyle = '#1e293b';
        ctx.lineWidth = 1;
        ctx.stroke();

        const rpmTick = Math.round(130 - (i / rows) * 130);
        ctx.fillStyle = '#38bdf8';
        ctx.textAlign = 'right';
        ctx.fillText(rpmTick + 'k', padLeft - 6, y);

        const egtTick = Math.round(900 - (i / rows) * 900);
        ctx.fillStyle = '#f87171';
        ctx.textAlign = 'left';
        ctx.fillText(egtTick + '°', padLeft + plotW + 6, y);
      }

      const cols = 4;
      ctx.textAlign = 'center';
      ctx.textBaseline = 'top';
      for (let c = 0; c <= cols; c++) {
        const x = padLeft + (c / cols) * plotW;
        ctx.beginPath();
        ctx.moveTo(x, padTop);
        ctx.lineTo(x, padTop + plotH);
        ctx.strokeStyle = '#1e293b';
        ctx.lineWidth = 1;
        ctx.stroke();

        const secLabel = (c * 15) + 's';
        ctx.fillStyle = '#64748b';
        ctx.fillText(secLabel, x, padTop + plotH + 6);
      }

      plotSeries(ctx, historyBuffer.egt, 0, 900, padLeft, padTop, plotW, plotH, '#ef4444', 'rgba(239, 68, 68, 0.12)');
      plotSeries(ctx, historyBuffer.rpmK, 0, 130, padLeft, padTop, plotW, plotH, '#00d2ff', 'rgba(0, 210, 255, 0.14)');

      ctx.strokeStyle = '#2c3a4f';
      ctx.lineWidth = 1;
      ctx.strokeRect(padLeft, padTop, plotW, plotH);
    }

    function plotSeries(ctx, dataArr, minVal, maxVal, left, top, width, height, strokeCol, fillCol) {
      if (dataArr.length < 2) return;
      const stepX = width / (dataArr.length - 1);

      ctx.beginPath();
      dataArr.forEach((val, idx) => {
        const norm = clamp((val - minVal) / (maxVal - minVal), 0, 1);
        const x = left + idx * stepX;
        const y = top + height - norm * height;
        if (idx === 0) ctx.moveTo(x, y);
        else ctx.lineTo(x, y);
      });

      ctx.strokeStyle = strokeCol;
      ctx.lineWidth = 2.2;
      ctx.stroke();

      ctx.lineTo(left + width, top + height);
      ctx.lineTo(left, top + height);
      ctx.closePath();
      ctx.fillStyle = fillCol;
      ctx.fill();
    }

    /**
     * =========================================================================
     * 6. DOM STATE MACHINE, RC MONITOR & ACTUATOR SYNC
     * =========================================================================
     */
    function updateStateMachineUI() {
      // Fault banner controlled strictly by ESP32 Core 1 state
      const banner = document.getElementById('alert-banner');
      if (telemetry.state === FADEC_STATES.ERROR || telemetry.faultReason) {
        document.getElementById('alert-message').textContent = telemetry.faultReason || 'CORE 1 SAFETY FAULT ACTIVE';
        banner.classList.remove('hidden');
      } else {
        banner.classList.add('hidden');
      }

      const statesList = ['OFF', 'PREHEAT', 'IGNITION', 'RAMPUP', 'RUNNING', 'COOLING'];
      statesList.forEach(st => {
        const el = document.getElementById('node-' + st);
        if (!el) return;
        el.className = 'sm-node rounded-lg py-2.5 px-1.5 flex flex-col items-center justify-center';
      });

      const badge = document.getElementById('sm-badge-text');
      const coolingLabel = document.getElementById('node-cooling-label');
      coolingLabel.textContent = telemetry.state === FADEC_STATES.ERROR ? 'ERROR' : 'COOLING';

      if (telemetry.state === FADEC_STATES.OFF) {
        document.getElementById('node-OFF').classList.add('active-cyan');
        badge.textContent = 'OFF / READY';
        badge.className = 'px-2.5 py-0.5 rounded bg-cyan-950 border border-cyan-500 text-cyan-300 font-bold';
      } else if (telemetry.state === FADEC_STATES.PREHEAT) {
        document.getElementById('node-PREHEAT').classList.add('active-amber');
        badge.textContent = 'PRE-HEAT / PURGE';
        badge.className = 'px-2.5 py-0.5 rounded bg-amber-950 border border-amber-500 text-amber-300 font-bold';
      } else if (telemetry.state === FADEC_STATES.IGNITION) {
        document.getElementById('node-IGNITION').classList.add('active-amber');
        badge.textContent = 'GAS IGNITION';
        badge.className = 'px-2.5 py-0.5 rounded bg-amber-950 border border-amber-500 text-amber-300 font-bold';
      } else if (telemetry.state === FADEC_STATES.RAMPUP) {
        document.getElementById('node-RAMPUP').classList.add('active-cyan');
        badge.textContent = 'KEROSENE RAMP-UP';
        badge.className = 'px-2.5 py-0.5 rounded bg-cyan-950 border border-cyan-500 text-cyan-300 font-bold';
      } else if (telemetry.state === FADEC_STATES.RUNNING) {
        document.getElementById('node-RUNNING').classList.add('active-green');
        badge.textContent = telemetry.radioInputPct > 85 ? 'RUNNING (FULL)' : 'RUNNING (CLOSED-LOOP)';
        badge.className = 'px-2.5 py-0.5 rounded bg-emerald-950 border border-emerald-500 text-emerald-300 font-bold';
      } else if (telemetry.state === FADEC_STATES.COOLING) {
        document.getElementById('node-COOLING').classList.add('active-cyan');
        badge.textContent = 'POST-RUN COOLING';
        badge.className = 'px-2.5 py-0.5 rounded bg-cyan-950 border border-cyan-500 text-cyan-300 font-bold';
      } else if (telemetry.state === FADEC_STATES.ERROR) {
        document.getElementById('node-COOLING').classList.add('active-red');
        badge.textContent = 'FAULT LOCKOUT';
        badge.className = 'px-2.5 py-0.5 rounded bg-red-950 border border-red-500 text-red-300 font-bold';
      }

      setActuatorBadge('act-starter', telemetry.actuators.starter, 'ACTIVE', 'OFF', 'text-cyan-400');
      setActuatorBadge('act-glow', telemetry.actuators.glow, 'ON (2.2V)', 'OFF', 'text-amber-400');
      setActuatorBadge('act-gas', telemetry.actuators.gas, 'OPEN', 'CLOSED', 'text-amber-400');

      const fuelEl = document.getElementById('act-fuel');
      fuelEl.textContent = telemetry.pumpPwm.toFixed(1) + '%';
      fuelEl.className = telemetry.pumpPwm > 0 ? 'text-emerald-400 font-bold' : 'text-slate-500 font-bold';

      const rotorSvg = document.getElementById('header-rotor-icon');
      if (telemetry.rpm > 500) {
        const angle = (Date.now() * (telemetry.rpm / 60000)) % 360;
        rotorSvg.style.transform = `rotate(${angle}deg)`;
      }
    }

    function updateRcMonitorUI() {
      const pct = Math.round(clamp(telemetry.radioInputPct, 0, 100));
      document.getElementById('rc-bar-fill').style.width = pct + '%';
      document.getElementById('rc-pulse-us').textContent = `${telemetry.rcPulseUs} µs`;

      const lbl = document.getElementById('rc-throttle-pct');
      if (pct <= 2) lbl.textContent = `${pct}% (TRIM LOW / STOP)`;
      else if (pct >= 98) lbl.textContent = `${pct}% (FULL THRUST)`;
      else lbl.textContent = `${pct}%`;

      if (lastRxTimeMs > 0) {
        document.getElementById('rx-packet-age').textContent = `${Date.now() - lastRxTimeMs} ms`;
      }
    }

    function setActuatorBadge(id, isActive, onText, offText, activeColorClass) {
      const el = document.getElementById(id);
      if (!el) return;
      el.textContent = isActive ? onText : offText;
      el.className = isActive ? `${activeColorClass} font-bold` : 'text-slate-500 font-bold';
    }

    function updatePeakDisplays() {
      document.getElementById('peak-rpm-display').textContent = (telemetry.peakRpm / 1000).toFixed(1) + 'k';
      document.getElementById('peak-egt-display').textContent = Math.round(telemetry.peakEgt) + '°C';
    }

    function clamp(val, min, max) {
      return Math.max(min, Math.min(max, val));
    }
  </script>
</body>
</html>

)FADEC_HTML";
