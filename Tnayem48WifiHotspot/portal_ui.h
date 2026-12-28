#pragma once
#include <pgmspace.h>

// Liquid Glass Pro Captive Portal UI (v2.5)
// - Single dynamic language toggle button (বাংলা <-> EN)
// - All visible content, hero, ticker, prices, trial, accent theme loaded dynamically
// - Crisp inline SVG icons, frosted glass surfaces, spring transitions, offline-ready
static const char PORTAL_HTML[] PROGMEM = R"rawliteral(<!DOCTYPE html>
<html lang="bn">
<head>
<meta charset="UTF-8">
<meta name="viewport" content="width=device-width,initial-scale=1,maximum-scale=1,user-scalable=no">
<title>Tnayem48 WIFI ZONE</title>
<style>
:root{
  --accent:#0d9488;
  --accent-rgb:13,148,136;
  --ink:#0f172a;
  --ink2:#334155;
  --muted:#64748b;
  --glass:rgba(255,255,255,.72);
  --glass-strong:rgba(255,255,255,.86);
  --line:rgba(255,255,255,.75);
  --border:rgba(15,23,42,.08);
  --shadow:0 12px 32px -12px rgba(15,23,42,.12),0 2px 6px rgba(15,23,42,.04);
  --ok:#059669;
  --bad:#dc2626;
  --ease:cubic-bezier(.22,1,.36,1);
}
*{box-sizing:border-box;margin:0;padding:0;-webkit-tap-highlight-color:transparent}
html{scroll-behavior:smooth}
body{
  font-family:system-ui,-apple-system,"SF Pro Display","Noto Sans Bengali",Roboto,sans-serif;
  color:var(--ink);
  min-height:100vh;
  padding-bottom:88px;
  font-variant-numeric:tabular-nums;
  background:
    radial-gradient(680px 420px at 8% -6%, rgba(var(--accent-rgb),.18), transparent 62%),
    radial-gradient(560px 380px at 96% 8%, rgba(56,189,248,.16), transparent 60%),
    radial-gradient(600px 480px at 50% 100%, rgba(var(--accent-rgb),.10), transparent 65%),
    #f4f7f9;
  background-attachment:fixed;
}
.hidden{display:none!important}

