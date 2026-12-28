#pragma once
#include <pgmspace.h>

// Liquid Glass Pro Admin Dashboard SPA (v2.5)
// Includes: Portal UI Live Editor, Editable Trial Time/Duration, Package Edit,
// Security Hardening (brute-force lockout UI), and offline SVG QR generator.
static const char ADMIN_HTML[] PROGMEM = R"rawliteral(<!DOCTYPE html>
<html lang="en">
<head>
<meta charset="UTF-8">
<meta name="viewport" content="width=device-width,initial-scale=1,maximum-scale=1,user-scalable=no">
<title>Tnayem48 — Admin Console</title>
<style>
:root{
  --accent:#0d9488;--accent-rgb:13,148,136;
  --navy:#0f172a;--ink:#0f172a;--ink2:#334155;--muted:#64748b;
  --glass:rgba(255,255,255,.78);--glass-s:rgba(255,255,255,.92);
  --line:rgba(255,255,255,.85);--border:rgba(15,23,42,.08);
  --ok:#059669;--warn:#d97706;--bad:#dc2626;
  --shadow:0 10px 28px -12px rgba(15,23,42,.12),0 2px 6px rgba(15,23,42,.04);
  --ease:cubic-bezier(.22,1,.36,1);
}
*{box-sizing:border-box;margin:0;padding:0;-webkit-tap-highlight-color:transparent}
body{
  font-family:system-ui,-apple-system,"SF Pro Display","Noto Sans Bengali",Roboto,sans-serif;
  color:var(--ink);min-height:100vh;padding-bottom:82px;
  font-variant-numeric:tabular-nums;
  background:
    radial-gradient(640px 420px at 0% 0%, rgba(13,148,136,.14), transparent 62%),
    radial-gradient(540px 380px at 100% 6%, rgba(56,189,248,.12), transparent 60%),
    #f1f5f9;
  background-attachment:fixed;
}
.hidden{display:none!important}
/* Login */
.login-wrap{min-height:100vh;display:flex;align-items:center;justify-content:center;padding:18px}
.login-card{
  background:var(--glass-s);backdrop-filter:blur(22px);-webkit-backdrop-filter:blur(22px);
  border:1px solid #fff;border-radius:26px;padding:28px 22px;width:100%;max-width:390px;
  box-shadow:0 24px 48px -16px rgba(15,23,42,.16);
}
.l-head{display:flex;align-items:center;gap:12px;margin-bottom:14px}
.logo-sq{
  width:46px;height:46px;border-radius:14px;flex-shrink:0;
  background:linear-gradient(145deg,#0f172a,var(--accent));
  color:#fff;display:flex;align-items:center;justify-content:center;font-weight:900;font-size:20px;
}
.l-head h2{font-size:18px;font-weight:900;letter-spacing:-.2px}
.l-head p{font-size:12px;color:var(--muted)}
.l-desc{font-size:13px;color:var(--ink2);margin-bottom:16px;line-height:1.45}
/* Header */
.hdr-wrap{position:sticky;top:0;z-index:30;padding:10px 12px 4px}
.hdr{
  max-width:620px;margin:0 auto;
  background:var(--glass);backdrop-filter:blur(22px) saturate(170%);-webkit-backdrop-filter:blur(22px) saturate(170%);
  border:1px solid var(--line);border-radius:18px;padding:10px 12px;box-shadow:var(--shadow);
}
.hdr-top{display:flex;align-items:center;justify-content:space-between;gap:8px}
.hdr-l{display:flex;align-items:center;gap:10px;min-width:0}
.hdr-ico{width:36px;height:36px;border-radius:11px;background:linear-gradient(145deg,#0f172a,var(--accent));color:#fff;display:flex;align-items:center;justify-content:center;font-weight:900;flex-shrink:0}
.hdr-title{font-size:14px;font-weight:800;white-space:nowrap;overflow:hidden;text-overflow:ellipsis}
.hdr-sub{font-size:10.5px;color:var(--muted);white-space:nowrap;overflow:hidden;text-overflow:ellipsis}
.hdr-badges{display:flex;align-items:center;gap:6px;flex-wrap:wrap;margin-top:7px}
.badge{font-size:10px;font-weight:700;padding:3px 8px;border-radius:999px;background:rgba(15,23,42,.06);color:var(--ink2)}
.badge.ok{background:#ecfdf5;color:var(--ok)}.badge.warn{background:#fef3c7;color:var(--warn)}.badge.bad{background:#fef2f2;color:var(--bad)}.badge.id{background:#eef2ff;color:#4338ca;font-family:monospace}
.wrap{max-width:620px;margin:0 auto;padding:8px 12px}
/* Hero */
.hero{
  background:
    radial-gradient(220px 180px at 90% 15%, rgba(255,255,255,.16), transparent 70%),
    linear-gradient(140deg,#062f2b,#0f4c45 55%,#0d9488);
  color:#fff;border-radius:24px;padding:18px;margin-bottom:12px;
  box-shadow:0 16px 34px -14px rgba(13,148,136,.42);
}
.hero-row{display:flex;justify-content:space-between;align-items:flex-start;gap:10px;margin-bottom:12px}
.hero small{font-size:10px;letter-spacing:.5px;opacity:.8;font-weight:700;text-transform:uppercase}
.hero h1{font-size:30px;font-weight:900;margin:2px 0;letter-spacing:-.5px}
.hero-meta{font-size:11px;opacity:.88;line-height:1.5}
.hero-grid{display:grid;grid-template-columns:1fr 1fr;gap:8px}
.hstat{background:rgba(255,255,255,.11);border:1px solid rgba(255,255,255,.16);border-radius:15px;padding:10px 12px}
.hstat small{display:block;font-size:10px;opacity:.82}
.hstat strong{display:block;font-size:21px;font-weight:900;margin-top:2px}
/* Cards */
.card{
  background:var(--glass);backdrop-filter:blur(18px);-webkit-backdrop-filter:blur(18px);
  border:1px solid var(--line);border-radius:20px;padding:15px;margin-bottom:12px;box-shadow:var(--shadow);
}
.card h3{font-size:15px;font-weight:800;margin-bottom:3px;letter-spacing:-.15px}
.sub{font-size:11.5px;color:var(--muted);margin-bottom:10px}
.traf-grid{display:grid;grid-template-columns:1fr 1fr;gap:10px;margin-bottom:12px}
.traf{border-radius:18px;padding:14px;color:#fff;box-shadow:var(--shadow)}
.traf.dl{background:linear-gradient(135deg,#059669,#10b981)}
.traf.ul{background:linear-gradient(135deg,#4f46e5,#6366f1)}
.traf small{font-size:10.5px;opacity:.9;font-weight:700;text-transform:uppercase}
.traf strong{display:block;font-size:20px;font-weight:900;margin-top:4px}
.q-grid{display:grid;grid-template-columns:1fr 1fr;gap:9px;margin-bottom:12px}
.q-tile{
  background:var(--glass-s);border:1px solid var(--line);border-radius:16px;padding:12px;
  display:flex;align-items:center;gap:10px;cursor:pointer;font-size:13px;font-weight:800;
  box-shadow:var(--shadow);transition:transform .16s var(--ease);
}
.q-tile:active{transform:scale(.96)}
.q-ico{width:36px;height:36px;border-radius:11px;background:rgba(13,148,136,.10);color:var(--accent);display:flex;align-items:center;justify-content:center;flex-shrink:0}
.rings{display:grid;grid-template-columns:repeat(3,1fr);gap:8px;text-align:center;margin-top:8px}
.ring-box{background:rgba(248,250,252,.85);border:1px solid var(--border);border-radius:14px;padding:10px 6px}
.ring{width:62px;height:62px;border-radius:50%;margin:0 auto 6px;display:flex;align-items:center;justify-content:center;font-size:12px;font-weight:900;background:conic-gradient(var(--accent) var(--p,30%),#e2e8f0 0)}
.ring span{width:48px;height:48px;border-radius:50%;background:#f8fafc;display:flex;align-items:center;justify-content:center}
.ring-box small{font-size:11px;color:var(--muted);font-weight:700}
/* Forms & Buttons */
.fg{margin-bottom:10px}
.fg label{display:block;font-size:11.5px;font-weight:700;color:var(--ink2);margin-bottom:4px}
.fg input,.fg select,.fg textarea{width:100%;border:1.5px solid rgba(15,23,42,.12);background:rgba(255,255,255,.92);border-radius:11px;padding:10px 12px;font-size:13px;font-weight:600;outline:none;font-family:inherit}
.fg input:focus,.fg select:focus,.fg textarea:focus{border-color:var(--accent)}
.btn{border:none;border-radius:11px;padding:10px 14px;font-size:12.5px;font-weight:800;cursor:pointer;display:inline-flex;align-items:center;justify-content:center;gap:6px;text-decoration:none;transition:transform .14s var(--ease)}
.btn:active{transform:scale(.96)}
.btn-navy{background:var(--navy);color:#fff;width:100%}
.btn-teal{background:linear-gradient(135deg,var(--accent),#0f172a);color:#fff}
.btn-ok{background:var(--ok);color:#fff}.btn-bad{background:var(--bad);color:#fff}
.btn-light{background:rgba(255,255,255,.85);color:var(--ink);border:1px solid var(--border)}
.btn-sm{padding:6px 10px;font-size:11px;border-radius:9px;width:auto}
.g2{display:grid;grid-template-columns:1fr 1fr;gap:8px}
.g3{display:grid;grid-template-columns:1fr 1fr 1fr;gap:8px}
.sw-row{display:flex;align-items:center;justify-content:space-between;padding:9px 0;border-bottom:1px solid var(--border);font-size:12.5px;font-weight:700}
.sw-row input[type=checkbox]{width:18px;height:18px;accent-color:var(--accent)}
.swatches{display:flex;gap:8px;flex-wrap:wrap;margin-top:6px}
.sw{width:28px;height:28px;border-radius:50%;cursor:pointer;border:2px solid #fff;box-shadow:0 2px 8px rgba(0,0,0,.18)}
/* Tables & Lists */
.tbl-wrap{overflow-x:auto}
table{width:100%;border-collapse:collapse;font-size:12px}
th,td{padding:8px 6px;border-bottom:1px solid var(--border);text-align:left;white-space:nowrap}
th{font-size:10px;text-transform:uppercase;color:var(--muted);font-weight:800}
.kpi4{display:grid;grid-template-columns:1fr 1fr;gap:8px;margin-bottom:10px}
.kpi{background:var(--glass-s);border:1px solid var(--line);border-radius:15px;padding:11px 13px;box-shadow:var(--shadow)}
.kpi small{font-size:10px;color:var(--muted);font-weight:800;display:block}
.kpi strong{font-size:21px;font-weight:900}
.chips{display:flex;gap:6px;overflow-x:auto;padding-bottom:6px;margin-bottom:8px}
.chip{border:1px solid var(--border);background:rgba(255,255,255,.85);border-radius:999px;padding:5px 12px;font-size:11px;font-weight:700;cursor:pointer;white-space:nowrap}
.chip.on{background:var(--navy);color:#fff;border-color:var(--navy)}
.dev{background:rgba(255,255,255,.9);border:1px solid var(--border);border-radius:16px;padding:12px;margin-bottom:9px}
.dev-top{display:flex;justify-content:space-between;align-items:flex-start;gap:8px;margin-bottom:6px}
.dev-name{font-size:14px;font-weight:800}
.dev-meta{font-size:11px;color:var(--muted);margin-bottom:8px;line-height:1.5;font-family:monospace}
.dev-acts{display:flex;gap:6px;flex-wrap:wrap}
/* QR Cards */
.qr-card{display:flex;justify-content:space-between;align-items:center;border:1.5px dashed #94a3b8;border-radius:14px;padding:12px;margin-bottom:10px;background:#fff;page-break-inside:avoid}
.qr-info small{font-size:10px;color:var(--accent);font-weight:800}
.qr-info h4{font-size:16px;font-weight:900;font-family:monospace;margin:3px 0}
.qr-info p{font-size:11px;color:var(--muted)}
.qr-svg{width:76px;height:76px;flex-shrink:0}
/* Bottom Nav */
.bnav-wrap{position:fixed;left:0;right:0;bottom:8px;z-index:40;padding:0 10px}
.bnav{
  max-width:520px;margin:0 auto;
  background:rgba(15,23,42,.92);backdrop-filter:blur(20px);-webkit-backdrop-filter:blur(20px);
  border:1px solid rgba(255,255,255,.12);border-radius:20px;
  display:grid;grid-template-columns:repeat(5,1fr);padding:6px;
  box-shadow:0 14px 32px -10px rgba(15,23,42,.45);
}
.bn{background:none;border:none;color:#cbd5e1;font-size:10px;font-weight:700;display:flex;flex-direction:column;align-items:center;gap:3px;padding:6px 2px;border-radius:13px;cursor:pointer;transition:.16s}
.bn.on{background:var(--accent);color:#fff}
.bn svg{width:17px;height:17px}
/* Modules Sheet */
.mod-bg{display:none;position:fixed;inset:0;background:rgba(15,23,42,.48);backdrop-filter:blur(6px);z-index:60;align-items:flex-end;justify-content:center;padding:10px}
.mod-bg.open{display:flex}
.mod-box{background:rgba(255,255,255,.96);border-radius:24px;padding:18px;width:100%;max-width:480px;max-height:88vh;overflow:auto}
.mod-grid{display:grid;grid-template-columns:repeat(3,1fr);gap:9px;margin:12px 0}
.mod-item{border:1px solid var(--border);border-radius:14px;padding:13px 6px;text-align:center;cursor:pointer;font-size:11px;font-weight:800;background:#f8fafc;color:var(--ink2)}
.mod-item svg{width:20px;height:20px;color:var(--accent);display:block;margin:0 auto 5px}
.toast{position:fixed;top:16px;left:50%;transform:translateX(-50%);background:#0f172a;color:#fff;padding:9px 18px;border-radius:999px;font-size:12px;font-weight:700;z-index:90;display:none;box-shadow:0 10px 24px rgba(0,0,0,.22)}
.toast.show{display:block}
.qr-tbl{width:100%;border-collapse:separate;border-spacing:5px;table-layout:fixed;margin:0}
.qr-tbl td{width:33.33%;vertical-align:top;padding:0}
.qr-tbl .qr-card{
  margin:0;padding:7px 8px;
  border:1.2px dashed #64748b;border-radius:8px;
  background:#fff;
  display:flex;justify-content:space-between;align-items:center;gap:4px;
  break-inside:avoid;page-break-inside:avoid;
}
.qr-tbl .qr-info{min-width:0;flex:1}
.qr-tbl .qr-info small{font-size:7px;line-height:1.15;display:block;color:var(--accent);font-weight:800;white-space:nowrap;overflow:hidden;text-overflow:ellipsis}
.qr-tbl .qr-info h4{font-size:9.5px;font-weight:900;font-family:monospace;margin:2px 0;letter-spacing:-.2px;white-space:nowrap;overflow:visible;text-overflow:clip;color:#0f172a}
.qr-tbl .qr-info p{font-size:7.5px;line-height:1.25;margin:0;color:#475569;white-space:nowrap;overflow:hidden;text-overflow:ellipsis}
.qr-tbl .qr-svg{width:46px;height:46px;flex-shrink:0}
@media screen and (max-width:560px){
  .qr-tbl{border-spacing:4px}
  .qr-tbl .qr-card{flex-direction:column-reverse;text-align:center;padding:7px 4px;gap:4px}
  .qr-tbl .qr-info{width:100%}
  .qr-tbl .qr-info h4{font-size:9px;white-space:normal;word-break:break-all;text-overflow:clip;overflow:visible;letter-spacing:-.1px}
  .qr-tbl .qr-info small{font-size:6.8px;white-space:normal}
  .qr-tbl .qr-info p{font-size:7.2px;white-space:normal}
  .qr-tbl .qr-svg{width:54px;height:54px}
}
@page{size:A4 portrait;margin:7mm}
@media print{
  .hdr-wrap,.bnav-wrap,.noprint,#loginView,.toast,#modSheet{display:none!important}
  html,body,#appView,.wrap,#tab-printqr{min-height:0!important;height:auto!important;padding:0!important;margin:0!important;overflow:visible!important;background:#fff!important}
  .wrap{max-width:none!important}
  .card{border:none!important;box-shadow:none!important;background:#fff!important;padding:0!important;margin:0!important}
  .qr-tbl{border-spacing:4px!important;margin:0!important;page-break-after:auto!important;break-after:auto!important}
  .qr-tbl tr{break-inside:avoid;page-break-inside:avoid}
  .qr-tbl .qr-card{flex-direction:row!important;text-align:left!important;padding:6px 7px!important}
  .qr-tbl .qr-info h4{font-size:9.2px!important;white-space:nowrap!important;text-overflow:clip!important;overflow:visible!important}
  .qr-tbl .qr-svg{width:46px!important;height:46px!important}
}
</style>
</head>
<body>
<div class="toast" id="toast"></div>

<!-- Login View -->
<div id="loginView" class="login-wrap">
  <div class="login-card">
    <div class="l-head">
      <div class="logo-sq">T</div>
      <div>
        <h2 id="lTitle">Tnayem48 WIFI ZONE</h2>
        <p>Secure Admin Console</p>
      </div>
    </div>
    <p class="l-desc" id="lDesc">Sign in to manage devices, vouchers, orders, bridge networking, and every element of your user portal.</p>
    <div class="fg">
      <label id="lLbl">Administrator Password</label>
      <input type="password" id="lPass" placeholder="Enter password" onkeydown="if(event.key==='Enter')doLogin()">
    </div>
    <button class="btn btn-navy" id="lBtn" onclick="doLogin()">Sign In</button>
    <div id="lErr" style="color:var(--bad);font-size:12px;font-weight:700;margin-top:9px;text-align:center"></div>
    <div style="text-align:center;margin-top:14px;font-size:11.5px;color:var(--muted)">Developed by Tarikul Islam (Tnayem48)</div>
  </div>
</div>

<!-- Dashboard Shell -->
<div id="appView" class="hidden">
  <div class="hdr-wrap noprint">
    <header class="hdr">
      <div class="hdr-top">
        <div class="hdr-l">
          <div class="hdr-ico">T</div>
          <div style="min-width:0">
            <div class="hdr-title" id="hTitle">Tnayem48 WIFI ZONE</div>
            <div class="hdr-sub" id="hSub">Checking status...</div>
          </div>
        </div>
        <div style="display:flex;gap:6px;flex-shrink:0">
          <button class="btn btn-light btn-sm" onclick="refreshAll()" aria-label="Refresh">↻</button>
          <a class="btn btn-teal btn-sm" href="/" target="_blank">Preview</a>
        </div>
      </div>
      <div class="hdr-badges">
        <span class="badge" id="hDate">Today: -</span>
        <span class="badge ok">v2.5 Pro</span>
        <span class="badge id" id="hDevId">TNX-ESP32</span>
      </div>
    </header>
  </div>

  <main class="wrap">
    <!-- TAB: Monitor -->
    <div id="tab-monitor" class="tab">
      <div class="hero">
        <div class="hero-row">
          <div>
            <small>Total Revenue — <span id="mBrand">Tnayem48</span></small>
            <h1 id="mRev">৳0</h1>
            <div class="hero-meta" id="mMeta">Uptime: -<br>WAN: -</div>
          </div>
          <div style="text-align:right">
            <span class="badge ok" id="mOnlineBadge">ONLINE</span><br><br>
            <button class="btn btn-sm" style="background:rgba(255,255,255,.18);color:#fff" onclick="go('vouchers')">+ Voucher</button>
          </div>
        </div>
        <div class="hero-grid">
          <div class="hstat"><small>Total Vouchers</small><strong id="mVTot">0</strong></div>
          <div class="hstat"><small>Active Used</small><strong id="mVUsed">0</strong></div>
          <div class="hstat"><small>Unused Stock</small><strong id="mVFree">0</strong></div>
          <div class="hstat"><small>Online Now</small><strong id="mOnline">0</strong></div>
        </div>
      </div>

      <div class="traf-grid">
        <div class="traf dl"><small>Download / RX</small><strong id="mRx">0 KB</strong></div>
        <div class="traf ul"><small>Upload / TX</small><strong id="mTx">0 KB</strong></div>
      </div>

      <div class="q-grid">
        <div class="q-tile" onclick="go('editor')"><div class="q-ico"><svg width="18" height="18" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2"><path d="M12 20h9"/><path d="M16.5 3.5a2.121 2.121 0 0 1 3 3L7 19l-4 1 1-4L16.5 3.5z"/></svg></div>Portal Editor</div>
        <div class="q-tile" onclick="go('bridge')"><div class="q-ico"><svg width="18" height="18" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2"><path d="M5 12.55a11 11 0 0 1 14.08 0"/><path d="M1.42 9a16 16 0 0 1 21.16 0"/><path d="M8.53 16.11a6 6 0 0 1 6.95 0"/><line x1="12" y1="20" x2="12.01" y2="20"/></svg></div>Wi-Fi Bridge</div>
        <div class="q-tile" onclick="go('whitelist')"><div class="q-ico"><svg width="18" height="18" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2"><path d="M12 22s8-4 8-10V5l-8-3-8 3v7c0 6 8 10 8 10z"/></svg></div>Whitelist / IoT</div>
        <div class="q-tile" onclick="go('orders')"><div class="q-ico"><svg width="18" height="18" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2"><path d="M14 2H6a2 2 0 0 0-2 2v16a2 2 0 0 0 2 2h12a2 2 0 0 0 2-2V8z"/><polyline points="14 2 14 8 20 8"/></svg></div>Orders (<span id="qOrdCnt">0</span>)</div>
      </div>

      <div class="card">
        <div style="display:flex;justify-content:space-between;align-items:center">
          <div><h3>Router Health (Live 5s)</h3><p class="sub" id="mHealthSub" style="margin-bottom:4px">AP: Tnayem48 WIFI ZONE</p></div>
          <button class="btn btn-light btn-sm" onclick="loadStatus()">Refresh</button>
        </div>
        <div class="rings">
          <div class="ring-box"><div class="ring" id="rCpu" style="--p:20%"><span>20%</span></div><small>CPU Load</small></div>
          <div class="ring-box"><div class="ring" id="rHeap" style="--p:50%"><span>-</span></div><small>Free Heap</small></div>
          <div class="ring-box"><div class="ring" id="rFs" style="--p:70%"><span>-</span></div><small>Storage Free</small></div>
        </div>
      </div>

      <div class="card">
        <div style="display:flex;justify-content:space-between;align-items:center;margin-bottom:8px">
          <div><h3>Recent Authorizations</h3><p class="sub" style="margin-bottom:0">Latest voucher &amp; trial activations</p></div>
          <button class="btn btn-light btn-sm" onclick="clearAuthLog()">Clear</button>
        </div>
        <div class="tbl-wrap"><table><thead><tr><th>Voucher</th><th>MAC Address</th><th>Mode</th></tr></thead><tbody id="authLogBody"></tbody></table></div>
      </div>
    </div>

    <!-- TAB: Portal UI Live Editor -->
    <div id="tab-editor" class="tab hidden">
      <div class="card">
        <h3>User Portal Live Editor</h3>
        <p class="sub">Edit every text, banner, price badge, theme color, trial duration, and footer on the captive portal.</p>
        <div class="g2">
          <div class="fg"><label>Portal Title (Header &amp; Tab)</label><input id="edTitle"></div>
          <div class="fg"><label>Logo Letter / Icon (max 4)</label><input id="edLogoMono" maxlength="4" placeholder="T"></div>
        </div>
        <div class="fg"><label>Wi-Fi AP SSID (Android "Sign in to..." Header — updates live)</label><input id="edApSsid" placeholder="Tnayem48 WIFI ZONE"></div>
        <div class="g2">
          <div class="fg"><label>Status Badge Text (BN)</label><input id="edOnlineBn" placeholder="হটস্পট প্রস্তুত"></div>
          <div class="fg"><label>Status Badge Text (EN)</label><input id="edOnlineEn" placeholder="Hotspot Ready"></div>
        </div>
        <div class="fg"><label>Theme Accent Color</label>
          <input id="edAccent" type="color" style="height:40px;padding:3px">
          <div class="swatches">
            <div class="sw" style="background:#0d9488" onclick="$('edAccent').value='#0d9488'"></div>
            <div class="sw" style="background:#2563eb" onclick="$('edAccent').value='#2563eb'"></div>
            <div class="sw" style="background:#7c3aed" onclick="$('edAccent').value='#7c3aed'"></div>
            <div class="sw" style="background:#e11d48" onclick="$('edAccent').value='#e11d48'"></div>
            <div class="sw" style="background:#059669" onclick="$('edAccent').value='#059669'"></div>
            <div class="sw" style="background:#d97706" onclick="$('edAccent').value='#d97706'"></div>
          </div>
        </div>
        <div class="fg"><label>Hero Small Tag</label><input id="edHeroTag"></div>
        <div class="fg"><label>Hero Headline (Bangla)</label><input id="edHeroTitleBn"></div>
        <div class="fg"><label>Hero Headline (English)</label><input id="edHeroTitleEn"></div>
        <div class="fg"><label>Hero Subtitle (Bangla)</label><textarea id="edHeroSubBn" rows="2"></textarea></div>
        <div class="fg"><label>Hero Subtitle (English)</label><textarea id="edHeroSubEn" rows="2"></textarea></div>
        <div class="g3">
          <div class="fg"><label>Hero Price</label><input id="edHeroPrice" placeholder="৳150"></div>
          <div class="fg"><label>Badge (BN)</label><input id="edHeroLblBn"></div>
          <div class="fg"><label>Badge (EN)</label><input id="edHeroLblEn"></div>
        </div>
        <div class="g2">
          <div class="fg"><label>Duration Badge (BN)</label><input id="edHeroDurBn"></div>
          <div class="fg"><label>Duration Badge (EN)</label><input id="edHeroDurEn"></div>
        </div>
        <div class="fg"><label>Announcement Ticker (Bangla)</label><textarea id="edTickerBn" rows="2"></textarea></div>
        <div class="fg"><label>Announcement Ticker (English)</label><textarea id="edTickerEn" rows="2"></textarea></div>
        <h4 style="font-size:13px;margin:12px 0 6px;color:var(--accent)">Voucher Section Texts</h4>
        <div class="g2">
          <div class="fg"><label>Voucher Heading (BN)</label><input id="edVTitleBn"></div>
          <div class="fg"><label>Voucher Heading (EN)</label><input id="edVTitleEn"></div>
        </div>
        <div class="g2">
          <div class="fg"><label>Voucher Subtitle (BN)</label><input id="edVSubBn"></div>
          <div class="fg"><label>Voucher Subtitle (EN)</label><input id="edVSubEn"></div>
        </div>
        <div class="g2">
          <div class="fg"><label>Input Placeholder (BN)</label><input id="edVPhBn"></div>
          <div class="fg"><label>Input Placeholder (EN)</label><input id="edVPhEn"></div>
        </div>
        <div class="g2">
          <div class="fg"><label>Button Label (BN)</label><input id="edVBtnBn"></div>
          <div class="fg"><label>Button Label (EN)</label><input id="edVBtnEn"></div>
        </div>
        <h4 style="font-size:13px;margin:12px 0 6px;color:var(--accent)">Packages Section Texts</h4>
        <div class="g2">
          <div class="fg"><label>Plans Heading (BN)</label><input id="edPHeadBn"></div>
          <div class="fg"><label>Plans Heading (EN)</label><input id="edPHeadEn"></div>
        </div>
        <div class="g2">
          <div class="fg"><label>Plans Subtitle (BN)</label><input id="edPHintBn"></div>
          <div class="fg"><label>Plans Subtitle (EN)</label><input id="edPHintEn"></div>
        </div>
        <div class="g2">
          <div class="fg"><label>Buy Button (BN)</label><input id="edPBuyBn"></div>
          <div class="fg"><label>Buy Button (EN)</label><input id="edPBuyEn"></div>
        </div>
        <div class="fg"><label>Footer Text</label><input id="edFooter"></div>
        <div class="fg"><label>Start Browsing / Redirect URL</label><input id="edRedirectUrl" placeholder="https://torikul.zone.id/"></div>
      </div>

      <div class="card">
        <h3>Free Trial Control</h3>
        <div class="sw-row"><span>Show Free Trial on User Portal</span><input type="checkbox" id="edTrialEn"></div>
        <div class="g2" style="margin-top:10px">
          <div class="fg"><label>Trial Duration (Minutes)</label><input id="edTrialMin" type="number" min="0" max="1440"></div>
          <div class="fg"><label>Daily Limit per MAC</label><input id="edTrialDay" type="number" min="0" max="20"></div>
        </div>
        <div class="g2">
          <div class="fg"><label>Trial Title Suffix (BN)</label><input id="edTTitleBn" placeholder="মিনিট ফ্রি ওয়াইফাই"></div>
          <div class="fg"><label>Trial Title Suffix (EN)</label><input id="edTTitleEn" placeholder="Min Free Wi-Fi"></div>
        </div>
        <div class="g2">
          <div class="fg"><label>Trial Banner Sub (BN, use {n})</label><input id="edTSubBn" placeholder="প্রতিদিন {n} বার বিনামূল্যে ব্যবহার করুন"></div>
          <div class="fg"><label>Trial Banner Sub (EN, use {n})</label><input id="edTSubEn" placeholder="Free trial available {n}× per day"></div>
        </div>
        <div class="sw-row"><span>Show Speed Labels on Packages</span><input type="checkbox" id="edShowSpd"></div>
        <button class="btn btn-teal" style="width:100%;margin-top:12px" onclick="savePortalEditor()">Save &amp; Publish Portal Changes</button>
      </div>
    </div>

    <!-- TAB: Devices -->
    <div id="tab-devices" class="tab hidden">
      <div class="kpi4">
        <div class="kpi"><small>TOTAL ONLINE</small><strong id="dTot">0</strong></div>
        <div class="kpi"><small>ACTIVE VOUCHERS</small><strong id="dAct">0</strong></div>
        <div class="kpi"><small>WHITELIST / IoT</small><strong id="dWl">0</strong></div>
        <div class="kpi"><small>PENDING / BLOCK</small><strong id="dBlk">0</strong></div>
      </div>
      <div class="card">
        <div style="display:flex;gap:8px;margin-bottom:10px;flex-wrap:wrap">
          <button class="btn btn-teal btn-sm" onclick="exportDevicesCsv()">Export CSV</button>
          <button class="btn btn-light btn-sm" onclick="$('csvFile').click()">Import CSV</button>
          <input type="file" id="csvFile" accept=".csv,text/csv" class="hidden" onchange="importDevicesCsv(this)">
        </div>
        <div class="fg"><input id="devSearch" placeholder="Search name, IP, MAC, voucher..." oninput="renderDevices()"></div>
        <div class="chips" id="devChips">
          <button class="chip on" onclick="setDevFilter('all',this)">All</button>
          <button class="chip" onclick="setDevFilter('main',this)">Main Router</button>
          <button class="chip" onclick="setDevFilter('ap',this)">Hotspot AP</button>
          <button class="chip" onclick="setDevFilter('active',this)">Active</button>
          <button class="chip" onclick="setDevFilter('blocked',this)">Pending/Blocked</button>
        </div>
        <div id="devList"></div>
      </div>
    </div>

    <!-- TAB: Vouchers -->
    <div id="tab-vouchers" class="tab hidden">
      <div class="card">
        <h3>Voucher Management</h3>
        <p class="sub">Single creation, bulk batches, and printable QR cards</p>
        <button class="btn btn-navy" style="margin-bottom:12px" onclick="go('printqr')">Print QR Cards (<span id="vStockLbl">0</span>)</button>
        <div class="fg"><label>Custom Code (optional)</label><input id="vsCode" placeholder="e.g. TNX-1001" style="text-transform:uppercase"></div>
        <div class="g3">
          <div class="fg"><label>Days</label><input id="vsDays" type="number" value="1" min="0"></div>
          <div class="fg"><label>Hours</label><input id="vsHours" type="number" value="0" min="0"></div>
          <div class="fg"><label>Mins</label><input id="vsMins" type="number" value="0" min="0"></div>
        </div>
        <div class="g2">
          <div class="fg"><label>Speed Label</label><input id="vsSpd" value="5 Mbps"></div>
          <div class="fg"><label>Price (৳)</label><input id="vsPrice" type="number" value="15" min="0"></div>
        </div>
        <button class="btn btn-navy" onclick="createVoucher()">Create Voucher</button>
      </div>
      <div class="card">
        <h3>Bulk Batch</h3>
        <div class="g2">
          <div class="fg"><label>Count (1-50)</label><input id="vbCnt" type="number" value="10" min="1" max="50"></div>
          <div class="fg"><label>Prefix</label><input id="vbPref" value="TNX-"></div>
        </div>
        <div class="g3">
          <div class="fg"><label>Days</label><input id="vbDays" type="number" value="1" min="0"></div>
          <div class="fg"><label>Hours</label><input id="vbHours" type="number" value="0" min="0"></div>
          <div class="fg"><label>Mins</label><input id="vbMins" type="number" value="0" min="0"></div>
        </div>
        <div class="g2">
          <div class="fg"><label>Speed Label</label><input id="vbSpd" value="5 Mbps"></div>
          <div class="fg"><label>Price (৳)</label><input id="vbPrice" type="number" value="20" min="0"></div>
        </div>
        <button class="btn btn-teal" style="width:100%" onclick="createBulk()">Generate Batch</button>
      </div>
      <div class="card">
        <h3>All Vouchers</h3>
        <div class="tbl-wrap"><table><thead><tr><th>Code</th><th>Duration</th><th>Price</th><th>Status</th><th></th></tr></thead><tbody id="vListBody"></tbody></table></div>
      </div>
    </div>

    <!-- TAB: Print QR -->
    <div id="tab-printqr" class="tab hidden">
      <div class="card noprint">
        <h3>Printable Voucher Cards</h3>
        <p class="sub">Scan QR to auto-fill and redeem on the portal</p>
        <div style="display:flex;gap:8px">
          <button class="btn btn-navy" style="flex:1" onclick="window.print()">Print Cards</button>
          <button class="btn btn-light" onclick="go('vouchers')">Back</button>
        </div>
      </div>
      <div id="qrList"></div>
    </div>

    <!-- TAB: Orders -->
    <div id="tab-orders" class="tab hidden">
      <div class="card">
        <h3>Package Orders</h3>
        <p class="sub">Approve bKash / Nagad / Rocket / Cash orders to issue voucher &amp; unlock device</p>
        <div id="orderList"></div>
      </div>
    </div>

    <!-- TAB: Packages -->
    <div id="tab-packages" class="tab hidden">
      <div class="card">
        <h3 id="pkFormTitle">Add / Edit Package</h3>
        <input type="hidden" id="pkId">
        <div class="fg"><label>Package Name</label><input id="pkName" placeholder="e.g. 24 Hour Day Pass"></div>
        <div class="g3">
          <div class="fg"><label>Days</label><input id="pkDays" type="number" value="1" min="0"></div>
          <div class="fg"><label>Hours</label><input id="pkHours" type="number" value="0" min="0"></div>
          <div class="fg"><label>Mins</label><input id="pkMins" type="number" value="0" min="0"></div>
        </div>
        <div class="g3">
          <div class="fg"><label>Price (৳)</label><input id="pkPrice" type="number" value="30" min="0"></div>
          <div class="fg"><label>Speed</label><input id="pkSpd" value="8 Mbps"></div>
          <div class="fg"><label>Devices</label><input id="pkDev" type="number" value="1" min="1"></div>
        </div>
        <div class="sw-row"><span>Visible on User Portal</span><input type="checkbox" id="pkVis" checked></div>
        <div style="display:flex;gap:8px;margin-top:10px">
          <button class="btn btn-teal" style="flex:1" onclick="savePkg()">Save Package</button>
          <button class="btn btn-light" onclick="resetPkgForm()">Clear</button>
        </div>
      </div>
      <div class="card">
        <h3>Configured Packages</h3>
        <div id="pkgAdminList"></div>
      </div>
    </div>

    <!-- TAB: Whitelist / IoT -->
    <div id="tab-whitelist" class="tab hidden">
      <div class="card">
        <h3>MAC Address Whitelist</h3>
        <p class="sub">Permanent bypass for CCTV, Smart TV, ESP nodes &amp; VIP phones (add your phone before enabling DHCP Takeover!)</p>
        <div class="fg"><label>Device Name</label><input id="wlName" placeholder="e.g. My Phone"></div>
        <div class="fg"><label>MAC Address</label><input id="wlMac" placeholder="AA:BB:CC:DD:EE:FF" style="text-transform:uppercase"></div>
        <button class="btn btn-navy" onclick="addWl()">Add Device</button>
      </div>
      <div class="card">
        <h3>Whitelisted Devices</h3>
        <div class="tbl-wrap"><table><thead><tr><th>Name</th><th>MAC</th><th></th></tr></thead><tbody id="wlBody"></tbody></table></div>
      </div>
    </div>

    <!-- TAB: Security & Allowlist -->
    <div id="tab-security" class="tab hidden">
      <div class="card">
        <h3>VPN &amp; DNS Guard</h3>
        <div class="sw-row"><span>Anti-VPN / Private Relay Guard</span><input type="checkbox" id="secAntiVpn"></div>
        <div class="sw-row"><span>Auto-Blacklist Detected VPN MAC</span><input type="checkbox" id="secAutoBl"></div>
        <div class="fg" style="margin-top:10px"><label>Allowed Private DNS</label><input id="allowDns" placeholder="94.140.14.14, dns.adguard.com"></div>
        <div class="fg"><label>Walled Garden Wildcard Domains</label><textarea id="allowDom" rows="3" placeholder="*.bka.sh, *.nagad.com.bd"></textarea></div>
        <div class="fg"><label>Blocked DoH / DoT / Private DNS / VPN Domains</label><textarea id="blockVpnDom" rows="3" placeholder="dns.google,one.one.one.one,mask.icloud.com,use-application-dns.net"></textarea></div>
        <button class="btn btn-teal" style="width:100%" onclick="saveSecurity()">Save Security &amp; Allowlist</button>
      </div>
      <div class="card">
        <h3>Blacklist MAC</h3>
        <div class="g2">
          <input id="blMac" placeholder="AA:BB:CC:DD:EE:FF" style="border:1.5px solid rgba(15,23,42,.12);border-radius:10px;padding:9px;text-transform:uppercase">
          <button class="btn btn-bad" onclick="addBl()">Block MAC</button>
        </div>
        <div class="tbl-wrap" style="margin-top:10px"><table><thead><tr><th>MAC</th><th>Reason</th><th></th></tr></thead><tbody id="blBody"></tbody></table></div>
      </div>
    </div>

    <!-- TAB: Wi-Fi Bridge -->
    <div id="tab-bridge" class="tab hidden">
      <div class="card">
        <div style="display:flex;justify-content:space-between;align-items:center;margin-bottom:8px">
          <div><h3>Wi-Fi Bridge &amp; DHCP Takeover</h3><p class="sub" style="margin:0">Connect to 2.4 GHz Main Router</p></div>
          <button class="btn btn-light btn-sm" onclick="scanWifi()">Scan Wi-Fi</button>
        </div>
        <div id="scanRes" style="margin-bottom:10px"></div>
        <div class="fg"><label>Main Router SSID (2.4 GHz)</label><input id="brSsid" placeholder="Select or type SSID"></div>
        <div class="fg"><label>Main Router Password</label><input id="brPass" type="password" placeholder="Wi-Fi Password"></div>
        <div class="g2">
          <div class="fg"><label>ESP32 Static IP</label><input id="brIp" value="192.168.1.50"></div>
          <div class="fg"><label>Gateway (Router IP)</label><input id="brGw" value="192.168.1.1"></div>
        </div>
        <div class="g2">
          <div class="fg"><label>Subnet Mask</label><input id="brMask" value="255.255.255.0"></div>
          <div class="fg"><label>Upstream DNS</label><input id="brDns" value="8.8.8.8"></div>
        </div>
        <div class="sw-row"><span>DHCP Takeover (turn Main Router DHCP OFF)</span><input type="checkbox" id="brDhcp"></div>
        <div class="sw-row"><span>Strict Internet Block (Unauthorized)</span><input type="checkbox" id="brStrict"></div>
        <div class="g2" style="margin-top:8px">
          <div class="fg"><label>DHCP Lease Unauth (sec)</label><input id="brLeaseUn" type="number" min="30" max="600" value="60"></div>
          <div class="fg"><label>DHCP Lease Auth (sec)</label><input id="brLeaseAu" type="number" min="60" max="3600" value="150"></div>
        </div>
        <div class="sw-row"><span>SoftAP NAPT Internet Sharing</span><input type="checkbox" id="brNapt"></div>
        <div class="sw-row"><span>ESP32 SoftAP Enabled (OFF = STA-only mode)</span><input type="checkbox" id="brApEn"></div>
        <div class="sw-row"><span>Hide ESP32 SoftAP SSID</span><input type="checkbox" id="brApHid"></div>
        <div class="sub" style="margin-top:6px;padding:8px 11px;background:rgba(13,148,136,.08);border:1px solid rgba(13,148,136,.22);border-radius:11px;color:#0f4c45">
          <b>AP Lockout Safety:</b> If SoftAP is OFF and Main Router stays offline for <b>60s</b>, ESP32 auto-enables a temporary SoftAP. Press <b>BOOT (GPIO 0) for 2–3s</b> anytime to turn AP back ON &amp; visible (no data erased). <code>5s</code> = Soft Reset, <code>10s</code> = Factory Reset.
        </div>
        <div class="sub" style="margin-top:8px;padding:9px 11px;background:rgba(245,158,11,.1);border:1px solid rgba(245,158,11,.25);border-radius:11px;color:#92400e">
          <b>Note:</b> Revoke/blacklist blocks immediately on next DNS/DHCP renew (within lease time). For instant kick on the Main Router, use router Firewall/MAC Filter or the optional Webhook below.
        </div>
        <button class="btn btn-navy" style="margin-top:10px" onclick="saveBridge()">Save &amp; Connect Bridge</button>
      </div>

      <div class="card">
        <h3>Router Webhook / API Hook (Optional)</h3>
        <p class="sub">Trigger real-time MikroTik / OpenWrt / custom HTTP rules on authorize, revoke, blacklist &amp; expire events.</p>
        <div class="sw-row"><span>Enable Router Webhook</span><input type="checkbox" id="whEn"></div>
        <div class="fg" style="margin-top:8px"><label>Webhook URL (POST JSON)</label><input id="whUrl" placeholder="http://192.168.1.1:8080/hook"></div>
        <div class="fg"><label>Shared Secret (X-Webhook-Secret)</label><input id="whSec" type="password" placeholder="Optional secret token"></div>
        <button class="btn btn-teal" style="width:100%" onclick="saveBridge()">Save Webhook &amp; Bridge</button>
      </div>

      <div class="card">
        <h3>50-User Hardening Checklist (Main Router)</h3>
        <p class="sub">ESP32 cannot stop Layer-2 static IP bypass alone (traffic skips ESP32). Configure these on your Main Router for rock-solid security:</p>
        <div style="font-size:12px;line-height:1.65;color:var(--ink2)">
          1. Turn <b>Main Router DHCP OFF</b> (ESP32 DHCP pool manages <code>.50–.249</code> without collisions).<br>
          2. Turn <b>AP / Client Isolation ON</b> on guest Wi-Fi SSIDs where supported.<br>
          3. Block <b>TCP/UDP Port 853 (DoT)</b> on the router firewall for unauthorized clients.<br>
          4. Use <b>Static ARP Binding / Firewall</b> to restrict direct gateway (<code>192.168.1.1</code>) bypass.<br>
          5. Whitelist your own phone &amp; CCTV/IoT MACs in <b>Whitelist / IoT</b> before enabling DHCP Takeover.
        </div>
      </div>
    </div>

    <!-- TAB: Settings -->
    <div id="tab-settings" class="tab hidden">
      <div class="card">
        <h3>Contact, Payments &amp; Telegram</h3>
        <div class="g2">
          <div class="fg"><label>ESP32 Hotspot AP SSID</label><input id="stApSsid"></div>
          <div class="fg"><label>Connected Blue LED</label>
            <select id="stLedMode">
              <option value="off">Off (Default)</option>
              <option value="blink5s">Blink every 5s (100ms)</option>
              <option value="solid">Solid ON</option>
            </select>
          </div>
        </div>
        <div class="g2">
          <div class="fg"><label>Support Phone</label><input id="stPhone"></div>
          <div class="fg"><label>Telegram Username</label><input id="stTgUser"></div>
        </div>
        <div class="g2">
          <div class="fg"><label>Email</label><input id="stEmail"></div>
          <div class="fg"><label>Portfolio / Website URL</label><input id="stWeb"></div>
        </div>
        <div class="g3">
          <div class="fg"><label>bKash</label><input id="stBkash"></div>
          <div class="fg"><label>Nagad</label><input id="stNagad"></div>
          <div class="fg"><label>Rocket</label><input id="stRocket"></div>
        </div>
        <h4 style="font-size:13px;margin:10px 0 6px">Telegram Bot Alerts</h4>
        <div class="fg"><label>Bot Token</label><input id="stTgTok" placeholder="123456:ABC..."></div>
        <div class="fg"><label>Admin Chat ID</label><input id="stTgChat" placeholder="987654321"></div>
        <div class="sw-row"><span>Alert on New Device</span><input type="checkbox" id="stTgDev"></div>
        <div class="sw-row"><span>Alert on New Order</span><input type="checkbox" id="stTgOrd"></div>
        <div style="display:flex;gap:8px;margin-top:12px">
          <button class="btn btn-teal" style="flex:1" onclick="saveSettings()">Save Settings</button>
          <button class="btn btn-light" onclick="testTg()">Test TG</button>
        </div>
      </div>

      <div class="card">
        <h3>Admin Path, Password &amp; System</h3>
        <div class="fg"><label>Custom Console Path (reboot required to switch, default /admin)</label><input id="stAdminPath" placeholder="/admin"></div>
        <div class="g2">
          <input id="newPass" type="password" placeholder="New password (min 6)" style="border:1.5px solid rgba(15,23,42,.12);border-radius:10px;padding:9px">
          <button class="btn btn-navy" onclick="changePass()">Update</button>
        </div>
        <div style="display:flex;gap:8px;margin-top:12px">
          <button class="btn btn-light" style="flex:1" onclick="sysAction('/api/admin/reboot','Reboot ESP32 now?')">Reboot</button>
          <button class="btn btn-light" style="flex:1" onclick="sysAction('/api/admin/reset/soft','Reset Wi-Fi & Admin password?')">Soft Reset</button>
          <button class="btn btn-bad" style="flex:1" onclick="sysAction('/api/admin/reset/factory','FULL FACTORY RESET?')">Factory Reset</button>
        </div>
      </div>
    </div>
  </main>

  <!-- Floating Bottom Nav -->
  <div class="bnav-wrap noprint">
    <nav class="bnav">
      <button class="bn on" data-t="monitor" onclick="go('monitor')"><svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2"><rect x="3" y="3" width="7" height="7" rx="1"/><rect x="14" y="3" width="7" height="7" rx="1"/><rect x="14" y="14" width="7" height="7" rx="1"/><rect x="3" y="14" width="7" height="7" rx="1"/></svg>Monitor</button>
      <button class="bn" data-t="devices" onclick="go('devices')"><svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2"><rect x="5" y="2" width="14" height="20" rx="2"/><line x1="12" y1="18" x2="12.01" y2="18"/></svg>Devices</button>
      <button class="bn" data-t="vouchers" onclick="go('vouchers')"><svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2"><path d="M2 9a3 3 0 0 1 0 6v2a2 2 0 0 0 2 2h16a2 2 0 0 0 2-2v-2a3 3 0 0 1 0-6V7a2 2 0 0 0-2-2H4a2 2 0 0 0-2 2Z"/></svg>Vouchers</button>
      <button class="bn" data-t="editor" onclick="go('editor')"><svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2"><path d="M12 20h9"/><path d="M16.5 3.5a2.121 2.121 0 0 1 3 3L7 19l-4 1 1-4L16.5 3.5z"/></svg>Editor</button>
      <button class="bn" data-t="more" onclick="openMods()"><svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2"><circle cx="12" cy="12" r="1"/><circle cx="19" cy="12" r="1"/><circle cx="5" cy="12" r="1"/></svg>More</button>
    </nav>
  </div>
</div>

<!-- All Modules Sheet -->
<div class="mod-bg noprint" id="modSheet" onclick="if(event.target===this)closeMods()">
  <div class="mod-box">
    <div style="display:flex;justify-content:space-between;align-items:center">
      <div><h3>All Modules</h3><p class="sub" style="margin:0">Quick Navigation &amp; Controls</p></div>
      <button class="btn btn-light btn-sm" onclick="closeMods()">×</button>
    </div>
    <div class="mod-grid">
      <div class="mod-item" onclick="go('monitor');closeMods()"><svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2"><rect x="3" y="3" width="7" height="7"/><rect x="14" y="3" width="7" height="7"/><rect x="14" y="14" width="7" height="7"/><rect x="3" y="14" width="7" height="7"/></svg>Monitor</div>
      <div class="mod-item" onclick="go('devices');closeMods()"><svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2"><rect x="5" y="2" width="14" height="20" rx="2"/></svg>Devices</div>
      <div class="mod-item" onclick="go('bridge');closeMods()"><svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2"><path d="M5 12.55a11 11 0 0 1 14.08 0"/><line x1="12" y1="20" x2="12.01" y2="20"/></svg>Wi-Fi Bridge</div>
      <div class="mod-item" onclick="go('editor');closeMods()"><svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2"><path d="M12 20h9"/><path d="M16.5 3.5a2.121 2.121 0 0 1 3 3L7 19l-4 1 1-4L16.5 3.5z"/></svg>Portal Editor</div>
      <div class="mod-item" onclick="go('packages');closeMods()"><svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2"><path d="M21 16V8a2 2 0 0 0-1-1.73l-7-4a2 2 0 0 0-2 0l-7 4A2 2 0 0 0 3 8v8a2 2 0 0 0 1 1.73l7 4a2 2 0 0 0 2 0l7-4A2 2 0 0 0 21 16z"/></svg>Packages</div>
      <div class="mod-item" onclick="go('orders');closeMods()"><svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2"><path d="M14 2H6a2 2 0 0 0-2 2v16a2 2 0 0 0 2 2h12a2 2 0 0 0 2-2V8z"/></svg>Orders</div>
      <div class="mod-item" onclick="go('whitelist');closeMods()"><svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2"><path d="M12 22s8-4 8-10V5l-8-3-8 3v7c0 6 8 10 8 10z"/></svg>Whitelist/IoT</div>
      <div class="mod-item" onclick="go('security');closeMods()"><svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2"><rect x="3" y="11" width="18" height="11" rx="2"/><path d="M7 11V7a5 5 0 0 1 10 0v4"/></svg>VPN/Allowlist</div>
      <div class="mod-item" onclick="go('printqr');closeMods()"><svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2"><rect x="3" y="3" width="6" height="6"/><rect x="15" y="3" width="6" height="6"/><rect x="3" y="15" width="6" height="6"/></svg>Print QR</div>
      <div class="mod-item" onclick="go('settings');closeMods()"><svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2"><circle cx="12" cy="12" r="3"/></svg>Settings</div>
      <div class="mod-item" onclick="location.href='/'"><svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2"><circle cx="12" cy="12" r="10"/><path d="M2 12h20"/></svg>User Portal</div>
      <div class="mod-item" onclick="doLogout()"><svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2"><path d="M9 21H5a2 2 0 0 1-2-2V5a2 2 0 0 1 2-2h4"/><polyline points="16 17 21 12 16 7"/><line x1="21" y1="12" x2="9" y2="12"/></svg>Sign Out</div>
    </div>
    <div style="text-align:center;font-size:11px;color:#64748b">Developed by Tarikul Islam (Tnayem48)</div>
  </div>
</div>

<script>
let TOKEN=localStorage.getItem('hs_tok')||'';
let DEV_DATA=[],DEV_FILTER='all',V_DATA=[],PKG_DATA=[];
const $=id=>document.getElementById(id);
const esc=s=>String(s||'').replace(/[&<>"']/g,m=>({'&':'&amp;','<':'&lt;','>':'&gt;','"':'&quot;',"'":'&#39;'}[m]));
function toast(m){const t=$('toast');t.textContent=m;t.classList.add('show');setTimeout(()=>t.classList.remove('show'),2400)}
function api(u,opts){
  opts=opts||{};opts.headers=opts.headers||{};
  if(TOKEN)opts.headers['X-Auth-Token']=TOKEN;
  if(opts.body && typeof opts.body==='object'){opts.headers['Content-Type']='application/json';opts.body=JSON.stringify(opts.body)}
  return fetch(u,opts).then(async r=>{if(r.status===401){TOKEN='';localStorage.removeItem('hs_tok');showLogin();throw new Error('Unauthorized')}return r.json()});
}
function checkAuth(){
  fetch('/api/admin/authinfo').then(r=>r.json()).then(j=>{
    if(j.title){$('lTitle').textContent=j.title;$('hTitle').textContent=j.title}
    if(j.firstRun){$('lDesc').textContent='First-time setup: create your Administrator Password (min 6 characters).';$('lLbl').textContent='Create Admin Password';$('lBtn').textContent='Set Password & Sign In'}
    if(TOKEN){api('/api/admin/status').then(s=>{showApp();renderStatus(s);refreshAll()}).catch(()=>showLogin())}
  }).catch(()=>{});
}
function showLogin(){$('loginView').classList.remove('hidden');$('appView').classList.add('hidden')}
function showApp(){$('loginView').classList.add('hidden');$('appView').classList.remove('hidden')}
function doLogin(){
  const p=$('lPass').value;$('lErr').textContent='';
  fetch('/api/admin/login',{method:'POST',headers:{'Content-Type':'application/json'},body:JSON.stringify({password:p})})
  .then(r=>r.json()).then(j=>{
    if(j.ok){TOKEN=j.token;localStorage.setItem('hs_tok',TOKEN);showApp();refreshAll()}
    else{$('lErr').textContent=j.msg||'Invalid password'}
  }).catch(()=>{$('lErr').textContent='Connection error'});
}
function doLogout(){api('/api/admin/logout',{method:'POST'}).catch(()=>{});TOKEN='';localStorage.removeItem('hs_tok');closeMods();showLogin()}
function openMods(){$('modSheet').classList.add('open')}
function closeMods(){$('modSheet').classList.remove('open')}
function go(tab){
  document.querySelectorAll('.tab').forEach(t=>t.classList.add('hidden'));
  const el=$('tab-'+tab);if(el)el.classList.remove('hidden');
  document.querySelectorAll('.bn').forEach(b=>b.classList.toggle('on',b.dataset.t===tab));
  if(tab==='devices')loadDevices();
  if(tab==='vouchers'||tab==='printqr')loadVouchers();
  if(tab==='orders')loadOrders();
  if(tab==='packages')loadPackages();
  if(tab==='whitelist')loadWl();
  if(tab==='security')loadSecurity();
  if(tab==='bridge'||tab==='settings'||tab==='editor')loadSettings();
  window.scrollTo(0,0);
}
function fmtUptime(s){const d=Math.floor(s/86400),h=Math.floor((s%86400)/3600),m=Math.floor((s%3600)/60),ss=s%60;return (d?d+'d ':'')+String(h).padStart(2,'0')+':'+String(m).padStart(2,'0')+':'+String(ss).padStart(2,'0')}
function fmtKB(b){b=parseInt(b||0);if(b>1048576)return (b/1048576).toFixed(1)+' MB';return Math.round(b/1024)+' KB'}
function loadStatus(){api('/api/admin/status').then(renderStatus).catch(()=>{})}
function renderStatus(j){
  $('hTitle').textContent=j.title||'Tnayem48 WIFI ZONE';
  $('mBrand').textContent=j.title||'Tnayem48 WIFI ZONE';
  $('hSub').textContent=(j.wan?'Bridge Online':'AP Mode')+(j.staSsid?' · '+j.staSsid:'')+(j.rssi?' · '+j.rssi+' dBm':'');
  $('hDate').textContent='Today: '+(j.date||'NTP');
  $('hDevId').textContent=j.deviceId||'TNX-ESP32';
  $('mRev').textContent='৳'+(j.revenue||0);
  $('mMeta').innerHTML='Uptime: '+fmtUptime(j.uptime||0)+' · WAN: '+(j.staIp||'Not Connected')+'<br>Mode: '+(j.dhcpTakeover?'DHCP Takeover':'SoftAP NAPT')+(j.strictBlock?' · Strict Block':'');
  $('mOnlineBadge').textContent=j.wan?'ONLINE':'AP ONLY';
  $('mVTot').textContent=j.vTotal||0;$('mVUsed').textContent=j.vUsed||0;$('mVFree').textContent=j.vFree||0;$('mOnline').textContent=j.online||0;
  $('vStockLbl').textContent=j.vFree||0;$('qOrdCnt').textContent=j.pendingOrders||0;
  $('mRx').textContent=fmtKB(j.rxBytes);$('mTx').textContent=fmtKB(j.txBytes);
  $('mHealthSub').textContent='AP: '+(j.apSsid||'Tnayem48 WIFI ZONE')+' · Leases: '+(j.online||0);
  const cpu=Math.min(99,Math.max(8,parseInt(j.cpu||22)));
  $('rCpu').style.setProperty('--p',cpu+'%');$('rCpu').innerHTML='<span>'+cpu+'%</span>';
  const hp=Math.round((j.freeHeap||0)/1024),hpPct=Math.min(100,Math.round((j.freeHeap||0)/320000*100));
  $('rHeap').style.setProperty('--p',hpPct+'%');$('rHeap').innerHTML='<span>'+hp+'K</span>';
  const fsFree=Math.round((j.fsFree||0)/1024),fsPct=Math.min(100,Math.round((j.fsFree||0)/Math.max(1,j.fsTotal||1)*100));
  $('rFs').style.setProperty('--p',fsPct+'%');$('rFs').innerHTML='<span>'+fsFree+'K</span>';
  const ab=$('authLogBody');ab.innerHTML='';
  (j.authLog||[]).forEach(a=>{ab.innerHTML+='<tr><td><b>'+esc(a.code)+'</b></td><td style="font-family:monospace">'+esc(a.mac)+'</td><td><span class="badge ok">'+esc(a.mode)+'</span></td></tr>'});
  if(!(j.authLog||[]).length)ab.innerHTML='<tr><td colspan="3" style="color:#64748b;text-align:center">No recent authorizations</td></tr>';
}
function clearAuthLog(){api('/api/admin/authlog/clear',{method:'POST'}).then(()=>{toast('Log cleared');loadStatus()})}
function loadDevices(){api('/api/admin/devices').then(j=>{DEV_DATA=j.devices||[];$('dTot').textContent=j.total||0;$('dAct').textContent=j.active||0;$('dWl').textContent=j.wl||0;$('dBlk').textContent=j.blocked||0;renderDevices()}).catch(()=>{})}
function setDevFilter(f,el){DEV_FILTER=f;document.querySelectorAll('#devChips .chip').forEach(c=>c.classList.remove('on'));el.classList.add('on');renderDevices()}
function renderDevices(){
  const q=($('devSearch').value||'').toLowerCase(), box=$('devList');box.innerHTML='';
  DEV_DATA.filter(d=>{
    if(DEV_FILTER==='main'&&d.src!=='Main Router')return false;
    if(DEV_FILTER==='ap'&&d.src!=='Hotspot AP')return false;
    if(DEV_FILTER==='active'&&!d.allowed)return false;
    if(DEV_FILTER==='blocked'&&d.allowed)return false;
    if(q && !JSON.stringify(d).toLowerCase().includes(q))return false;
    return true;
  }).forEach(d=>{
    const st=d.blacklisted?'<span class="badge bad">Blacklisted</span>':d.allowed?'<span class="badge ok">Allowed</span>':'<span class="badge warn">Blocked</span>';
    const el=document.createElement('div');el.className='dev';
    el.innerHTML='<div class="dev-top"><div><div class="dev-name">'+esc(d.name||d.mac)+'</div><span class="badge">'+esc(d.src)+'</span> '+(d.voucher?'<span class="badge id">'+esc(d.voucher)+'</span>':'')+'</div>'+st+'</div>'+
    '<div class="dev-meta">IP: '+esc(d.ip)+' · MAC: '+esc(d.mac)+'<br>Validity: '+(d.whitelisted?'Permanent (IoT)':d.remSec>0?fmtUptime(d.remSec):'None')+'</div>'+
    '<div class="dev-acts">'+
      '<button class="btn btn-light btn-sm" onclick="devRename(\''+esc(d.mac)+'\',\''+esc(d.name)+'\')">Rename</button>'+
      (d.whitelisted?'':'<button class="btn btn-teal btn-sm" onclick="devAct(\''+esc(d.mac)+'\',\'whitelist\')">Whitelist</button>')+
      (d.blacklisted?'<button class="btn btn-ok btn-sm" onclick="devAct(\''+esc(d.mac)+'\',\'unblacklist\')">Unblock</button>':'<button class="btn btn-bad btn-sm" onclick="devAct(\''+esc(d.mac)+'\',\'blacklist\')">Blacklist</button>')+
      (d.allowed&&!d.whitelisted?'<button class="btn btn-light btn-sm" onclick="devAct(\''+esc(d.mac)+'\',\'revoke\')">Cut</button>':'')+
    '</div>';
    box.appendChild(el);
  });
  if(!box.innerHTML)box.innerHTML='<p class="sub" style="text-align:center">No matching devices</p>';
}
function devAct(mac,act){api('/api/admin/device/action',{method:'POST',body:{mac,action:act}}).then(j=>{toast(j.msg||'Updated');loadDevices();loadStatus()})}
function devRename(mac,old){const n=prompt('Device name for '+mac,old||'');if(n!==null)api('/api/admin/device/action',{method:'POST',body:{mac,action:'rename',name:n}}).then(()=>{toast('Renamed');loadDevices()})}
function exportDevicesCsv(){
  fetch('/api/admin/devices/export',{headers:{'X-Auth-Token':TOKEN}}).then(r=>{
    if(!r.ok)throw new Error('Export failed');
    return r.blob();
  }).then(blob=>{
    const u=URL.createObjectURL(blob),a=document.createElement('a');
    a.href=u;a.download='tnayem48_devices.csv';document.body.appendChild(a);a.click();a.remove();URL.revokeObjectURL(u);
    toast('CSV exported!');
  }).catch(()=>toast('Export failed'));
}
function importDevicesCsv(inp){
  const f=inp.files&&inp.files[0];if(!f)return;
  const fd=new FormData();fd.append('file',f);
  toast('Importing CSV...');
  fetch('/api/admin/devices/import',{method:'POST',headers:{'X-Auth-Token':TOKEN},body:fd})
  .then(r=>r.json()).then(j=>{toast(j.msg||('Imported '+(j.imported||0)));inp.value='';loadDevices();loadStatus()})
  .catch(()=>{toast('Import failed');inp.value=''});
}
function loadVouchers(){api('/api/admin/vouchers').then(j=>{V_DATA=j.vouchers||[];renderVouchers();renderQR()}).catch(()=>{})}
function renderVouchers(){
  const b=$('vListBody');b.innerHTML='';
  V_DATA.forEach(v=>{
    const dur=(v.days?v.days+'d ':'')+(v.hours?v.hours+'h ':'')+(v.mins?v.mins+'m':'');
    const st=v.used?'<span class="badge warn">Used</span>':'<span class="badge ok">Unused</span>';
    b.innerHTML+='<tr><td><b>'+esc(v.code)+'</b></td><td>'+esc(dur||'1d')+'</td><td>৳'+v.price+'</td><td>'+st+'</td><td><button class="btn btn-bad btn-sm" onclick="delV(\''+esc(v.code)+'\')">×</button></td></tr>';
  });
}
function createVoucher(){
  api('/api/admin/voucher/create',{method:'POST',body:{code:$('vsCode').value.trim(),days:+$('vsDays').value,hours:+$('vsHours').value,mins:+$('vsMins').value,speed:$('vsSpd').value,price:+$('vsPrice').value}})
  .then(j=>{toast(j.ok?'Created '+j.code:j.msg);$('vsCode').value='';loadVouchers();loadStatus()});
}
function createBulk(){
  api('/api/admin/voucher/bulk',{method:'POST',body:{count:+$('vbCnt').value,prefix:$('vbPref').value.trim(),days:+$('vbDays').value,hours:+$('vbHours').value,mins:+$('vbMins').value,speed:$('vbSpd').value,price:+$('vbPrice').value}})
  .then(j=>{toast(j.ok?'Created '+j.created+' vouchers':j.msg);loadVouchers();loadStatus()});
}
function delV(code){api('/api/admin/voucher/delete',{method:'POST',body:{code}}).then(()=>{toast('Deleted');loadVouchers();loadStatus()})}
function qrSvg(str){
  const EXP=new Array(256),LOG=new Array(256);let x=1;
  for(let i=0;i<255;i++){EXP[i]=x;LOG[x]=i;x<<=1;if(x&256)x^=285}EXP[255]=EXP[0];
  function gmul(a,b){return a&&b?EXP[(LOG[a]+LOG[b])%255]:0}
  function gpoly(n){let p=[1];for(let i=0;i<n;i++){const q=[1,EXP[i]],r=new Array(p.length+1).fill(0);for(let j=0;j<p.length;j++)for(let k=0;k<2;k++)r[j+k]^=gmul(p[j],q[k]);p=r}return p}
  function rs(data,ec){const gen=gpoly(ec),res=data.concat(new Array(ec).fill(0));for(let i=0;i<data.length;i++){const c=res[i];if(c)for(let j=0;j<gen.length;j++)res[i+j]^=gmul(gen[j],c)}return res.slice(data.length)}
  const bytes=[];for(let i=0;i<str.length;i++)bytes.push(str.charCodeAt(i)&255);
  const SPECS=[[1,19,7,21,0],[2,34,10,25,18],[3,55,15,29,22],[4,80,20,33,26]];
  const sp=SPECS.find(s=>bytes.length+2<=s[1])||SPECS[3];
  const [ver,dc,ec,sz,al]=sp;
  let bits='0100'+bytes.length.toString(2).padStart(8,'0');
  bytes.slice(0,dc-2).forEach(b=>bits+=b.toString(2).padStart(8,'0'));
  bits+='0000';while(bits.length%8)bits+='0';
  const cw=[];for(let i=0;i<bits.length;i+=8)cw.push(parseInt(bits.slice(i,i+8),2));
  let pad=0xEC;while(cw.length<dc){cw.push(pad);pad=pad===0xEC?0x11:0xEC}
  const all=cw.concat(rs(cw,ec));
  const m=Array.from({length:sz},()=>Array(sz).fill(-1));
  function finder(r,c){for(let dr=-1;dr<=7;dr++)for(let dc=-1;dc<=7;dc++){const rr=r+dr,cc=c+dc;if(rr<0||cc<0||rr>=sz||cc>=sz)continue;const in7=dr>=0&&dr<=6&&dc>=0&&dc<=6,bd=dr===0||dr===6||dc===0||dc===6,ct=dr>=2&&dr<=4&&dc>=2&&dc<=4;m[rr][cc]=in7&&(bd||ct)?1:0}}
  finder(0,0);finder(0,sz-7);finder(sz-7,0);
  if(al)for(let dr=-2;dr<=2;dr++)for(let dc=-2;dc<=2;dc++)m[al+dr][al+dc]=(Math.abs(dr)===2||Math.abs(dc)===2||(!dr&&!dc))?1:0;
  for(let i=8;i<sz-8;i++){if(m[6][i]<0)m[6][i]=i%2===0?1:0;if(m[i][6]<0)m[i][6]=i%2===0?1:0}
  m[sz-8][8]=1;
  for(let i=0;i<9;i++){if(m[8][i]<0)m[8][i]=0;if(m[i][8]<0)m[i][8]=0}
  for(let i=0;i<8;i++){if(m[8][sz-1-i]<0)m[8][sz-1-i]=0;if(m[sz-1-i][8]<0)m[sz-1-i][8]=0}
  let bi=0,up=true;const ab=all.map(b=>b.toString(2).padStart(8,'0')).join('');
  for(let c=sz-1;c>0;c-=2){if(c===6)c--;for(let k=0;k<sz;k++){const r=up?sz-1-k:k;for(let j=0;j<2;j++){const cc=c-j;if(m[r][cc]<0){const bit=bi<ab.length?+ab[bi++]:0;m[r][cc]=bit^((r+cc)%2===0?1:0)}}}up=!up}
  const fb='111011111000100';
  const f1=[[8,0],[8,1],[8,2],[8,3],[8,4],[8,5],[8,7],[8,8],[7,8],[5,8],[4,8],[3,8],[2,8],[1,8],[0,8]];
  const f2=[[sz-1,8],[sz-2,8],[sz-3,8],[sz-4,8],[sz-5,8],[sz-6,8],[sz-7,8],[8,sz-8],[8,sz-7],[8,sz-6],[8,sz-5],[8,sz-4],[8,sz-3],[8,sz-2],[8,sz-1]];
  for(let i=0;i<15;i++){m[f1[i][0]][f1[i][1]]=+fb[i];m[f2[i][0]][f2[i][1]]=+fb[i]}
  let rects='';for(let r=0;r<sz;r++)for(let c=0;c<sz;c++)if(m[r][c])rects+='<rect x="'+(c+2)+'" y="'+(r+2)+'" width="1" height="1"/>';
  return '<svg class="qr-svg" viewBox="0 0 '+(sz+4)+' '+(sz+4)+'" xmlns="http://www.w3.org/2000/svg"><rect width="100%" height="100%" fill="#fff"/><g fill="#0f172a">'+rects+'</g></svg>';
}
function renderQR(){
  const box=$('qrList');box.innerHTML='';const host=location.hostname||'192.168.4.1';
  const unused=V_DATA.filter(v=>!v.used);
  if(!unused.length){box.innerHTML='<div class="card"><p class="sub" style="text-align:center">No unused vouchers</p></div>';return}
  const title=esc($('hTitle').textContent);
  let html='<table class="qr-tbl"><tbody>';
  for(let i=0;i<unused.length;i+=3){
    html+='<tr>';
    for(let j=0;j<3;j++){
      const v=unused[i+j];
      if(!v){html+='<td></td>';continue}
      const dur=(v.days?v.days+'d ':'')+(v.hours?v.hours+'h ':'')+(v.mins?v.mins+'m':'');
      const spd=esc(v.speed||'Unlimited');
      html+='<td><div class="qr-card"><div class="qr-info"><small>'+title+'</small><h4>'+esc(v.code)+'</h4><p>'+esc((dur||'1d').trim())+' · '+spd+'</p><p><b>৳'+v.price+'</b></p></div>'+qrSvg('http://'+host+'/?code='+encodeURIComponent(v.code))+'</div></td>';
    }
    html+='</tr>';
  }
  html+='</tbody></table>';
  box.innerHTML=html;
}
function loadOrders(){
  api('/api/admin/orders').then(j=>{
    const box=$('orderList');box.innerHTML='';
    (j.orders||[]).forEach(o=>{
      const st=o.status==='approved'?'<span class="badge ok">Approved</span>':o.status==='rejected'?'<span class="badge bad">Rejected</span>':'<span class="badge warn">Pending</span>';
      box.innerHTML+='<div class="dev"><div class="dev-top"><div><div class="dev-name">'+esc(o.pkgName)+' (৳'+o.price+')</div><span class="badge">'+esc(o.method)+'</span> '+st+'</div></div>'+
      '<div class="dev-meta">Phone: '+esc(o.phone)+' · TrxID: '+esc(o.trx)+'<br>MAC: '+esc(o.mac)+' · Voucher: '+esc(o.voucher||'-')+'</div>'+
      (o.status==='pending'?'<div class="dev-acts"><button class="btn btn-ok btn-sm" onclick="ordAct(\''+esc(o.id)+'\',\'approve\')">Approve</button><button class="btn btn-bad btn-sm" onclick="ordAct(\''+esc(o.id)+'\',\'reject\')">Reject</button></div>':'')+'</div>';
    });
    if(!box.innerHTML)box.innerHTML='<p class="sub" style="text-align:center">No orders yet</p>';
  });
}
function ordAct(id,a){api('/api/admin/order/action',{method:'POST',body:{id,action:a}}).then(j=>{toast(j.msg||'Done');loadOrders();loadStatus()})}
function loadPackages(){
  api('/api/admin/packages').then(j=>{
    PKG_DATA=j.packages||[];
    const box=$('pkgAdminList');box.innerHTML='';
    PKG_DATA.forEach((p,i)=>{
      box.innerHTML+='<div class="dev"><div class="dev-top"><div><div class="dev-name">'+esc(p.name)+' — ৳'+p.price+'</div><span class="badge">'+(p.days?p.days+'d ':'')+(p.hours?p.hours+'h ':'')+(p.mins?p.mins+'m':'')+' · '+esc(p.speed)+'</span> '+(p.visible===false?'<span class="badge bad">Hidden</span>':'<span class="badge ok">Visible</span>')+'</div>'+
      '<div style="display:flex;gap:5px"><button class="btn btn-light btn-sm" onclick="editPkg('+i+')">Edit</button><button class="btn btn-bad btn-sm" onclick="delPkg(\''+esc(p.id)+'\')">×</button></div></div></div>';
    });
  });
}
function editPkg(i){
  const p=PKG_DATA[i];if(!p)return;
  $('pkFormTitle').textContent='Editing: '+p.name;
  $('pkId').value=p.id;$('pkName').value=p.name;
  $('pkDays').value=p.days;$('pkHours').value=p.hours;$('pkMins').value=p.mins;
  $('pkPrice').value=p.price;$('pkSpd').value=p.speed;$('pkDev').value=p.devices||1;
  $('pkVis').checked=(p.visible!==false);window.scrollTo(0,0);
}
function resetPkgForm(){
  $('pkFormTitle').textContent='Add / Edit Package';
  $('pkId').value='';$('pkName').value='';$('pkDays').value=1;$('pkHours').value=0;$('pkMins').value=0;
  $('pkPrice').value=30;$('pkSpd').value='8 Mbps';$('pkDev').value=1;$('pkVis').checked=true;
}
function savePkg(){
  api('/api/admin/package/save',{method:'POST',body:{id:$('pkId').value.trim(),name:$('pkName').value.trim(),days:+$('pkDays').value,hours:+$('pkHours').value,mins:+$('pkMins').value,price:+$('pkPrice').value,speed:$('pkSpd').value.trim(),devices:+$('pkDev').value,visible:$('pkVis').checked}})
  .then(j=>{toast(j.ok?'Package saved!':j.msg);resetPkgForm();loadPackages()});
}
function delPkg(id){api('/api/admin/package/delete',{method:'POST',body:{id}}).then(()=>{toast('Deleted');loadPackages()})}
function loadWl(){api('/api/admin/whitelist').then(j=>{const b=$('wlBody');b.innerHTML='';(j.items||[]).forEach(w=>{b.innerHTML+='<tr><td><b>'+esc(w.name)+'</b></td><td style="font-family:monospace">'+esc(w.mac)+'</td><td><button class="btn btn-bad btn-sm" onclick="delWl(\''+esc(w.mac)+'\')">×</button></td></tr>'})})}
function addWl(){api('/api/admin/whitelist/add',{method:'POST',body:{name:$('wlName').value.trim(),mac:$('wlMac').value.trim().toUpperCase()}}).then(()=>{toast('Added');$('wlName').value='';$('wlMac').value='';loadWl();loadStatus()})}
function delWl(mac){api('/api/admin/whitelist/delete',{method:'POST',body:{mac}}).then(()=>{toast('Removed');loadWl();loadStatus()})}
function loadSecurity(){
  api('/api/admin/allowlist').then(j=>{$('secAntiVpn').checked=!!j.antiVpn;$('secAutoBl').checked=!!j.autoBl;$('allowDns').value=j.dns||'';$('allowDom').value=j.domains||'';$('blockVpnDom').value=j.blockedVpn||''});
  api('/api/admin/blacklist').then(j=>{const b=$('blBody');b.innerHTML='';(j.items||[]).forEach(w=>{b.innerHTML+='<tr><td style="font-family:monospace">'+esc(w.mac)+'</td><td>'+esc(w.reason||'Admin')+'</td><td><button class="btn btn-ok btn-sm" onclick="delBl(\''+esc(w.mac)+'\')">Unblock</button></td></tr>'})});
}
function saveSecurity(){api('/api/admin/allowlist/save',{method:'POST',body:{antiVpn:$('secAntiVpn').checked,autoBl:$('secAutoBl').checked,dns:$('allowDns').value,domains:$('allowDom').value,blockedVpn:$('blockVpnDom').value}}).then(()=>toast('Saved security settings'))}
function addBl(){api('/api/admin/blacklist/add',{method:'POST',body:{mac:$('blMac').value.trim().toUpperCase(),reason:'Manual'}}).then(()=>{toast('Blocked');$('blMac').value='';loadSecurity()})}
function delBl(mac){api('/api/admin/blacklist/delete',{method:'POST',body:{mac}}).then(()=>{toast('Unblocked');loadSecurity()})}
let _scanT=null;
function scanWifi(){
  if(_scanT)clearTimeout(_scanT);
  $('scanRes').innerHTML='<p class="sub">Scanning 2.4 GHz networks (non-blocking)...</p>';
  api('/api/admin/wifi/scan').then(j=>{
    if(j.scanning){_scanT=setTimeout(scanWifi,1200);return}
    let h='';(j.nets||[]).forEach(n=>{h+='<button class="chip" style="margin:2px" onclick="$(\'brSsid\').value=\''+esc(n.ssid)+'\'">'+esc(n.ssid)+' ('+n.rssi+'dBm)</button>'});
    $('scanRes').innerHTML=h||'<p class="sub">No networks found</p>';
  }).catch(()=>{$('scanRes').innerHTML='<p class="sub">Scan failed</p>'});
}
function loadSettings(){
  api('/api/admin/settings').then(j=>{
    $('brSsid').value=j.staSsid||'';$('brPass').value=j.staPass||'';
    $('brIp').value=j.staIp||'192.168.1.50';$('brGw').value=j.staGw||'192.168.1.1';
    $('brMask').value=j.staMask||'255.255.255.0';$('brDns').value=j.staDns||'8.8.8.8';
    $('brDhcp').checked=!!j.dhcpTakeover;$('brStrict').checked=!!j.strictBlock;$('brNapt').checked=!!j.naptEnabled;
    $('brApEn').checked=(j.apEnabled!==false);$('brApHid').checked=!!j.apHidden;
    $('brLeaseUn').value=j.leaseUnauth||60;$('brLeaseAu').value=j.leaseAuth||150;
    $('whEn').checked=!!j.webhookEnabled;$('whUrl').value=j.webhookUrl||'';$('whSec').value=j.webhookSecret||'';
    $('stApSsid').value=j.apSsid||'';$('stPhone').value=j.phone||'';$('stTgUser').value=j.tgUser||'';
    $('stEmail').value=j.email||'';$('stWeb').value=j.web||'';
    $('stBkash').value=j.bkash||'';$('stNagad').value=j.nagad||'';$('stRocket').value=j.rocket||'';
    $('stTgTok').value=j.tgToken||'';$('stTgChat').value=j.tgChat||'';
    $('stTgDev').checked=!!j.tgNotifyDev;$('stTgOrd').checked=!!j.tgNotifyOrd;
    // Portal Editor fields
    $('edTitle').value=j.title||'';$('edApSsid').value=j.apSsid||'';$('edLogoMono').value=j.logoMono||'T';
    $('edOnlineBn').value=j.onlineBn||'';$('edOnlineEn').value=j.onlineEn||'';
    $('edVTitleBn').value=j.vTitleBn||'';$('edVTitleEn').value=j.vTitleEn||'';
    $('edVSubBn').value=j.vSubBn||'';$('edVSubEn').value=j.vSubEn||'';
    $('edVPhBn').value=j.vPhBn||'';$('edVPhEn').value=j.vPhEn||'';
    $('edVBtnBn').value=j.vBtnBn||'';$('edVBtnEn').value=j.vBtnEn||'';
    $('edPHeadBn').value=j.pHeadBn||'';$('edPHeadEn').value=j.pHeadEn||'';
    $('edPHintBn').value=j.pHintBn||'';$('edPHintEn').value=j.pHintEn||'';
    $('edPBuyBn').value=j.pBuyBn||'';$('edPBuyEn').value=j.pBuyEn||'';
    $('edTTitleBn').value=j.tTitleBn||'';$('edTTitleEn').value=j.tTitleEn||'';
    $('edTSubBn').value=j.tSubBn||'';$('edTSubEn').value=j.tSubEn||'';
    $('edAccent').value=j.accent||'#0d9488';
    $('edHeroTag').value=j.heroTag||'';$('edHeroTitleBn').value=j.heroTitleBn||'';$('edHeroTitleEn').value=j.heroTitleEn||'';
    $('edHeroSubBn').value=j.heroSubBn||'';$('edHeroSubEn').value=j.heroSubEn||'';
    $('edHeroPrice').value=j.heroPrice||'';$('edHeroLblBn').value=j.heroLblBn||'';$('edHeroLblEn').value=j.heroLblEn||'';
    $('edHeroDurBn').value=j.heroDurBn||'';$('edHeroDurEn').value=j.heroDurEn||'';
    $('edTickerBn').value=j.tickerBn||'';$('edTickerEn').value=j.tickerEn||'';
    $('edFooter').value=j.footerText||'';$('edRedirectUrl').value=j.redirectUrl||'https://torikul.zone.id/';$('stLedMode').value=j.ledConnectedMode||'off';$('stAdminPath').value=j.adminPath||'/admin';
    $('edTrialEn').checked=!!j.trialEnabled;$('edTrialMin').value=j.trialMin||0;$('edTrialDay').value=j.trialDaily||0;
    $('edShowSpd').checked=!!j.showSpeed;
  });
}
function savePortalEditor(){
  api('/api/admin/portal/save',{method:'POST',body:{
    title:$('edTitle').value.trim(),apSsid:$('edApSsid').value.trim(),logoMono:$('edLogoMono').value.trim(),accent:$('edAccent').value,
    onlineBn:$('edOnlineBn').value.trim(),onlineEn:$('edOnlineEn').value.trim(),
    heroTag:$('edHeroTag').value.trim(),heroTitleBn:$('edHeroTitleBn').value.trim(),heroTitleEn:$('edHeroTitleEn').value.trim(),
    heroSubBn:$('edHeroSubBn').value.trim(),heroSubEn:$('edHeroSubEn').value.trim(),
    heroPrice:$('edHeroPrice').value.trim(),heroLblBn:$('edHeroLblBn').value.trim(),heroLblEn:$('edHeroLblEn').value.trim(),
    heroDurBn:$('edHeroDurBn').value.trim(),heroDurEn:$('edHeroDurEn').value.trim(),
    tickerBn:$('edTickerBn').value.trim(),tickerEn:$('edTickerEn').value.trim(),
    vTitleBn:$('edVTitleBn').value.trim(),vTitleEn:$('edVTitleEn').value.trim(),
    vSubBn:$('edVSubBn').value.trim(),vSubEn:$('edVSubEn').value.trim(),
    vPhBn:$('edVPhBn').value.trim(),vPhEn:$('edVPhEn').value.trim(),
    vBtnBn:$('edVBtnBn').value.trim(),vBtnEn:$('edVBtnEn').value.trim(),
    pHeadBn:$('edPHeadBn').value.trim(),pHeadEn:$('edPHeadEn').value.trim(),
    pHintBn:$('edPHintBn').value.trim(),pHintEn:$('edPHintEn').value.trim(),
    pBuyBn:$('edPBuyBn').value.trim(),pBuyEn:$('edPBuyEn').value.trim(),
    tTitleBn:$('edTTitleBn').value.trim(),tTitleEn:$('edTTitleEn').value.trim(),
    tSubBn:$('edTSubBn').value.trim(),tSubEn:$('edTSubEn').value.trim(),
    footerText:$('edFooter').value.trim(),redirectUrl:$('edRedirectUrl').value.trim()||'https://torikul.zone.id/',
    trialEnabled:$('edTrialEn').checked,trialMin:+$('edTrialMin').value,trialDaily:+$('edTrialDay').value,
    showSpeed:$('edShowSpd').checked
  }}).then(j=>{toast(j.msg||'Portal changes published!');loadStatus()});
}
function saveBridge(){
  api('/api/admin/wifi/save',{method:'POST',body:{staSsid:$('brSsid').value.trim(),staPass:$('brPass').value,staIp:$('brIp').value.trim(),staGw:$('brGw').value.trim(),staMask:$('brMask').value.trim(),staDns:$('brDns').value.trim(),dhcpTakeover:$('brDhcp').checked,strictBlock:$('brStrict').checked,naptEnabled:$('brNapt').checked,apEnabled:$('brApEn').checked,apHidden:$('brApHid').checked,leaseUnauth:+$('brLeaseUn').value,leaseAuth:+$('brLeaseAu').value,webhookEnabled:$('whEn').checked,webhookUrl:$('whUrl').value.trim(),webhookSecret:$('whSec').value}})
  .then(j=>toast(j.msg||'Saved! Connecting...'));
}
function saveSettings(){
  api('/api/admin/settings/save',{method:'POST',body:{apSsid:$('stApSsid').value.trim(),ledConnectedMode:$('stLedMode').value,adminPath:$('stAdminPath').value.trim(),phone:$('stPhone').value.trim(),tgUser:$('stTgUser').value.trim(),email:$('stEmail').value.trim(),web:$('stWeb').value.trim(),bkash:$('stBkash').value.trim(),nagad:$('stNagad').value.trim(),rocket:$('stRocket').value.trim(),tgToken:$('stTgTok').value.trim(),tgChat:$('stTgChat').value.trim(),tgNotifyDev:$('stTgDev').checked,tgNotifyOrd:$('stTgOrd').checked}})
  .then(j=>{toast((j&&j.msg)||'Settings saved!');loadStatus()});
}
function testTg(){api('/api/admin/telegram/test',{method:'POST'}).then(j=>toast(j.msg||'Sent'))}
function changePass(){api('/api/admin/password',{method:'POST',body:{password:$('newPass').value}}).then(j=>{toast(j.msg||'Updated');$('newPass').value=''})}
function sysAction(url,msg){if(confirm(msg))api(url,{method:'POST'}).then(j=>toast(j.msg||'Done'))}
function refreshAll(){loadStatus();loadDevices();loadVouchers()}
checkAuth();
setInterval(()=>{if(TOKEN && !$('appView').classList.contains('hidden'))loadStatus()},5000);
</script>
</body>
</html>)rawliteral";