/* Floating Liquid Glass Header */
.hdr-wrap{position:sticky;top:0;z-index:30;padding:10px 12px 4px}
.hdr{
  max-width:480px;margin:0 auto;
  background:var(--glass);
  backdrop-filter:blur(22px) saturate(180%);
  -webkit-backdrop-filter:blur(22px) saturate(180%);
  border:1px solid var(--line);
  box-shadow:0 8px 24px -10px rgba(15,23,42,.12),inset 0 1px 0 rgba(255,255,255,.9);
  border-radius:18px;
  padding:8px 10px 8px 10px;
  display:flex;align-items:center;justify-content:space-between;gap:10px;
}
.brand{display:flex;align-items:center;gap:10px;min-width:0}
.monogram{
  width:36px;height:36px;border-radius:12px;flex-shrink:0;
  background:linear-gradient(145deg,var(--accent),#0f172a);
  color:#fff;font-weight:900;font-size:15px;letter-spacing:-.5px;
  display:flex;align-items:center;justify-content:center;
  box-shadow:0 6px 14px -4px rgba(var(--accent-rgb),.45);
}
.brand-info{min-width:0}
.brand-name{font-size:14px;font-weight:800;letter-spacing:-.2px;white-space:nowrap;overflow:hidden;text-overflow:ellipsis;color:var(--ink)}
.brand-state{display:flex;align-items:center;gap:5px;font-size:10px;font-weight:700;color:var(--muted)}
.dot{width:6px;height:6px;border-radius:50%;background:var(--ok);box-shadow:0 0 0 3px rgba(5,150,105,.18)}

/* Single Dynamic Language Toggle */
.lang-btn{
  flex-shrink:0;
  display:inline-flex;align-items:center;gap:5px;
  padding:7px 12px;border-radius:999px;
  border:1px solid var(--border);
  background:rgba(255,255,255,.85);
  color:var(--ink);font-size:12px;font-weight:800;
  cursor:pointer;
  box-shadow:0 2px 8px rgba(15,23,42,.06);
  transition:transform .18s var(--ease),background .2s;
}
.lang-btn:active{transform:scale(.94)}
.lang-btn svg{width:14px;height:14px;color:var(--accent)}

.wrap{max-width:480px;margin:0 auto;padding:8px 12px}

/* Announcement Ribbon */
.ribbon{
  display:flex;align-items:center;gap:8px;
  background:rgba(255,255,255,.62);
  backdrop-filter:blur(14px);-webkit-backdrop-filter:blur(14px);
  border:1px solid var(--line);border-radius:12px;
  padding:7px 10px;margin-bottom:12px;overflow:hidden;
}
.ribbon-ico{color:var(--accent);flex-shrink:0;display:flex}
.ticker{overflow:hidden;white-space:nowrap;font-size:11.5px;font-weight:600;color:var(--ink2);flex:1}
.ticker span{display:inline-block;padding-left:100%;animation:marq 22s linear infinite}
@keyframes marq{0%{transform:translateX(0)}100%{transform:translateX(-100%)}}

/* Liquid Hero Card */
.hero{
  position:relative;overflow:hidden;border-radius:24px;padding:20px 18px;
  margin-bottom:12px;color:#fff;
  background:
    radial-gradient(240px 180px at 88% 18%, rgba(255,255,255,.22), transparent 70%),
    radial-gradient(220px 220px at 8% 95%, rgba(0,0,0,.22), transparent 70%),
    linear-gradient(135deg,#0f172a 0%,var(--accent) 100%);
  box-shadow:0 18px 38px -14px rgba(var(--accent-rgb),.48),inset 0 1px 0 rgba(255,255,255,.28);
  display:flex;align-items:center;justify-content:space-between;gap:14px;
}
.hero-body{min-width:0;flex:1;position:relative;z-index:2}
.hero-tag{
  display:inline-flex;align-items:center;gap:5px;
  background:rgba(255,255,255,.15);backdrop-filter:blur(8px);
  border:1px solid rgba(255,255,255,.22);
  border-radius:999px;padding:3px 10px;
  font-size:9.5px;font-weight:800;letter-spacing:.6px;text-transform:uppercase;
  margin-bottom:9px;
}
.hero h1{font-size:19px;font-weight:800;line-height:1.28;letter-spacing:-.2px;margin-bottom:6px}
.hero p{font-size:11.5px;line-height:1.45;opacity:.88}
.hero-badge{
  flex-shrink:0;position:relative;z-index:2;
  background:rgba(255,255,255,.94);color:var(--ink);
  border-radius:18px;padding:12px 12px;min-width:86px;text-align:center;
  box-shadow:0 12px 26px -8px rgba(0,0,0,.25);
}
.hero-badge small{display:block;font-size:9px;font-weight:800;color:var(--accent);letter-spacing:.3px;text-transform:uppercase}
.hero-badge strong{display:block;font-size:21px;font-weight:900;line-height:1.15;margin:2px 0;letter-spacing:-.5px}
.hero-badge span{display:inline-block;background:rgba(var(--accent-rgb),.12);color:var(--accent);font-size:9.5px;font-weight:800;padding:2px 7px;border-radius:999px}

/* Glass Cards */
.glass{
  background:var(--glass);
  backdrop-filter:blur(20px) saturate(170%);
  -webkit-backdrop-filter:blur(20px) saturate(170%);
  border:1px solid var(--line);
  box-shadow:var(--shadow),inset 0 1px 0 rgba(255,255,255,.92);
  border-radius:22px;padding:16px;margin-bottom:12px;
}
.wl-banner{
  display:none;align-items:center;gap:10px;
  background:rgba(236,253,245,.82);border:1px solid rgba(16,185,129,.28);
  color:#065f46;border-radius:16px;padding:10px 13px;font-size:12px;font-weight:700;margin-bottom:12px;
}
.wl-banner.show{display:flex}
.exp-banner{
  display:none;align-items:flex-start;gap:10px;
  background:rgba(254,243,199,.92);border:1.5px solid rgba(217,119,6,.38);
  color:#92400e;border-radius:16px;padding:11px 13px;font-size:12px;font-weight:700;
  line-height:1.45;margin-bottom:12px;box-shadow:0 6px 16px -8px rgba(180,83,9,.22);
}
.exp-banner.show{display:flex}
.exp-banner svg{flex-shrink:0;margin-top:2px;color:#d97706}
.exp-code{display:inline-block;margin-top:4px;padding:2px 8px;border-radius:999px;background:rgba(220,38,38,.12);color:#991b1b;font-family:monospace;font-size:10.5px;font-weight:800}

.card-title{font-size:15px;font-weight:800;letter-spacing:-.15px;margin-bottom:3px}
.card-sub{font-size:12px;color:var(--muted);margin-bottom:12px}

/* Voucher Input Row */
.v-row{display:flex;gap:8px;align-items:stretch}
.v-input{
  flex:1;min-width:0;
  border:1.5px solid rgba(15,23,42,.12);
  background:rgba(255,255,255,.9);
  border-radius:14px;padding:12px 14px;
  font-size:14px;font-weight:800;letter-spacing:.6px;text-transform:uppercase;color:var(--ink);
  outline:none;transition:border-color .2s,box-shadow .2s;
}
.v-input::placeholder{text-transform:none;letter-spacing:0;font-weight:600;color:#94a3b8}
.v-input:focus{border-color:var(--accent);box-shadow:0 0 0 4px rgba(var(--accent-rgb),.14)}

/* Buttons */
.btn{
  border:none;border-radius:14px;padding:12px 16px;
  font-size:13px;font-weight:800;cursor:pointer;
  display:inline-flex;align-items:center;justify-content:center;gap:6px;
  transition:transform .16s var(--ease),box-shadow .2s,opacity .2s;
  text-decoration:none;
}
.btn:active{transform:scale(.96)}
.btn-accent{
  background:linear-gradient(135deg,var(--accent),#0f172a);
  color:#fff;
  box-shadow:0 8px 18px -6px rgba(var(--accent-rgb),.5);
}
.btn-soft{
  background:rgba(15,23,42,.06);color:var(--ink);
  border:1px solid var(--border);
}
.btn-full{width:100%}
.msg{font-size:12px;font-weight:700;margin-top:8px;min-height:16px;text-align:center}
.msg.err{color:var(--bad)}.msg.ok{color:var(--ok)}

/* Trial Strip */
.trial{
  display:flex;align-items:center;justify-content:space-between;gap:12px;
  background:var(--glass-strong);
  border:1px solid rgba(var(--accent-rgb),.22);
  border-radius:18px;padding:12px 14px;margin-bottom:12px;
  cursor:pointer;box-shadow:var(--shadow);
  transition:transform .18s var(--ease),border-color .2s;
}
.trial:active{transform:scale(.98)}
.trial-l{display:flex;align-items:center;gap:11px;min-width:0}
.trial-ico{
  width:40px;height:40px;border-radius:13px;flex-shrink:0;
  background:rgba(var(--accent-rgb),.12);color:var(--accent);
  display:flex;align-items:center;justify-content:center;
}
.trial h4{font-size:13.5px;font-weight:800;color:var(--ink)}
.trial p{font-size:11px;color:var(--muted);margin-top:1px}
.trial-go{
  width:32px;height:32px;border-radius:50%;flex-shrink:0;
  background:var(--accent);color:#fff;
  display:flex;align-items:center;justify-content:center;
}

/* Quick Dock */
.dock{display:grid;grid-template-columns:repeat(4,1fr);gap:8px;margin-bottom:14px}
.dock-item{
  background:var(--glass);
  backdrop-filter:blur(16px);-webkit-backdrop-filter:blur(16px);
  border:1px solid var(--line);border-radius:16px;
  padding:11px 4px;text-align:center;cursor:pointer;
  box-shadow:0 4px 14px -6px rgba(15,23,42,.08);
  transition:transform .16s var(--ease),background .2s;
}
.dock-item:active{transform:scale(.95)}
.dock-ico{
  width:32px;height:32px;margin:0 auto 5px;border-radius:10px;
  background:rgba(var(--accent-rgb),.10);color:var(--accent);
  display:flex;align-items:center;justify-content:center;
}
.dock-item span{display:block;font-size:11px;font-weight:700;color:var(--ink2)}

/* Packages Section */
.sec-head{display:flex;justify-content:space-between;align-items:baseline;padding:2px 4px 9px}
.sec-head h2{font-size:15px;font-weight:800;letter-spacing:-.2px}
.sec-head span{font-size:11px;font-weight:600;color:var(--muted)}

.pkg-grid{display:grid;gap:10px}
.pkg{
  background:var(--glass-strong);
  backdrop-filter:blur(18px);-webkit-backdrop-filter:blur(18px);
  border:1px solid var(--line);
  border-radius:20px;padding:15px;
  box-shadow:var(--shadow),inset 0 1px 0 rgba(255,255,255,.95);
  transition:transform .18s var(--ease);
}
.pkg-top{display:flex;justify-content:space-between;align-items:flex-start;gap:10px;margin-bottom:10px}
.pkg-name{font-size:15px;font-weight:800;color:var(--ink);letter-spacing:-.15px}
.pkg-chips{display:flex;flex-wrap:wrap;gap:6px;margin-top:6px}
.chip{
  display:inline-flex;align-items:center;gap:4px;
  background:rgba(15,23,42,.05);color:var(--ink2);
  border-radius:999px;padding:3px 9px;font-size:10.5px;font-weight:700;
}
.chip.spd{background:rgba(var(--accent-rgb),.10);color:var(--accent)}
.pkg-price{text-align:right;flex-shrink:0}
.pkg-price strong{font-size:21px;font-weight:900;color:var(--ink);letter-spacing:-.5px;line-height:1}
.pkg-price small{display:block;font-size:10px;color:var(--muted);font-weight:700;margin-top:3px}

/* Connected / Success View */
.succ{text-align:center;padding:8px 0}
.succ-ring{
  width:96px;height:96px;margin:12px auto 14px;position:relative;
  display:flex;align-items:center;justify-content:center;
}
.succ-ring svg{width:96px;height:96px;transform:rotate(-90deg)}
.succ-ring circle{fill:none;stroke-width:7}
.succ-ring .bg{stroke:rgba(var(--accent-rgb),.14)}
.succ-ring .fg{stroke:var(--accent);stroke-linecap:round;transition:stroke-dashoffset .9s linear}
.succ-num{position:absolute;font-size:26px;font-weight:900;color:var(--ink)}
.kv-grid{display:grid;grid-template-columns:1fr 1fr;gap:8px;margin:12px 0;text-align:left}
.kv{background:rgba(241,245,249,.8);border:1px solid var(--border);border-radius:14px;padding:10px 11px}
.kv small{display:block;font-size:10px;font-weight:700;color:var(--muted);text-transform:uppercase;letter-spacing:.3px}
.kv strong{display:block;font-size:12.5px;font-weight:800;word-break:break-all;margin-top:2px;color:var(--ink)}

/* Footer */
.foot{text-align:center;font-size:11px;color:var(--muted);padding:14px 8px 4px;line-height:1.6}
.foot a{color:var(--accent);font-weight:700;text-decoration:none}

/* Floating Support FAB */
.fab{
  position:fixed;right:16px;bottom:18px;z-index:35;
  width:50px;height:50px;border-radius:16px;
  background:linear-gradient(145deg,var(--accent),#0f172a);
  color:#fff;display:flex;align-items:center;justify-content:center;
  box-shadow:0 12px 24px -8px rgba(var(--accent-rgb),.55);
  text-decoration:none;transition:transform .18s var(--ease);
}
.fab:active{transform:scale(.92)}

/* Bottom-Sheet Modals */
.modal-bg{
  display:none;position:fixed;inset:0;z-index:60;
  background:rgba(15,23,42,.42);
  backdrop-filter:blur(6px);-webkit-backdrop-filter:blur(6px);
  align-items:flex-end;justify-content:center;padding:10px;
}
.modal-bg.open{display:flex;animation:fadeIn .2s var(--ease)}
@keyframes fadeIn{from{opacity:0}to{opacity:1}}
.modal{
  width:100%;max-width:460px;max-height:92vh;overflow:auto;
  background:rgba(255,255,255,.94);
  backdrop-filter:blur(24px);-webkit-backdrop-filter:blur(24px);
  border:1px solid #fff;border-radius:26px;padding:18px;
  box-shadow:0 24px 48px -16px rgba(15,23,42,.28);
  animation:slideUp .26s var(--ease);
}
@keyframes slideUp{from{transform:translateY(28px);opacity:.6}to{transform:translateY(0);opacity:1}}
.m-head{display:flex;justify-content:space-between;align-items:center;margin-bottom:14px}
.m-head h3{font-size:16px;font-weight:800}
.m-x{width:32px;height:32px;border-radius:50%;border:none;background:rgba(15,23,42,.07);color:var(--ink);font-size:18px;font-weight:700;cursor:pointer;display:flex;align-items:center;justify-content:center}
.fg{margin-bottom:11px}
.fg label{display:block;font-size:11.5px;font-weight:700;color:var(--ink2);margin-bottom:4px}
.fg input,.fg select{width:100%;border:1.5px solid rgba(15,23,42,.12);background:#fff;border-radius:12px;padding:11px 12px;font-size:13px;font-weight:600;outline:none}
.fg input:focus,.fg select:focus{border-color:var(--accent)}
.pm-grid{display:grid;grid-template-columns:repeat(4,1fr);gap:6px}
.pm{border:1.5px solid var(--border);background:#fff;border-radius:11px;padding:9px 4px;font-size:11.5px;font-weight:800;color:var(--ink2);cursor:pointer;transition:.18s}
.pm.sel{border-color:var(--accent);background:rgba(var(--accent-rgb),.10);color:var(--accent)}
.pay-strip{
  display:flex;align-items:center;justify-content:space-between;gap:10px;
  background:rgba(var(--accent-rgb),.08);border:1px solid rgba(var(--accent-rgb),.22);
  border-radius:14px;padding:11px 12px;margin-bottom:11px;
}
.pay-strip small{font-size:10.5px;font-weight:700;color:var(--ink2);display:block}
.pay-strip strong{font-size:16px;font-weight:900;color:var(--accent)}
.copy-b{border:none;background:#fff;color:var(--accent);border-radius:10px;padding:7px 12px;font-size:11px;font-weight:800;cursor:pointer;box-shadow:0 2px 6px rgba(0,0,0,.06)}
</style>
</head>
<body>

<div class="hdr-wrap">
  <header class="hdr">
    <div class="brand">
      <div class="monogram" id="logoMono">T</div>
      <div class="brand-info">
        <div class="brand-name" id="portalTitle">Tnayem48 WIFI ZONE</div>
        <div class="brand-state"><span class="dot"></span><span id="onlineLbl">হটস্পট প্রস্তুত</span></div>
      </div>
    </div>
    <button class="lang-btn" id="langBtn" onclick="toggleLang()" aria-label="Switch Language">
      <svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round" stroke-linejoin="round"><circle cx="12" cy="12" r="10"/><path d="M2 12h20M12 2a15.3 15.3 0 0 1 4 10 15.3 15.3 0 0 1-4 10 15.3 15.3 0 0 1-4-10 15.3 15.3 0 0 1 4-10z"/></svg>
      <span id="langTxt">EN</span>
    </button>
  </header>
</div>

<main class="wrap">
  <div class="ribbon">
    <div class="ribbon-ico">
      <svg width="14" height="14" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2.2" stroke-linecap="round" stroke-linejoin="round"><path d="M18 8A6 6 0 0 0 6 8c0 7-3 9-3 9h18s-3-2-3-9"/><path d="M13.73 21a2 2 0 0 1-3.46 0"/></svg>
    </div>
    <div class="ticker"><span id="tickerText">স্বাগতম! নিরবচ্ছিন্ন ইন্টারনেটের জন্য ভাউচার কোড ব্যবহার করুন অথবা অনলাইনে প্যাকেজ কিনুন।</span></div>
  </div>

  <!-- Main View -->
  <section id="loginView">
    <div class="hero">
      <div class="hero-body">
        <div class="hero-tag" id="heroTag">HIGH-SPEED WI-FI ZONE</div>
        <h1 id="heroTitle">বিকাশ বা নগদ পেমেন্ট করলেই সাথে সাথে ইন্টারনেট চালু</h1>
        <p id="heroSub">দ্রুতগতির ব্রডব্যান্ড সংযোগ, সহজ ভাউচার অ্যাক্টিভেশন ও ২৪/৭ সাপোর্ট।</p>
      </div>
      <div class="hero-badge">
        <small id="heroLbl">আনলিমিটেড</small>
        <strong id="heroPrice">৳150</strong>
        <span id="heroDur">মেয়াদ: ৩০ দিন</span>
      </div>
    </div>

    <div class="wl-banner" id="wlBanner">
      <svg width="18" height="18" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2.2" stroke-linecap="round" stroke-linejoin="round"><path d="M12 22s8-4 8-10V5l-8-3-8 3v7c0 6 8 10 8 10z"/><path d="m9 12 2 2 4-4"/></svg>
      <span id="wlText">Whitelisted device — bypass access active.</span>
    </div>

    <div class="exp-banner" id="expBanner">
      <svg width="18" height="18" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2.2" stroke-linecap="round" stroke-linejoin="round"><circle cx="12" cy="12" r="10"/><line x1="12" y1="8" x2="12" y2="12"/><line x1="12" y1="16" x2="12.01" y2="16"/></svg>
      <div><div id="expText"></div><span class="exp-code hidden" id="expCode"></span></div>
    </div>

    <div class="glass">
      <div class="card-title" id="vTitle">ভাউচার কোড দিন</div>
      <div class="card-sub" id="vSub">আপনার ভাউচার কোড লিখে ইন্টারনেট সংযোগ চালু করুন</div>
      <div class="v-row">
        <input class="v-input" id="vCode" placeholder="ভাউচার কোড লিখুন" autocomplete="off" onkeydown="if(event.key==='Enter')redeemVoucher()">
        <button class="btn btn-accent" id="vBtn" onclick="redeemVoucher()">সংযোগ</button>
      </div>
      <div class="msg" id="vMsg"></div>
    </div>

    <div class="trial" id="trialCard" onclick="startTrial()">
      <div class="trial-l">
        <div class="trial-ico">
          <svg width="20" height="20" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round" stroke-linejoin="round"><polygon points="13 2 3 14 12 14 11 22 21 10 12 10 13 2"/></svg>
        </div>
        <div>
          <h4 id="tTitle">১০ মিনিট ফ্রি ওয়াইফাই</h4>
          <p id="tSub">প্রতিদিন ১ বার বিনামূল্যে ব্যবহার করুন</p>
        </div>
      </div>
      <div class="trial-go">
        <svg width="16" height="16" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2.5" stroke-linecap="round" stroke-linejoin="round"><polyline points="9 18 15 12 9 6"/></svg>
      </div>
    </div>

    <div class="dock">
      <div class="dock-item" onclick="scrollPkgs()">
        <div class="dock-ico"><svg width="16" height="16" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round" stroke-linejoin="round"><circle cx="9" cy="21" r="1"/><circle cx="20" cy="21" r="1"/><path d="M1 1h4l2.68 13.39a2 2 0 0 0 2 1.61h9.72a2 2 0 0 0 2-1.61L23 6H6"/></svg></div>
        <span id="qBuy">প্যাকেজ</span>
      </div>
      <div class="dock-item" onclick="focusVoucher()">
        <div class="dock-ico"><svg width="16" height="16" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round" stroke-linejoin="round"><path d="M2 9a3 3 0 0 1 0 6v2a2 2 0 0 0 2 2h16a2 2 0 0 0 2-2v-2a3 3 0 0 1 0-6V7a2 2 0 0 0-2-2H4a2 2 0 0 0-2 2Z"/></svg></div>
        <span id="qVch">ভাউচার</span>
      </div>
      <div class="dock-item" onclick="openStatus()">
        <div class="dock-ico"><svg width="16" height="16" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round" stroke-linejoin="round"><path d="M5 12.55a11 11 0 0 1 14.08 0"/><path d="M1.42 9a16 16 0 0 1 21.16 0"/><path d="M8.53 16.11a6 6 0 0 1 6.95 0"/><line x1="12" y1="20" x2="12.01" y2="20"/></svg></div>
        <span id="qStat">স্ট্যাটাস</span>
      </div>
      <div class="dock-item" onclick="openContact()">
        <div class="dock-ico"><svg width="16" height="16" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round" stroke-linejoin="round"><path d="M22 16.92v3a2 2 0 0 1-2.18 2 19.79 19.79 0 0 1-8.63-3.07 19.5 19.5 0 0 1-6-6 19.79 19.79 0 0 1-3.07-8.67A2 2 0 0 1 4.11 2h3a2 2 0 0 1 2 1.72c.127.96.361 1.903.7 2.81a2 2 0 0 1-.45 2.11L8.09 9.91a16 16 0 0 0 6 6l1.27-1.27a2 2 0 0 1 2.11-.45c.907.339 1.85.573 2.81.7A2 2 0 0 1 22 16.92z"/></svg></div>
        <span id="qCont">সাপোর্ট</span>
      </div>
    </div>

    <div class="sec-head" id="pkgSection">
      <h2 id="pHead">ইন্টারনেট প্যাকেজসমূহ</h2>
      <span id="pHint">পছন্দের প্ল্যান বেছে নিন</span>
    </div>
    <div class="pkg-grid" id="pkgList"></div>
  </section>

  <!-- Connected / Success View -->
  <section id="successView" class="hidden">
    <div class="glass succ">
      <div class="card-title" style="color:var(--ok);font-size:17px" id="sTitle">সংযোগ সফলভাবে চালু হয়েছে!</div>
      <div class="card-sub" id="sSub">ইন্টারনেট গেটওয়ে প্রস্তুত হচ্ছে, অনুগ্রহ করে অপেক্ষা করুন।</div>
      <div class="succ-ring">
        <svg viewBox="0 0 100 100">
          <circle class="bg" cx="50" cy="50" r="42"/>
          <circle class="fg" id="ringFg" cx="50" cy="50" r="42" stroke-dasharray="264" stroke-dashoffset="0"/>
        </svg>
        <div class="succ-num" id="cTimer">15</div>
      </div>
      <div class="kv-grid">
        <div class="kv"><small id="lblCode">ভাউচার</small><strong id="sCode">-</strong></div>
        <div class="kv"><small id="lblPkg">প্যাকেজ</small><strong id="sPkg">-</strong></div>
        <div class="kv"><small id="lblRem">সময় বাকি</small><strong id="sRem">-</strong></div>
        <div class="kv"><small id="lblSpd">স্পিড</small><strong id="sSpd">-</strong></div>
      </div>
      <button class="btn btn-accent btn-full" style="margin-bottom:8px" id="btnClosePortal" onclick="closePortal()">ব্রাউজ শুরু করুন</button>
      <button class="btn btn-soft btn-full" id="btnBackLogin" onclick="showLogin()">পেছনে যান</button>
    </div>
  </section>

  <footer class="foot">
    <div id="footLine">Tnayem48 WIFI ZONE · Pania, Bagmara, Rajshahi</div>
    <div><a id="footLink" href="https://torikul.zone.id/" target="_blank">torikul.zone.id</a> · <span id="footPhone">01719470590</span></div>
  </footer>
</main>

<a class="fab" id="fabTg" href="https://t.me/Tnayem48" target="_blank" aria-label="Support">
  <svg width="22" height="22" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round" stroke-linejoin="round"><path d="M21 15a2 2 0 0 1-2 2H7l-4 4V5a2 2 0 0 1 2-2h14a2 2 0 0 1 2 2z"/></svg>
</a>

<!-- Order Modal -->
<div class="modal-bg" id="orderModal" onclick="if(event.target===this)closeModal('orderModal')">
  <div class="modal">
    <div class="m-head">
      <h3 id="oTitle">প্যাকেজ অর্ডার করুন</h3>
      <button class="m-x" onclick="closeModal('orderModal')">×</button>
    </div>
    <div class="fg">
      <label id="oPkgLbl">প্যাকেজ নির্বাচন করুন</label>
      <select id="oPkg" onchange="updatePayInfo()"></select>
    </div>
    <div class="fg">
      <label id="oPmLbl">পেমেন্ট মাধ্যম</label>
      <div class="pm-grid">
        <button class="pm sel" data-m="bKash" onclick="pickPM(this)">bKash</button>
        <button class="pm" data-m="Nagad" onclick="pickPM(this)">Nagad</button>
        <button class="pm" data-m="Rocket" onclick="pickPM(this)">Rocket</button>
        <button class="pm" data-m="Cash" onclick="pickPM(this)">Cash</button>
      </div>
    </div>
    <div class="pay-strip" id="payBox">
      <div>
        <small id="payLbl">bKash নম্বরে Send Money করুন:</small>
        <strong id="payNum">01719470590</strong>
      </div>
      <button class="copy-b" id="copyBtn" onclick="copyNum()">Copy</button>
    </div>
    <div class="fg"><label id="oPhLbl">আপনার মোবাইল নম্বর</label><input id="oPhone" placeholder="01XXXXXXXXX" inputmode="tel"></div>
    <div class="fg"><label id="oTrxLbl">Transaction ID (TrxID)</label><input id="oTrx" placeholder="E.G. BKA94X21P"></div>
    <button class="btn btn-accent btn-full" id="oSubBtn" onclick="submitOrder()">অর্ডার কনফার্ম করুন</button>
    <div class="msg" id="oMsg"></div>
  </div>
</div>

<!-- Device Status Modal -->
<div class="modal-bg" id="statusModal" onclick="if(event.target===this)closeModal('statusModal')">
  <div class="modal">
    <div class="m-head">
      <h3 id="stTitle">ডিভাইস স্ট্যাটাস</h3>
      <button class="m-x" onclick="closeModal('statusModal')">×</button>
    </div>
    <div class="kv-grid">
      <div class="kv"><small>Client IP</small><strong id="dIp">-</strong></div>
      <div class="kv"><small>MAC Address</small><strong id="dMac">-</strong></div>
      <div class="kv"><small>Mode</small><strong id="dMode">-</strong></div>
      <div class="kv"><small>WAN Uplink</small><strong id="dWan">-</strong></div>
      <div class="kv"><small>Access</small><strong id="dAuth">-</strong></div>
      <div class="kv"><small>Remaining</small><strong id="dRem">-</strong></div>
    </div>
    <button class="btn btn-soft btn-full" id="stCloseBtn" onclick="closeModal('statusModal')">বন্ধ করুন</button>
  </div>
</div>

<!-- Contact Modal -->
<div class="modal-bg" id="contactModal" onclick="if(event.target===this)closeModal('contactModal')">
  <div class="modal">
    <div class="m-head">
      <h3 id="ctTitle">সাপোর্ট ও যোগাযোগ</h3>
      <button class="m-x" onclick="closeModal('contactModal')">×</button>
    </div>
    <div class="kv-grid" style="grid-template-columns:1fr">
      <div class="kv"><small>Phone / bKash / Nagad / Rocket</small><strong id="cPhone">01719470590</strong></div>
      <div class="kv"><small>Email</small><strong id="cEmail">tnayem48@gmail.com</strong></div>
      <div class="kv"><small>Telegram</small><strong id="cTg">@Tnayem48</strong></div>
      <div class="kv"><small>Website</small><strong id="cWeb">torikul.zone.id</strong></div>
    </div>
    <button class="btn btn-soft btn-full" id="ctCloseBtn" onclick="closeModal('contactModal')">বন্ধ করুন</button>
  </div>
</div>

<script>
let DATA={packages:[],pay:{}};
let lang=localStorage.getItem('hs_lang')||'bn';
let selPM='bKash',timerId=null;
const $=id=>document.getElementById(id);
const esc=s=>String(s||'').replace(/[&<>"']/g,m=>({'&':'&amp;','<':'&lt;','>':'&gt;','"':'&quot;',"'":'&#39;'}[m]));

const I18N={
  bn:{
    next:'EN',online:'হটস্পট প্রস্তুত',
    vTitle:'ভাউচার কোড দিন',vSub:'আপনার ভাউচার কোড লিখে ইন্টারনেট সংযোগ চালু করুন',vPh:'ভাউচার কোড লিখুন',vBtn:'সংযোগ',
    qBuy:'প্যাকেজ',qVch:'ভাউচার',qStat:'স্ট্যাটাস',qCont:'সাপোর্ট',
    pHead:'ইন্টারনেট প্যাকেজসমূহ',pHint:'পছন্দের প্ল্যান বেছে নিন',buy:'প্যাকেজ কিনুন',
    sTitle:'সংযোগ সফলভাবে চালু হয়েছে!',sSub:'ইন্টারনেট গেটওয়ে প্রস্তুত হচ্ছে, অনুগ্রহ করে অপেক্ষা করুন।',
    sDone:'ইন্টারনেট চালু হয়েছে! এখন ব্রাউজ করতে পারেন।',
    lblCode:'ভাউচার',lblPkg:'প্যাকেজ',lblRem:'সময় বাকি',lblSpd:'স্পিড',
    btnClose:'ব্রাউজ শুরু করুন',btnBack:'পেছনে যান',
    oTitle:'প্যাকেজ অর্ডার করুন',oPkgLbl:'প্যাকেজ নির্বাচন করুন',oPmLbl:'পেমেন্ট মাধ্যম',
    oPhLbl:'আপনার মোবাইল নম্বর',oTrxLbl:'Transaction ID (TrxID)',oSubBtn:'অর্ডার কনফার্ম করুন',
    paySuffix:' নম্বরে Send Money করুন:',
    stTitle:'ডিভাইস স্ট্যাটাস',ctTitle:'সাপোর্ট ও যোগাযোগ',close:'বন্ধ করুন',
    tUnit:' মিনিট ফ্রি ওয়াইফাই',tSub1:'প্রতিদিন ',tSub2:' বার বিনামূল্যে ব্যবহার করুন',
    wlPre:'হোয়াইটলিস্টেড ডিভাইস (',wlPost:') — বাইপাস অ্যাক্সেস চালু আছে।',
    emptyCode:'ভাউচার কোড লিখুন',checking:'যাচাই করা হচ্ছে...',netErr:'নেটওয়ার্ক সমস্যা, আবার চেষ্টা করুন',
    ordErr:'মোবাইল নম্বর ও TrxID দিন',ordOk:'অর্ডার গৃহীত হয়েছে! অ্যাডমিন অ্যাপ্রুভ করলেই চালু হবে।'
  },
  en:{
    next:'বাংলা',online:'Hotspot Ready',
    vTitle:'Enter Voucher Code',vSub:'Redeem your voucher code to start browsing',vPh:'Enter voucher code',vBtn:'Connect',
    qBuy:'Plans',qVch:'Voucher',qStat:'Status',qCont:'Support',
    pHead:'Internet Packages',pHint:'Select a plan below',buy:'Buy Plan',
    sTitle:'Connected Successfully!',sSub:'Preparing your high-speed gateway, please wait.',
    sDone:'Internet is active! You can browse freely now.',
    lblCode:'Voucher',lblPkg:'Package',lblRem:'Remaining',lblSpd:'Speed',
    btnClose:'Start Browsing',btnBack:'Back to Login',
    oTitle:'Order a Package',oPkgLbl:'Select Package',oPmLbl:'Payment Method',
    oPhLbl:'Your Mobile Number',oTrxLbl:'Transaction ID (TrxID)',oSubBtn:'Confirm Order',
    paySuffix:' — Send Money to:',
    stTitle:'Device Status',ctTitle:'Support & Contact',close:'Close',
    tUnit:' Min Free Wi-Fi',tSub1:'Free trial available ',tSub2:'× per day',
    wlPre:'Whitelisted device (',wlPost:') — bypass access active.',
    emptyCode:'Please enter a voucher code',checking:'Verifying...',netErr:'Network error, please retry',
    ordErr:'Enter mobile number & TrxID',ordOk:'Order submitted! Access activates once approved.'
  }
};

function hexToRgb(h){
  h=String(h||'#0d9488').replace('#','');
  if(h.length===3)h=h.split('').map(c=>c+c).join('');
  const n=parseInt(h,16);
  if(isNaN(n))return '13,148,136';
  return ((n>>16)&255)+','+((n>>8)&255)+','+(n&255);
}

function toggleLang(){
  lang=(lang==='bn')?'en':'bn';
  localStorage.setItem('hs_lang',lang);
  applyUI();
}

function applyUI(){
  const d=I18N[lang], ui=DATA.ui||{};
  document.documentElement.lang=lang;
  $('langTxt').textContent=d.next;
  $('onlineLbl').textContent=(lang==='bn'?ui.onlineBn:ui.onlineEn)||d.online;
  $('vTitle').textContent=(lang==='bn'?ui.vTitleBn:ui.vTitleEn)||d.vTitle;
  $('vSub').textContent=(lang==='bn'?ui.vSubBn:ui.vSubEn)||d.vSub;
  $('vCode').placeholder=(lang==='bn'?ui.vPhBn:ui.vPhEn)||d.vPh;
  $('vBtn').textContent=(lang==='bn'?ui.vBtnBn:ui.vBtnEn)||d.vBtn;
  $('qBuy').textContent=d.qBuy;$('qVch').textContent=d.qVch;$('qStat').textContent=d.qStat;$('qCont').textContent=d.qCont;
  $('pHead').textContent=(lang==='bn'?ui.pHeadBn:ui.pHeadEn)||d.pHead;
  $('pHint').textContent=(lang==='bn'?ui.pHintBn:ui.pHintEn)||d.pHint;
  $('sTitle').textContent=d.sTitle;$('sSub').textContent=d.sSub;
  $('lblCode').textContent=d.lblCode;$('lblPkg').textContent=d.lblPkg;$('lblRem').textContent=d.lblRem;$('lblSpd').textContent=d.lblSpd;
  $('btnClosePortal').textContent=d.btnClose;$('btnBackLogin').textContent=d.btnBack;
  $('oTitle').textContent=d.oTitle;$('oPkgLbl').textContent=d.oPkgLbl;$('oPmLbl').textContent=d.oPmLbl;
  $('oPhLbl').textContent=d.oPhLbl;$('oTrxLbl').textContent=d.oTrxLbl;$('oSubBtn').textContent=d.oSubBtn;
  $('stTitle').textContent=d.stTitle;$('ctTitle').textContent=d.ctTitle;$('stCloseBtn').textContent=d.close;$('ctCloseBtn').textContent=d.close;

  // Dynamic texts from portal status API
  const title=DATA.title||'Tnayem48 WIFI ZONE';
  $('portalTitle').textContent=title;document.title=title;
  $('logoMono').textContent=(ui.logoMono && ui.logoMono.trim())?ui.logoMono.trim().slice(0,4):(title.trim()[0]||'T').toUpperCase();
  $('heroTag').textContent=ui.heroTag||'HIGH-SPEED WI-FI ZONE';
  $('heroTitle').textContent=(lang==='bn'?ui.heroTitleBn:ui.heroTitleEn)||title;
  $('heroSub').textContent=(lang==='bn'?ui.heroSubBn:ui.heroSubEn)||'';
  $('heroPrice').textContent=ui.heroPrice||'৳150';
  $('heroLbl').textContent=(lang==='bn'?ui.heroLblBn:ui.heroLblEn)||'UNLIMITED';
  $('heroDur').textContent=(lang==='bn'?ui.heroDurBn:ui.heroDurEn)||'30 Days';
  $('tickerText').textContent=(lang==='bn'?ui.tickerBn:ui.tickerEn)||title;
  $('footLine').textContent=ui.footerText||title;

  if(ui.accent){
    document.documentElement.style.setProperty('--accent',ui.accent);
    document.documentElement.style.setProperty('--accent-rgb',hexToRgb(ui.accent));
  }

  const p=DATA.pay||{};
  $('footPhone').textContent=p.phone||'01719470590';
  $('cPhone').textContent=p.phone||'01719470590';
  $('cEmail').textContent=p.email||'tnayem48@gmail.com';
  $('cTg').textContent='@'+(p.tg||'Tnayem48');
  $('fabTg').href='https://t.me/'+(p.tg||'Tnayem48');
  if(p.web){$('cWeb').textContent=p.web.replace(/^https?:\/\//,'').replace(/\/$/,'');$('footLink').textContent=$('cWeb').textContent;$('footLink').href=p.web}

  if(DATA.trialEnabled && DATA.trialMin>0 && DATA.trialDaily>0){
    $('trialCard').classList.remove('hidden');
    const tUnit=(lang==='bn'?ui.tTitleBn:ui.tTitleEn)||d.tUnit.trim();
    const tSubTpl=(lang==='bn'?ui.tSubBn:ui.tSubEn)||(d.tSub1+'{n}'+d.tSub2);
    $('tTitle').textContent=DATA.trialMin+' '+tUnit;
    $('tSub').textContent=tSubTpl.indexOf('{n}')>=0?tSubTpl.replace(/\{n\}/g,String(DATA.trialDaily)):tSubTpl;
  }else{
    $('trialCard').classList.add('hidden');
  }
  if(DATA.whitelisted){
    $('wlBanner').classList.add('show');
    $('wlText').textContent=d.wlPre+(DATA.deviceName||'VIP')+d.wlPost;
  }else{
    $('wlBanner').classList.remove('show');
  }
  if(!DATA.authorized && DATA.expired){
    const r=String(DATA.expiredReason||'').toUpperCase();
    let msg='';
    if(lang==='bn'){
      const lbl=(r==='TRIAL')?'ফ্রি ট্রায়াল':(r==='VOUCHER')?'ভাউচার':'সেশন';
      msg='আপনার '+lbl+'-এর মেয়াদ শেষ হয়েছে! ইন্টারনেট আবার চালু করতে নতুন ভাউচার কোড দিন অথবা নিচ থেকে প্যাকেজ কিনুন।';
    }else{
      const lbl=(r==='TRIAL')?'free trial':(r==='VOUCHER')?'voucher':'session';
      msg='Your '+lbl+' has expired! Enter a new voucher code or purchase a package below to reconnect.';
    }
    $('expText').textContent=msg;
    if(DATA.expiredCode){$('expCode').textContent=DATA.expiredCode;$('expCode').classList.remove('hidden')}
    else{$('expCode').classList.add('hidden')}
    $('expBanner').classList.add('show');
  }else{
    $('expBanner').classList.remove('show');
  }
  updatePayInfo();
  renderPkgs();
}

function fmtRem(sec){
  sec=Math.max(0,parseInt(sec||0));
  const d=Math.floor(sec/86400),h=Math.floor((sec%86400)/3600),m=Math.floor((sec%3600)/60),s=sec%60;
  if(d>0)return d+'d '+h+'h '+m+'m';
  return String(h).padStart(2,'0')+':'+String(m).padStart(2,'0')+':'+String(s).padStart(2,'0');
}

function loadStatus(){
  fetch('/api/portal/status').then(r=>r.json()).then(j=>{
    DATA=j;applyUI();
    if(j.authorized && !j.whitelisted){
      showSuccess(j.voucher||'ACTIVE',j.pkgName||'Active Plan',j.remSec||0,j.speed||'Unlimited');
    }
    const q=new URLSearchParams(location.search).get('code');
    if(q){$('vCode').value=q.toUpperCase()}
  }).catch(()=>applyUI());
}

function renderPkgs(){
  const d=I18N[lang], list=$('pkgList'), sel=$('oPkg');
  list.innerHTML=''; sel.innerHTML='';
  const pkgs=(DATA.packages||[]).filter(p=>p.visible!==false);
  pkgs.forEach((p,i)=>{
    const dur=((p.days?p.days+(lang==='bn'?' দিন ':'d '):'')+(p.hours?p.hours+(lang==='bn'?' ঘন্টা ':'h '):'')+(p.mins?p.mins+(lang==='bn'?' মিনিট':'m'):'')).trim()||(lang==='bn'?'১ দিন':'1d');
    const spd=(DATA.showSpeed!==false && p.speed)?'<span class="chip spd">'+esc(p.speed)+'</span>':'';
    const card=document.createElement('div');
    card.className='pkg';
    const buyTxt=(lang==='bn'?(DATA.ui&&DATA.ui.pBuyBn):(DATA.ui&&DATA.ui.pBuyEn))||d.buy;
    card.innerHTML='<div class="pkg-top"><div><div class="pkg-name">'+esc(p.name)+'</div><div class="pkg-chips"><span class="chip">'+esc(dur)+'</span><span class="chip">'+(p.devices||1)+(lang==='bn'?' ডিভাইস':' Device')+'</span>'+spd+'</div></div><div class="pkg-price"><strong>৳'+p.price+'</strong><small>/'+esc(dur)+'</small></div></div><button class="btn btn-accent btn-full" onclick="openOrder('+i+')">'+esc(buyTxt)+'</button>';
    list.appendChild(card);
    const opt=document.createElement('option');
    opt.value=p.id;opt.textContent=p.name+' — ৳'+p.price+' ('+dur+')';
    sel.appendChild(opt);
  });
}

function scrollPkgs(){$('pkgSection').scrollIntoView({behavior:'smooth'})}
function focusVoucher(){$('vCode').focus();$('vCode').scrollIntoView({behavior:'smooth',block:'center'})}
function setMsg(id,t,c){const e=$(id);e.textContent=t;e.className='msg '+(c||'')}

function redeemVoucher(){
  const d=I18N[lang], code=$('vCode').value.trim().toUpperCase();
  if(!code){setMsg('vMsg',d.emptyCode,'err');return}
  setMsg('vMsg',d.checking,'');
  fetch('/api/portal/redeem',{method:'POST',headers:{'Content-Type':'application/json'},body:JSON.stringify({code})})
  .then(r=>r.json()).then(j=>{
    if(j.ok)showSuccess(j.code,j.pkg||'Voucher',j.remSec,j.speed||'Unlimited');
    else setMsg('vMsg',j.msg||'Invalid voucher','err');
  }).catch(()=>setMsg('vMsg',d.netErr,'err'));
}

function startTrial(){
  const d=I18N[lang];
  fetch('/api/portal/trial',{method:'POST'}).then(r=>r.json()).then(j=>{
    if(j.ok)showSuccess(j.code,j.pkg||'Free Trial',j.remSec,'Unlimited');
    else{setMsg('vMsg',j.msg||'Trial unavailable','err');focusVoucher()}
  }).catch(()=>setMsg('vMsg',d.netErr,'err'));
}

function showSuccess(code,pkg,rem,spd){
  const d=I18N[lang];
  $('loginView').classList.add('hidden');$('successView').classList.remove('hidden');
  $('sCode').textContent=code;$('sPkg').textContent=pkg;$('sRem').textContent=fmtRem(rem);$('sSpd').textContent=spd||'Unlimited';
  let c=15, total=15;const fg=$('ringFg');
  $('cTimer').textContent=c;fg.style.strokeDashoffset='0';
  if(timerId)clearInterval(timerId);
  timerId=setInterval(()=>{
    c--;
    fg.style.strokeDashoffset=String(264*(1-Math.max(0,c)/total));
    if(c<=0){clearInterval(timerId);$('cTimer').textContent='✓';$('sSub').textContent=d.sDone}
    else $('cTimer').textContent=c;
  },1000);
}
function showLogin(){if(timerId)clearInterval(timerId);$('successView').classList.add('hidden');$('loginView').classList.remove('hidden')}
function closePortal(){const u=(DATA.redirectUrl||'').trim()||'https://torikul.zone.id/';location.href=u;}

function openOrder(idx){
  const pkgs=(DATA.packages||[]).filter(p=>p.visible!==false);
  if(pkgs[idx])$('oPkg').value=pkgs[idx].id;
  updatePayInfo();$('oMsg').textContent='';$('orderModal').classList.add('open');
}
function pickPM(el){document.querySelectorAll('.pm').forEach(b=>b.classList.remove('sel'));el.classList.add('sel');selPM=el.dataset.m;updatePayInfo()}
function updatePayInfo(){
  const d=I18N[lang], p=DATA.pay||{};
  if(selPM==='Cash'){$('payBox').classList.add('hidden');return}
  $('payBox').classList.remove('hidden');
  const num=selPM==='Nagad'?(p.nagad||p.phone):selPM==='Rocket'?(p.rocket||p.phone):(p.bkash||p.phone);
  $('payLbl').textContent=selPM+d.paySuffix;
  $('payNum').textContent=num||'01719470590';
}
function copyNum(){
  const t=$('payNum').textContent;
  if(navigator.clipboard)navigator.clipboard.writeText(t).catch(()=>{});
  $('copyBtn').textContent='Copied!';
  setTimeout(()=>$('copyBtn').textContent='Copy',1400);
}
function submitOrder(){
  const d=I18N[lang], pkgId=$('oPkg').value, phone=$('oPhone').value.trim(), trx=$('oTrx').value.trim();
  if(!phone||(!trx && selPM!=='Cash')){setMsg('oMsg',d.ordErr,'err');return}
  fetch('/api/portal/order',{method:'POST',headers:{'Content-Type':'application/json'},body:JSON.stringify({pkgId,method:selPM,phone,trx})})
  .then(r=>r.json()).then(j=>{
    if(j.ok){setMsg('oMsg',d.ordOk,'ok');$('oTrx').value='';setTimeout(()=>closeModal('orderModal'),2400)}
    else setMsg('oMsg',j.msg||d.netErr,'err');
  }).catch(()=>setMsg('oMsg',d.netErr,'err'));
}
function openStatus(){
  fetch('/api/portal/device').then(r=>r.json()).then(j=>{
    $('dIp').textContent=j.ip||'-';$('dMac').textContent=j.mac||'-';
    $('dMode').textContent=j.mode||'strict-lan';$('dWan').textContent=j.wan?'Connected':'Disconnected';
    $('dAuth').textContent=j.auth?'Allowed':'Locked';$('dRem').textContent=j.remSec?fmtRem(j.remSec):'-';
    $('statusModal').classList.add('open');
  }).catch(()=>$('statusModal').classList.add('open'));
}
function openContact(){$('contactModal').classList.add('open')}
function closeModal(id){$(id).classList.remove('open')}
loadStatus();
</script>
</body>
</html>)rawliteral";
