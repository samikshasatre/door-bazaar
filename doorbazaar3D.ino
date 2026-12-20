#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

#define LCD_ADDR 0x27
const char* AP_SSID = "DoorBazar";
const char* AP_PASS = "12345678";

LiquidCrystal_I2C lcd(LCD_ADDR, 16, 2);
ESP8266WebServer server(80);

String currentDay = "Mon";
String studentName = "";
String schoolName = "";
String parentPhone = "";
int packedCount = 0, totalCount = 0;
String missingItems[16];
int missingCount = 0;
unsigned long callId = 0;
String callType = "";
String lastAlertSignature = "";
unsigned long callBannerUntil = 0;
bool wasCalling = false;
int scrollIndex = 0;
unsigned long lastScroll = 0;

const char WEBSITE_HTML[] PROGMEM = R"DBWEBSITE(<!doctype html>
<html lang="en">
<head>
<meta charset="utf-8">
<meta name="viewport" content="width=device-width,initial-scale=1,viewport-fit=cover">
<meta name="theme-color" content="#3157d5">
<link rel="icon" type="image/svg+xml" href="data:image/svg+xml,%3Csvg xmlns='http://www.w3.org/2000/svg' viewBox='0 0 64 64'%3E%3Crect width='64' height='64' rx='18' fill='%233157d5'/%3E%3Ccircle cx='23' cy='31' r='6' fill='%237ff3ff'/%3E%3Ccircle cx='41' cy='31' r='6' fill='%237ff3ff'/%3E%3Cpath d='M22 43q10 8 20 0' stroke='%23fff' stroke-width='4' fill='none' stroke-linecap='round'/%3E%3C/svg%3E">
<title>Door Bazaar — Buzzy Smart Bag</title>
<style>
:root{
  --blue:#3157d5;--blue-d:#1e3694;--blue-l:#5c7cfa;--blue2:#eaf0ff;
  --sky:#38bdf8;--ink:#172033;--muted:#647084;--bg:#f2f5fc;--card:#fff;
  --line:#e3e8f2;--green:#16a34a;--green-bg:#ecfdf3;--amber:#d97706;--amber-bg:#fff8e6;
  --rose:#e11d48;--purple:#7c3aed;--shadow:0 10px 28px rgba(28,46,102,.09);
}
*{box-sizing:border-box;-webkit-tap-highlight-color:transparent}
body{margin:0;background:radial-gradient(circle at top right,#e0ecff 0%,#f2f5fc 46%,#f8f5ff 100%);color:var(--ink);font:15px/1.45 system-ui,-apple-system,BlinkMacSystemFont,"Segoe UI",sans-serif;padding-bottom:92px;min-height:100vh}
button,input,select,textarea{font:inherit}
button{cursor:pointer}
.hide{display:none!important}
.top{background:linear-gradient(135deg,#1d338a 0%,#355ce0 58%,#6658f5 100%);color:#fff;padding:18px 18px 24px;border-radius:0 0 28px 28px;box-shadow:0 10px 28px rgba(35,61,156,.22)}
.toprow{display:flex;align-items:center;justify-content:space-between;max-width:720px;margin:auto;gap:10px}
.brand{font-size:12px;letter-spacing:1.4px;font-weight:900}
.tagline{font-size:10px;letter-spacing:1.5px;font-weight:700;color:#d6e2ff;margin-top:2px}
.top-right{display:flex;align-items:center;gap:8px}
.voice-pill{border:1px solid rgba(255,255,255,.35);background:rgba(255,255,255,.15);color:#fff;border-radius:99px;padding:6px 10px;font-size:11px;font-weight:700}
.avatar{height:40px;width:40px;border-radius:50%;background:linear-gradient(135deg,#ffd166,#ff7a59);color:#172033;display:grid;place-items:center;font-weight:900;font-size:17px;border:2px solid rgba(255,255,255,.7);flex:none}
.hero-greeting{max-width:720px;margin:14px auto 0}
.hero-greeting h1{font-size:23px;margin:0 0 2px}
.hero-greeting p{margin:0;color:#e0e8ff;font-size:13px}
.parent-banner{max-width:720px;margin:12px auto 0;background:rgba(255,255,255,.18);border:1px solid rgba(255,255,255,.38);padding:9px 12px;border-radius:12px;font-size:12px;display:flex;align-items:center;justify-content:space-between;gap:8px;flex-wrap:wrap}
.wrap{max-width:720px;margin:auto;padding:0 14px}
.card{background:var(--card);border:1px solid var(--line);border-radius:20px;padding:16px;margin:13px 0;box-shadow:var(--shadow)}
.card h3{font-size:16px;margin:0 0 4px}
.muted{color:var(--muted);font-size:13px}
.panel.hidden{display:none}

/* Buzzy Hero Stage */
.buzzy-card{background:linear-gradient(160deg,#eef4ff 0%,#f7f2ff 55%,#ecfeff 100%);border:1.5px solid #d7e3ff;overflow:hidden;position:relative}
.buzzy-top-bar{display:flex;justify-content:space-between;align-items:center;gap:8px;flex-wrap:wrap;margin-bottom:8px}
.status-badge{font-size:11px;font-weight:800;padding:4px 10px;border-radius:99px;background:#e2e8f0;color:#334155}
.status-badge.ok{background:var(--green-bg);color:#15803d;border:1px solid #bbf7d0}
.status-badge.warn{background:var(--amber-bg);color:#92400e;border:1px solid #fde68a}
.buzzy-hero-grid{display:grid;grid-template-columns:150px 1fr;gap:12px;align-items:center}
@media(max-width:480px){.buzzy-hero-grid{grid-template-columns:1fr;text-align:center}.buzzy-bubble::before{display:none}}
.buzzy-stage{display:grid;place-items:center;min-height:165px;perspective:700px;position:relative;cursor:pointer;user-select:none}
.buzzy-bubble{background:#fff;border:1.5px solid #d6e0fb;border-radius:18px;padding:12px 14px;position:relative;box-shadow:0 8px 20px rgba(49,87,213,.08);text-align:left}
.buzzy-bubble::before{content:"";position:absolute;left:-9px;top:30px;width:15px;height:15px;background:#fff;border-left:1.5px solid #d6e0fb;border-bottom:1.5px solid #d6e0fb;transform:rotate(45deg)}
.buzzy-bubble-head{display:flex;justify-content:space-between;align-items:center;font-size:11px;font-weight:800;color:var(--blue);text-transform:uppercase;letter-spacing:.7px;margin-bottom:4px}
.buzzy-msg{font-size:14px;font-weight:650;color:var(--ink);min-height:38px}
.buzzy-msg-hi{font-size:12px;color:var(--muted);margin-top:4px}
.buzzy-actions{display:flex;flex-wrap:wrap;gap:6px;margin-top:11px}
.mini-btn{border:0;border-radius:11px;padding:7px 10px;font-size:12px;font-weight:750;background:#fff;color:#273a8a;border:1px solid #d6e0fb;transition:transform .12s}
.mini-btn:active{transform:scale(.95)}
.mini-btn.blue{background:var(--blue);color:#fff;border-color:var(--blue)}
.mini-btn.green{background:var(--green);color:#fff;border-color:var(--green)}
.mini-btn.amber{background:#f59e0b;color:#fff;border-color:#f59e0b}
.mini-btn.purple{background:var(--purple);color:#fff;border-color:var(--purple)}
.mini-btn.rose{background:var(--rose);color:#fff;border-color:var(--rose)}
.mini-btn.active{outline:2px solid var(--blue);background:#dbe6ff}
.mood-strip{display:flex;flex-wrap:wrap;gap:6px;margin-top:10px;padding-top:10px;border-top:1px dashed #cdd9f8;align-items:center}
.mood-label{font-size:11px;font-weight:800;color:var(--muted);margin-right:2px}
.toggle-pill{margin-left:auto;font-size:11px;font-weight:800;padding:5px 10px;border-radius:99px;border:1px solid #cbd5e1;background:#fff;color:#475569}
.toggle-pill.on{background:#dcfce7;border-color:#86efac;color:#166534}

/* 3D CSS Buzzy Mascot */
.buzzy-wrap{position:relative;width:128px;height:146px;display:flex;align-items:center;justify-content:center;transform-style:preserve-3d;transition:transform .25s}
.buzzy-wrap.lg{transform:scale(1.42);margin:36px auto}
.buzzy-wrap.xl{transform:scale(1.55);margin:42px auto}
.buzzy-shadow{position:absolute;bottom:3px;width:82px;height:16px;border-radius:50%;background:radial-gradient(ellipse,rgba(23,32,51,.28),transparent 72%);animation:bzShadow 2.4s ease-in-out infinite}
.buzzy-rig{position:relative;width:104px;height:122px;transform-style:preserve-3d;animation:bzFloat 2.4s ease-in-out infinite}
.bz-pack{position:absolute;top:28px;left:2px;width:100px;height:66px;border-radius:28px;background:linear-gradient(145deg,#fbbf24,#d97706);box-shadow:inset 0 -8px 12px rgba(120,53,15,.35),0 6px 14px rgba(0,0,0,.15);z-index:0}
.bz-antenna{position:absolute;top:2px;left:49px;width:6px;height:20px;background:linear-gradient(#cbd5e1,#64748b);border-radius:6px;transform-origin:bottom center;z-index:2;animation:bzAnt 2.2s ease-in-out infinite}
.bz-orb{position:absolute;top:-11px;left:-6px;width:18px;height:18px;border-radius:50%;background:radial-gradient(circle at 30% 30%,#fff 0%,#38bdf8 40%,#2563eb 100%);box-shadow:0 0 12px #38bdf8}
.bz-ear{position:absolute;top:40px;width:18px;height:32px;border-radius:12px;background:linear-gradient(160deg,#38bdf8,#1d4ed8);box-shadow:inset 2px 2px 5px rgba(255,255,255,.45),0 4px 8px rgba(0,0,0,.2);z-index:1}
.bz-ear.l{left:0}.bz-ear.r{right:0}
.bz-body{position:absolute;top:20px;left:10px;width:84px;height:82px;border-radius:36px 36px 32px 32px;background:radial-gradient(circle at 28% 22%,#7d9bff 0%,#355ce0 48%,#1c3088 100%);box-shadow:inset 0 8px 14px rgba(255,255,255,.42),inset 0 -10px 16px rgba(12,20,58,.45),0 12px 22px rgba(28,48,136,.32);z-index:3}
.bz-gloss{position:absolute;top:8px;left:16px;width:36px;height:13px;border-radius:99px;background:linear-gradient(90deg,rgba(255,255,255,.55),rgba(255,255,255,.05));transform:rotate(-10deg)}
.bz-visor{position:absolute;top:17px;left:9px;width:66px;height:40px;border-radius:20px;background:linear-gradient(165deg,#172554 0%,#0b1120 100%);box-shadow:inset 0 3px 10px rgba(0,0,0,.85),0 1px 0 rgba(255,255,255,.35);overflow:hidden}
.bz-brows{position:absolute;top:6px;left:11px;width:44px;display:flex;justify-content:space-between}
.bz-brow{width:13px;height:3.5px;border-radius:4px;background:#7dd3fc;transition:transform .2s}
.bz-eyes{position:absolute;top:13px;left:10px;width:46px;display:flex;justify-content:space-between;align-items:center}
.bz-eye{width:14px;height:15px;border-radius:50%;background:#e0f2fe;box-shadow:0 0 8px #38bdf8;position:relative;overflow:hidden;animation:bzBlink 4.2s infinite;transition:all .2s}
.bz-pupil{width:7px;height:7px;border-radius:50%;background:#0f172a;position:absolute;top:4px;left:4px;transition:transform .2s}
.bz-pupil::after{content:"";position:absolute;top:1px;left:1px;width:2.5px;height:2.5px;border-radius:50%;background:#fff}
.bz-cheek{position:absolute;top:24px;width:10px;height:5px;border-radius:50%;background:#fb7185;opacity:.85;filter:blur(.3px)}
.bz-cheek.l{left:6px}.bz-cheek.r{right:6px}
.bz-mouth{position:absolute;bottom:5px;left:22px;width:22px;height:8px;border:3px solid #7ff3ff;border-top:0;border-radius:0 0 14px 14px;transition:all .18s}
.bz-tear{position:absolute;top:24px;right:12px;width:5px;height:8px;border-radius:50% 50% 50% 0;background:#38bdf8;transform:rotate(-45deg);opacity:0}
.bz-pocket{position:absolute;bottom:6px;left:21px;width:42px;height:16px;border-radius:8px;background:linear-gradient(#2645b0,#1b317f);border:1.5px solid rgba(255,255,255,.25);display:flex;align-items:center;justify-content:center;gap:4px}
.bz-dot{width:7px;height:7px;border-radius:50%;background:#22c55e;box-shadow:0 0 7px #22c55e}
.bz-dot.warn{background:#fbbf24;box-shadow:0 0 7px #fbbf24}
.bz-zip{width:16px;height:3px;border-radius:3px;background:#cbd5e1;opacity:.8}
.bz-arm{position:absolute;top:60px;width:16px;height:34px;border-radius:10px;background:linear-gradient(155deg,#60a5fa,#2563eb);box-shadow:inset 2px 2px 4px rgba(255,255,255,.4),0 4px 8px rgba(0,0,0,.22);transform-origin:top center;z-index:2}
.bz-arm.l{left:0;transform:rotate(24deg)}.bz-arm.r{right:0;transform:rotate(-24deg)}
.bz-hand{position:absolute;bottom:-5px;left:-1px;width:18px;height:13px;border-radius:50%;background:linear-gradient(#fde047,#f59e0b)}
.bz-foot{position:absolute;bottom:10px;width:24px;height:15px;border-radius:12px 12px 8px 8px;background:linear-gradient(#f8fafc,#94a3b8);border-bottom:4px solid #ef4444;box-shadow:0 4px 8px rgba(0,0,0,.2);z-index:2}
.bz-foot.l{left:24px}.bz-foot.r{right:24px}
.bz-fx{position:absolute;pointer-events:none;font-size:16px;font-weight:900;opacity:0;z-index:6}
.bz-fx.n1{top:6px;left:2px;color:#ec4899}.bz-fx.n2{top:12px;right:0;color:#f59e0b}.bz-fx.wave{top:26px;right:-14px;color:#0ea5e9;font-size:18px}

/* Emotions & Motion States */
.mood-happy .bz-orb{background:radial-gradient(circle at 30% 30%,#fff,#4ade80 45%,#16a34a 100%);box-shadow:0 0 14px #4ade80}
.mood-happy .bz-mouth{height:10px;background:#7ff3ff30;border-width:3px}
.mood-happy .bz-arm.r{animation:bzWave .9s ease-in-out infinite}

.mood-sad .buzzy-rig{animation:bzSad 2.6s ease-in-out infinite}
.mood-sad .bz-orb{background:radial-gradient(circle at 30% 30%,#e2e8f0,#64748b 50%,#334155 100%);box-shadow:0 0 8px #94a3b8}
.mood-sad .bz-brow.l{transform:rotate(-20deg) translateY(2px)}
.mood-sad .bz-brow.r{transform:rotate(20deg) translateY(2px)}
.mood-sad .bz-eye{height:11px;border-radius:50% 50% 42% 42%}
.mood-sad .bz-mouth{border-top:3px solid #7ff3ff;border-bottom:0;border-radius:14px 14px 0 0;height:7px;bottom:4px}
.mood-sad .bz-arm.l{transform:rotate(8deg)}.mood-sad .bz-arm.r{transform:rotate(-8deg)}
.mood-sad .bz-tear{animation:bzTear 1.8s ease-in infinite}

.mood-dancing .buzzy-rig{animation:bzDance .52s ease-in-out infinite}
.mood-dancing .bz-orb{animation:bzDisco .6s linear infinite}
.mood-dancing .bz-eye{height:9px;border-radius:12px 12px 2px 2px;background:#7ff3ff;animation:none}
.mood-dancing .bz-pupil{opacity:0}
.mood-dancing .bz-mouth{width:26px;left:20px;height:12px;background:#fb7185;border:2px solid #fff;border-radius:4px 4px 14px 14px}
.mood-dancing .bz-arm.l{animation:bzArmDanceL .52s ease-in-out infinite}
.mood-dancing .bz-arm.r{animation:bzArmDanceR .52s ease-in-out infinite}
.mood-dancing .bz-foot.l{animation:bzKick .52s ease-in-out infinite}
.mood-dancing .bz-foot.r{animation:bzKick .52s ease-in-out infinite reverse}
.mood-dancing .bz-fx.n1{animation:bzNote 1.1s ease-out infinite}
.mood-dancing .bz-fx.n2{animation:bzNote 1.1s ease-out .4s infinite}

.mood-rolling .buzzy-rig{animation:bzRoll 1.05s cubic-bezier(.45,.05,.55,.95) infinite}
.mood-rolling .bz-eye{background:#fef08a;animation:none}
.mood-rolling .bz-pupil{width:9px;height:9px;border:2px dashed #0f172a;background:transparent;animation:bzSpin .7s linear infinite}
.mood-rolling .bz-mouth{width:14px;left:26px;height:12px;border:3px solid #7ff3ff;border-radius:50%}
.mood-rolling .bz-fx.n1{content:"★";opacity:1;animation:bzNote .9s ease-out infinite}

.mood-gossip .buzzy-rig{animation:bzGossip 1.5s ease-in-out infinite}
.mood-gossip .bz-brow.l{transform:translateY(-3px) rotate(-8deg)}
.mood-gossip .bz-brow.r{transform:translateY(1px) rotate(6deg)}
.mood-gossip .bz-pupil{transform:translateX(3px)}
.mood-gossip .bz-arm.l{transform:rotate(-118deg) translate(-4px,-4px)}
.mood-gossip .bz-mouth{width:11px;left:28px;height:9px;border:2.5px solid #fde047;border-radius:50%;animation:bzTalk .42s ease-in-out infinite}
.mood-gossip .bz-fx.n2{opacity:1;animation:bzNote 1.4s ease-out infinite}

.mood-talking .bz-mouth,.is-speaking .bz-mouth{width:20px;left:23px;height:11px;border:2px solid #7ff3ff;background:#0ea5e955;border-radius:6px 6px 12px 12px;animation:bzTalk .22s ease-in-out infinite alternate}
.mood-talking .bz-fx.wave,.is-speaking .bz-fx.wave{opacity:1;animation:bzWaveFx .7s ease-in-out infinite}
.is-speaking .bz-arm.r{animation:bzWave .7s ease-in-out infinite}

@keyframes bzFloat{0%,100%{transform:translateY(0) rotateY(-5deg)}50%{transform:translateY(-8px) rotateY(5deg)}}
@keyframes bzShadow{0%,100%{transform:scaleX(1);opacity:.8}50%{transform:scaleX(.84);opacity:.5}}
@keyframes bzAnt{0%,100%{transform:rotate(-6deg)}50%{transform:rotate(7deg)}}
@keyframes bzBlink{0%,92%,100%{transform:scaleY(1)}95%{transform:scaleY(.12)}}
@keyframes bzWave{0%,100%{transform:rotate(-28deg)}50%{transform:rotate(-128deg)}}
@keyframes bzSad{0%,100%{transform:translateY(4px) rotate(-3deg)}50%{transform:translateY(7px) rotate(3deg)}}
@keyframes bzTear{0%{opacity:0;transform:translateY(0) rotate(-45deg)}30%{opacity:1}100%{opacity:0;transform:translateY(18px) rotate(-45deg)}}
@keyframes bzDance{0%,100%{transform:translateY(0) rotate(-9deg) scale(1.03)}25%{transform:translateY(-14px) rotate(0deg)}50%{transform:translateY(0) rotate(9deg) scale(1.04)}75%{transform:translateY(-14px) rotate(0deg)}}
@keyframes bzArmDanceL{0%,100%{transform:rotate(145deg)}50%{transform:rotate(45deg)}}
@keyframes bzArmDanceR{0%,100%{transform:rotate(-45deg)}50%{transform:rotate(-145deg)}}
@keyframes bzKick{0%,100%{transform:translateY(0) rotate(-8deg)}50%{transform:translateY(-7px) rotate(12deg)}}
@keyframes bzDisco{0%{background:#f43f5e;box-shadow:0 0 16px #f43f5e}33%{background:#facc15;box-shadow:0 0 16px #facc15}66%{background:#38bdf8;box-shadow:0 0 16px #38bdf8}100%{background:#4ade80;box-shadow:0 0 16px #4ade80}}
@keyframes bzRoll{0%{transform:translateX(-18px) rotate(0deg)}50%{transform:translateX(18px) rotate(180deg) translateY(-14px)}100%{transform:translateX(-18px) rotate(360deg)}}
@keyframes bzSpin{to{transform:rotate(360deg)}}
@keyframes bzGossip{0%,100%{transform:rotate(-5deg) translateX(-4px)}50%{transform:rotate(7deg) translateX(4px) translateY(-4px)}}
@keyframes bzTalk{0%{transform:scaleY(.45)}100%{transform:scaleY(1.18)}}
@keyframes bzNote{0%{opacity:0;transform:translateY(8px) scale(.7)}30%{opacity:1}100%{opacity:0;transform:translateY(-26px) scale(1.2)}}
@keyframes bzWaveFx{0%,100%{opacity:.3;transform:scale(.85)}50%{opacity:1;transform:scale(1.15)}}

/* Checklist, LCD, Forms */
.datebar{display:flex;align-items:center;justify-content:space-between;margin:14px 0 6px;gap:8px}
.datebar h2{font-size:17px;margin:0}
.datebar input{max-width:152px;border:1.5px solid #d5dcee;border-radius:11px;padding:7px 9px;background:#fff;color:var(--ink)}
.subjectchips{display:flex;gap:7px;flex-wrap:wrap;margin-top:10px}
.chip{background:var(--blue2);color:#2946ae;border-radius:30px;padding:5px 11px;font-size:12px;font-weight:750}
.chip.miss{background:#fff1f2;color:#be123c;border:1px solid #fecdd3}
.progresshead{display:flex;justify-content:space-between;align-items:center;margin:13px 0 7px}
.percent{color:var(--green);font-weight:900}
.bar{height:11px;border-radius:20px;background:#eaedf5;overflow:hidden}
.bar span{display:block;height:100%;background:linear-gradient(90deg,#16a34a,#22c55e,#38bdf8);border-radius:20px;width:0;transition:width .25s}
.checkrow{display:flex;align-items:center;gap:12px;padding:12px 6px;border-bottom:1px solid var(--line);border-radius:10px;transition:background .15s}
.checkrow:last-child{border-bottom:0}
.checkrow input{width:22px;height:22px;accent-color:var(--green);flex:none}
.checkrow label{flex:1;font-weight:650;cursor:pointer}
.checkrow.done{background:#f4fbf6}
.checkrow.done label{text-decoration:line-through;color:#8a94a6}
.btn{border:0;border-radius:12px;padding:11px 15px;font-weight:750}
.primary{background:linear-gradient(135deg,#2744b5,#4f6df5);color:#fff}
.secondary{background:var(--blue2);color:#2946ae}
.ghost{background:#f1f3f8;color:#39445a}
.btnrow{display:flex;gap:8px;flex-wrap:wrap;margin-top:12px}

.lcd-bezel{background:linear-gradient(160deg,#1e293b,#0f172a);padding:12px 14px;border-radius:16px;border:3px solid #334155;box-shadow:inset 0 2px 6px rgba(0,0,0,.6);margin-top:10px;position:relative}
.lcd-label{font-size:9px;letter-spacing:1.4px;color:#94a3b8;font-weight:800;margin-bottom:6px;display:flex;justify-content:space-between}
.lcd-screen{background:linear-gradient(180deg,#89b82a 0%,#78a621 100%);color:#132404;border:3px solid #0b1202;border-radius:6px;padding:10px 12px;font:700 18px/1.35 "Courier New",ui-monospace,monospace;letter-spacing:1.4px;text-shadow:0 1px 0 rgba(255,255,255,.22);overflow:hidden;white-space:pre;text-align:center}
.notice{background:var(--amber-bg);border:1px solid #f2d58d;border-radius:14px;padding:12px 14px;color:#78350f;font-size:12px;margin:12px 0;line-height:1.5}
.field{display:grid;gap:6px;margin:12px 0}
.field label{font-size:13px;font-weight:750}
.field input,.field textarea{width:100%;padding:12px;border:1.5px solid #d5dcee;border-radius:12px;background:#fff;color:var(--ink)}
.field input:focus,.field textarea:focus{outline:none;border-color:var(--blue);box-shadow:0 0 0 3px #dbe6ff}
.days{display:flex;gap:6px;overflow:auto;padding:2px 0 8px}
.daybtn{border:1px solid var(--line);background:#fff;border-radius:10px;padding:9px 13px;white-space:nowrap;color:var(--muted);font-weight:700}
.daybtn.active{background:var(--blue2);color:#2946ae;border-color:#93b0ff;font-weight:900}
.rowinput{display:grid;grid-template-columns:1fr auto;gap:8px;align-items:end;margin:9px 0}
.remove{border:0;background:#fff0ed;color:#be123c;border-radius:10px;padding:11px 13px;font-weight:800}
.empty{text-align:center;padding:20px;color:var(--muted);font-size:13px}
.uploadbox{border:1.5px dashed #a9bceb;border-radius:13px;padding:14px;background:#f7faff}
.pass-card{background:linear-gradient(135deg,#1e3a8a,#4338ca 60%,#0284c7);color:#fff;border-radius:20px;padding:18px;margin-top:14px;box-shadow:0 12px 26px rgba(30,58,138,.28);position:relative;overflow:hidden}
.pass-head{display:flex;justify-content:space-between;align-items:center;font-size:11px;letter-spacing:1.3px;font-weight:800;opacity:.9}
.pass-body{display:flex;align-items:center;gap:14px;margin-top:14px}
.pass-av{width:54px;height:54px;border-radius:16px;background:linear-gradient(135deg,#fde047,#fb923c);color:#1e293b;display:grid;place-items:center;font-size:26px;font-weight:900;flex:none}
.pass-name{font-size:20px;font-weight:900;line-height:1.2}
.pass-meta{font-size:12px;color:#dbeafe;margin-top:3px}
.smallnote{font-size:11px;color:var(--muted);text-align:center;padding:10px 8px 20px}

/* Bottom Navigation */
.nav{position:fixed;z-index:10;bottom:0;left:0;right:0;background:rgba(255,255,255,.94);backdrop-filter:blur(12px);border-top:1px solid var(--line);padding:7px 8px calc(7px + env(safe-area-inset-bottom));display:grid;grid-template-columns:repeat(4,1fr);gap:4px}
.nav button{border:0;background:transparent;color:#717b8e;padding:6px 2px;border-radius:12px;font-size:11px;font-weight:750;display:grid;justify-items:center;gap:2px}
.nav button span{font-size:19px;line-height:1.1}
.nav button.active{color:var(--blue);background:var(--blue2)}
@media(min-width:720px){body{padding-bottom:24px}.nav{position:static;max-width:720px;margin:0 auto 20px;border:1px solid var(--line);border-radius:16px}}

/* Full-Screen Call & Dance Overlays */
.overlay{position:fixed;inset:0;z-index:80;display:flex;flex-direction:column;align-items:center;justify-content:center;padding:24px;text-align:center;color:#fff;overflow:hidden}
.call-bg{background:radial-gradient(circle at top,#3b82f6 0%,#1d338a 52%,#0f172a 100%)}
.dance-bg{background:linear-gradient(135deg,#ec4899,#8b5cf6,#3b82f6,#10b981);background-size:300% 300%;animation:bgDisco 4.5s ease infinite}
@keyframes bgDisco{0%{background-position:0% 50%}50%{background-position:100% 50%}100%{background-position:0% 50%}}
.ring-pulse{position:absolute;width:280px;height:280px;border-radius:50%;border:2px solid rgba(255,255,255,.3);animation:ringOut 1.8s ease-out infinite;pointer-events:none}
.ring-pulse.r2{animation-delay:.7s}
@keyframes ringOut{0%{transform:scale(.6);opacity:.9}100%{transform:scale(1.65);opacity:0}}
.overlay-box{position:relative;z-index:2;width:min(100%,440px)}
.overlay-tag{font-size:12px;letter-spacing:1.8px;font-weight:900;opacity:.92}
.overlay-box h2{font-size:26px;margin:8px 0 6px}
.overlay-sub{font-size:14px;color:#e0e7ff;margin:0}
.overlay-script{background:rgba(15,23,42,.38);border:1px solid rgba(255,255,255,.26);border-radius:16px;padding:12px 14px;margin:14px 0;font-size:13px;line-height:1.45;text-align:left;max-height:140px;overflow:auto}
.overlay-btns{display:flex;justify-content:center;gap:14px;flex-wrap:wrap;margin-top:20px}
.big-btn{border:0;border-radius:99px;padding:14px 22px;font-size:15px;font-weight:850;color:#fff;min-width:130px;box-shadow:0 8px 20px rgba(0,0,0,.22)}
.big-btn.green{background:#16a34a}
.big-btn.red{background:#e11d48}
.big-btn.white{background:#fff;color:#1e3a8a}
.confetti-layer{position:absolute;inset:0;pointer-events:none;overflow:hidden;z-index:1}
.cf{position:absolute;top:-16px;width:10px;height:14px;border-radius:3px;animation:cfFall linear infinite}
@keyframes cfFall{to{transform:translateY(110vh) rotate(720deg)}}
</style>
</head>
<body>

<header class="top">
  <div class="toprow">
    <div>
      <div class="brand">DOOR BAZAAR • BUZZY 3D</div>
      <div class="tagline">PACK SMART. GO SMART.</div>
    </div>
    <div class="top-right">
      <button class="voice-pill" id="audioUnlockBtn">🔊 Voice</button>
      <div class="avatar" id="avatar">S</div>
    </div>
  </div>
  <div class="hero-greeting">
    <h1 id="greetingTitle">Good evening! 👋</h1>
    <p id="greetingSub">Buzzy is checking your school bag with your doorway LCD.</p>
  </div>
  <div class="parent-banner hide" id="parentBanner">
    <span>📞 <b>Parent Receiver Active</b> — Waiting for Door Bazaar alerts</span>
    <button class="mini-btn amber" id="parentEnableBtn">Enable Ring &amp; Voice</button>
  </div>
</header>

<div class="wrap">
  <section id="home" class="panel">
    <div class="card buzzy-card">
      <div class="buzzy-top-bar">
        <span style="font-weight:900;font-size:13px;color:#1e3a8a">🤖 Buzzy the Bag Buddy</span>
        <span id="connBadge" class="status-badge">Checking NodeMCU…</span>
      </div>
      <div class="buzzy-hero-grid">
        <div class="buzzy-stage" id="heroBuzzyTap" title="Tap Buzzy to talk!">
          <div id="heroBuzzySlot"></div>
        </div>
        <div>
          <div class="buzzy-bubble">
            <div class="buzzy-bubble-head">
              <span id="buzzyMoodTag">Happy Buddy</span>
              <span id="gossipStatusText">Gossip ON</span>
            </div>
            <div class="buzzy-msg" id="buzzyTextEn">Hi! I'm Buzzy. Let's check your bag before school!</div>
            <div class="buzzy-msg-hi" id="buzzyTextHi">नमस्ते! मैं बज़ी हूँ। चलो स्कूल बैग चेक करें!</div>
          </div>
          <div class="buzzy-actions">
            <button class="mini-btn blue" id="btnSpeakEn">🗣 Speak EN</button>
            <button class="mini-btn green" id="btnSpeakHi">🇮🇳 Speak HI</button>
            <button class="mini-btn purple" id="btnGossipNow">🤫 Gossip</button>
            <button class="mini-btn amber" id="btnPreviewCall">📞 Preview Call</button>
            <button class="mini-btn rose" id="btnCallParent">📲 Call Parent</button>
          </div>
        </div>
      </div>
      <div class="mood-strip">
        <span class="mood-label">Moods:</span>
        <button class="mini-btn" data-mood="happy">😊 Happy</button>
        <button class="mini-btn" data-mood="sad">😢 Sad</button>
        <button class="mini-btn" data-mood="dancing">💃 Dance</button>
        <button class="mini-btn" data-mood="rolling">🤸 Roll</button>
        <button class="mini-btn" data-mood="gossip">🤫 Gossip</button>
        <button class="toggle-pill on" id="toggleGossip">Auto-Gossip: ON</button>
      </div>
    </div>

    <div class="datebar">
      <h2>🎒 Packing checklist</h2>
      <input id="datePick" type="date" aria-label="Choose packing date">
    </div>

    <div class="card">
      <h3 id="dayHeading">Today's subjects</h3>
      <div class="muted">Tick every item you place inside your bag.</div>
      <div id="subjects" class="subjectchips"></div>
      <div class="progresshead">
        <strong id="progressText">0 of 0 items packed</strong>
        <span id="percent" class="percent">0%</span>
      </div>
      <div class="bar"><span id="progressBar"></span></div>
      <div id="checklist" style="margin-top:6px"></div>
      <div class="btnrow">
        <button class="btn secondary" id="resetBtn">Reset ticks</button>
        <button class="btn ghost" id="shareBtn">Share checklist</button>
        <button class="btn primary" id="danceTestBtn">🎉 Dance Mode</button>
      </div>
    </div>

    <div class="card">
      <h3>📟 Doorway 16×2 I2C LCD Preview</h3>
      <p class="muted">Exact 16-character mirror of what your NodeMCU ESP8266 shows on the physical LCD.</p>
      <div class="lcd-bezel">
        <div class="lcd-label"><span>I2C LCD 16x2 (0x27)</span><span id="lcdStateTag">LIVE</span></div>
        <div class="lcd-screen" id="lcdScreen">Door Bazar Ready
192.168.4.1     </div>
      </div>
    </div>

    <div class="notice">
      <span id="deviceConnection">Checking NodeMCU connection…</span><br>
      Connect student &amp; parent phones to Wi-Fi <b>DoorBazar</b>. Open the parent receiver page at <b>http://192.168.4.1/parent</b> for live full-screen Buzzy call alerts.
    </div>
  </section>

  <section id="timetable" class="panel hidden">
    <div class="card">
      <h3>📅 Weekly Timetable</h3>
      <p class="muted">Pick a day and list the school subjects for that day.</p>
      <div id="days" class="days"></div>
      <div id="subjectsEdit"></div>
      <div class="btnrow">
        <button class="btn secondary" id="addSubject">＋ Add subject</button>
        <button class="btn primary" id="saveTimetable">Save timetable</button>
      </div>
      <p id="timetableMsg" class="muted" aria-live="polite"></p>
    </div>
    <div class="card">
      <h3>📷 Timetable Photo Reference</h3>
      <p class="muted">Keep a photo of your printed timetable here while editing.</p>
      <div class="uploadbox">
        <input type="file" id="timetablePhoto" accept="image/*">
        <p id="photoMsg" class="muted">No photo selected.</p>
      </div>
    </div>
  </section>

  <section id="setup" class="panel hidden">
    <div class="card">
      <h3>📚 Books &amp; Notebooks Setup</h3>
      <p class="muted">Map each subject to the books/notebooks needed (comma separated).</p>
      <div id="mappings"></div>
      <div class="btnrow">
        <button class="btn secondary" id="addMapping">＋ Add subject</button>
        <button class="btn primary" id="saveMappings">Save book list</button>
      </div>
    </div>
    <div class="card">
      <h3>🎒 Everyday Essentials</h3>
      <p class="muted">Items packed every school day.</p>
      <div class="field">
        <label for="essentials">Items (separate with commas)</label>
        <textarea id="essentials" rows="3" placeholder="School ID card, Water bottle, Lunch box"></textarea>
      </div>
      <button class="btn primary" id="saveEssentials">Save essentials</button>
      <p id="setupMsg" class="muted" aria-live="polite"></p>
    </div>
  </section>

  <section id="account" class="panel hidden">
    <div class="card">
      <h3>👤 Create Student Account</h3>
      <p class="muted">Enter these details once. Buzzy uses them for voice announcements, full-screen parent call reminders, and the NodeMCU display.</p>
      <div class="field">
        <label for="schoolName">School name</label>
        <input id="schoolName" type="text" maxlength="80" placeholder="Enter school name">
      </div>
      <div class="field">
        <label for="profileStudentName">Student name</label>
        <input id="profileStudentName" type="text" maxlength="50" placeholder="Enter student name">
      </div>
      <div class="field">
        <label for="parentPhone">Parent phone number</label>
        <input id="parentPhone" type="tel" maxlength="15" inputmode="tel" placeholder="Enter parent mobile number">
      </div>
      <div class="btnrow">
        <button class="btn primary" id="saveProfile">Save account</button>
        <button class="btn secondary" id="openParentLink">Open /parent screen</button>
      </div>
      <p id="profileMsg" class="muted" aria-live="polite"></p>

      <div class="pass-card">
        <div class="pass-head"><span>DOOR BAZAAR SMART PASS</span><span>KG – 10TH</span></div>
        <div class="pass-body">
          <div class="pass-av" id="passAv">S</div>
          <div>
            <div class="pass-name" id="passName">Student Name</div>
            <div class="pass-meta" id="passSchool">School Name not added</div>
            <div class="pass-meta" id="passPhone">Parent: —</div>
          </div>
        </div>
      </div>
    </div>
  </section>

  <div class="smallnote">Door Bazaar Checklist • Offline-ready NodeMCU ESP8266 Hub</div>
</div>

<!-- Full-Screen Incoming Call Reminder with Giant 3D Buzzy -->
<div id="callOverlay" class="overlay call-bg hide" role="dialog" aria-modal="true">
  <div class="ring-pulse"></div>
  <div class="ring-pulse r2"></div>
  <div class="overlay-box">
    <div class="overlay-tag">DOOR BAZAAR LIVE CALL</div>
    <div id="callBuzzySlot"></div>
    <h2 id="callTitle">Buzzy is Calling!</h2>
    <p class="overlay-sub" id="callSub">Checking school bag items…</p>
    <div class="subjectchips" id="callMissingChips" style="justify-content:center"></div>
    <div class="overlay-script hide" id="callScriptBox"></div>
    <div class="overlay-btns" id="callRingBtns">
      <button class="big-btn red" id="rejectCallBtn">✕ Decline</button>
      <button class="big-btn green" id="answerCallBtn">☎ Answer</button>
    </div>
    <div class="overlay-btns hide" id="callLiveBtns">
      <button class="big-btn white" id="replayCallBtn">↻ Replay Voice</button>
      <button class="big-btn red" id="endCallBtn">End Call</button>
    </div>
  </div>
</div>

<!-- Full-Screen Dance Party Celebration when ALL items are packed -->
<div id="danceOverlay" class="overlay dance-bg hide" role="dialog" aria-modal="true">
  <div class="confetti-layer" id="confettiLayer"></div>
  <div class="overlay-box">
    <div class="overlay-tag">🎉 100% BAG PACKED! 🎉</div>
    <div id="danceBuzzySlot"></div>
    <h2 id="danceTitle">Dance Party Time!</h2>
    <p class="overlay-sub" id="danceSub">Every single item is inside your bag!</p>
    <div class="overlay-btns">
      <button class="big-btn white" id="danceReplayBtn">🎵 Replay Song</button>
      <button class="big-btn green" id="danceCloseBtn">Awesome! Back</button>
    </div>
  </div>
</div>

<nav class="nav" aria-label="Main navigation">
  <button class="active" data-page="home"><span>☑</span>Checklist</button>
  <button data-page="timetable"><span>🗓</span>Timetable</button>
  <button data-page="setup"><span>📚</span>Books</button>
  <button data-page="account"><span>👤</span>Account</button>
</nav>

<script>
const DAYS = ['Monday','Tuesday','Wednesday','Thursday','Friday','Saturday','Sunday'];
const DEFAULT = {
  timetable:{
    Monday:['Maths','Science','English'],
    Tuesday:['English','History'],
    Wednesday:['Maths','Computer'],
    Thursday:['Science','Geography'],
    Friday:['Maths','English'],
    Saturday:['Science','Computer'],
    Sunday:[]
  },
  mappings:{
    Maths:['Maths textbook','Maths notebook'],
    Science:['Science textbook','Science notebook'],
    English:['English textbook','English notebook'],
    History:['History textbook'],
    Computer:['Computer notebook'],
    Geography:['Geography textbook']
  },
  essentials:['School ID card','Water bottle','Lunch box'],
  ticks:{},
  profile:{school:'',student:'',parentPhone:''}
};

const $ = id => document.getElementById(id);
let data;
try { data = JSON.parse(localStorage.getItem('dbp-mobile-data')) || structuredClone(DEFAULT); }
catch(e) { data = structuredClone(DEFAULT); }
data.profile = data.profile || {school:'',student:'',parentPhone:''};
data.ticks = data.ticks || {};
let editDay = 'Monday';

const IS_NODE = location.hostname === '192.168.4.1' || location.hostname === '192.168.4.2';
const NODEMCU_BASE = IS_NODE ? '' : 'http://192.168.4.1';
const IS_PARENT = location.pathname.toLowerCase().includes('/parent');

let audioCtx = null;
let audioUnlocked = false;
let speechVoices = [];
let autoGossipOn = true;
let isSpeaking = false;
let currentMood = 'happy';
let moodRevertTimer = null;
let syncTimer = null;
let ringTimer = null;
let danceMusicTimer = null;
let callActive = false;
let danceActive = false;
let lastPackedState = null;
let lcdScrollIdx = 0;
let lastRemoteCallId = 0;
let callSpeechEn = '';
let callSpeechHi = '';

function persist(){ localStorage.setItem('dbp-mobile-data', JSON.stringify(data)); }
function esc(s){ return String(s).replace(/[&<>"']/g, c => ({'&':'&amp;','<':'&lt;','>':'&gt;','"':'&quot;',"'":'&#39;'}[c])); }
function attr(s){ return esc(s); }
function isoToday(){ const d = new Date(); return new Date(d.getTime()-d.getTimezoneOffset()*60000).toISOString().slice(0,10); }
function dayOf(v){ return DAYS[(new Date(v+'T12:00:00').getDay()+6)%7]; }
function itemsFor(v){
  const all = [...(data.essentials||[])];
  (data.timetable[dayOf(v)]||[]).forEach(s => ((data.mappings[s]||[s+' book']).forEach(x => all.push(x))));
  return [...new Set(all.filter(Boolean))];
}
function summary(){
  const v = $('datePick').value || isoToday();
  const items = itemsFor(v);
  const ticks = data.ticks[v] || [];
  return {
    date:v, day:dayOf(v), items,
    packed:items.filter(x => ticks.includes(x)),
    missing:items.filter(x => !ticks.includes(x))
  };
}

function createBuzzyHTML(id, sizeCls){
  return `<div class="buzzy-wrap ${sizeCls||''} mood-happy" id="${id}">
    <div class="buzzy-shadow"></div>
    <div class="buzzy-rig">
      <div class="bz-fx n1">♪</div>
      <div class="bz-fx n2">✦</div>
      <div class="bz-fx wave">)))</div>
      <div class="bz-antenna"><div class="bz-orb"></div></div>
      <div class="bz-pack"></div>
      <div class="bz-ear l"></div>
      <div class="bz-ear r"></div>
      <div class="bz-arm l"><div class="bz-hand"></div></div>
      <div class="bz-arm r"><div class="bz-hand"></div></div>
      <div class="bz-foot l"></div>
      <div class="bz-foot r"></div>
      <div class="bz-body">
        <div class="bz-gloss"></div>
        <div class="bz-visor">
          <div class="bz-brows"><div class="bz-brow l"></div><div class="bz-brow r"></div></div>
          <div class="bz-eyes">
            <div class="bz-eye"><div class="bz-pupil"></div></div>
            <div class="bz-eye"><div class="bz-pupil"></div></div>
          </div>
          <div class="bz-cheek l"></div>
          <div class="bz-cheek r"></div>
          <div class="bz-tear"></div>
          <div class="bz-mouth"></div>
        </div>
        <div class="bz-pocket"><div class="bz-dot" id="${id}-dot"></div><div class="bz-zip"></div></div>
      </div>
    </div>
  </div>`;
}

$('heroBuzzySlot').innerHTML = createBuzzyHTML('heroBuzzy','');
$('callBuzzySlot').innerHTML = createBuzzyHTML('callBuzzy','lg');
$('danceBuzzySlot').innerHTML = createBuzzyHTML('danceBuzzy','xl');

function setBuzzyClass(elId, mood, speaking){
  const el = $(elId);
  if(!el) return;
  el.classList.remove('mood-happy','mood-sad','mood-dancing','mood-rolling','mood-gossip','mood-talking','is-speaking');
  el.classList.add('mood-' + mood);
  if(speaking) el.classList.add('is-speaking');
}

const MOOD_LABELS = {
  happy:'Happy Buddy', sad:'Missing Items', dancing:'Dance Mode',
  rolling:'Rolling Spin!', gossip:'Gossip Mode', talking:'Speaking Live'
};

function setHeroMood(mood, enText, hiText, holdMs){
  currentMood = mood;
  setBuzzyClass('heroBuzzy', mood, isSpeaking);
  $('buzzyMoodTag').textContent = MOOD_LABELS[mood] || 'Buzzy';
  if(enText !== undefined) $('buzzyTextEn').textContent = enText;
  if(hiText !== undefined) $('buzzyTextHi').textContent = hiText;
  document.querySelectorAll('[data-mood]').forEach(b => b.classList.toggle('active', b.dataset.mood === mood));
  clearTimeout(moodRevertTimer);
  if(holdMs){
    moodRevertTimer = setTimeout(() => {
      const s = summary();
      const base = (s.items.length && !s.missing.length) ? 'happy' : (s.missing.length ? 'sad' : 'happy');
      setHeroMood(base);
    }, holdMs);
  }
}

/* Web Audio FX */
function ensureAudio(){
  if(!audioCtx){
    const AC = window.AudioContext || window.webkitAudioContext;
    if(AC) audioCtx = new AC();
  }
  if(audioCtx && audioCtx.state === 'suspended') audioCtx.resume().catch(()=>{});
  audioUnlocked = true;
  $('audioUnlockBtn').textContent = '🔊 Live';
}
function playTone(freq, dur, vol, type, delay){
  if(!audioCtx || !audioUnlocked) return;
  try{
    const now = audioCtx.currentTime + (delay || 0);
    const o = audioCtx.createOscillator();
    const g = audioCtx.createGain();
    o.type = type || 'sine';
    o.frequency.setValueAtTime(freq, now);
    g.gain.setValueAtTime(0.001, now);
    g.gain.linearRampToValueAtTime(vol || 0.08, now + 0.02);
    g.gain.exponentialRampToValueAtTime(0.001, now + dur);
    o.connect(g); g.connect(audioCtx.destination);
    o.start(now); o.stop(now + dur + 0.03);
  }catch(e){}
}
function playTickSound(checked){
  if(checked){ playTone(523.25,.09,.07,'triangle',0); playTone(659.25,.12,.07,'triangle',.07); }
  else { playTone(320,.1,.05,'sine',0); }
}
function startRingtone(){
  stopRingtone();
  const ring = () => {
    playTone(784,.16,.07,'triangle',0);
    playTone(988,.18,.07,'triangle',.19);
    playTone(784,.16,.07,'triangle',.48);
    playTone(988,.22,.07,'triangle',.67);
  };
  ring();
  ringTimer = setInterval(ring, 1850);
}
function stopRingtone(){ if(ringTimer){ clearInterval(ringTimer); ringTimer = null; } }
function startDanceMusic(){
  stopDanceMusic();
  const notes = [523,659,784,1046,784,659,698,880];
  let i = 0;
  const beat = () => {
    playTone(notes[i % notes.length], .18, .065, 'triangle', 0);
    if(i % 2 === 0) playTone(notes[i % notes.length] / 2, .16, .04, 'sine', 0);
    i++;
  };
  beat();
  danceMusicTimer = setInterval(beat, 210);
}
function stopDanceMusic(){ if(danceMusicTimer){ clearInterval(danceMusicTimer); danceMusicTimer = null; } }

/* Speech Synthesis */
function loadVoices(){
  if('speechSynthesis' in window) speechVoices = window.speechSynthesis.getVoices();
}
if('speechSynthesis' in window){
  loadVoices();
  window.speechSynthesis.onvoiceschanged = loadVoices;
}
function speakOne(text, lang){
  return new Promise(resolve => {
    if(!('speechSynthesis' in window) || !text){ resolve(); return; }
    try{
      const u = new SpeechSynthesisUtterance(text);
      u.lang = lang;
      u.rate = lang.startsWith('hi') ? 0.92 : 0.96;
      u.pitch = 1.15;
      const pref = lang.toLowerCase().split('-')[0];
      const v = speechVoices.find(x => x.lang.toLowerCase() === lang.toLowerCase())
             || speechVoices.find(x => x.lang.toLowerCase().startsWith(pref+'-'))
             || speechVoices.find(x => x.lang.toLowerCase().startsWith(pref));
      if(v) u.voice = v;
      u.onend = () => resolve();
      u.onerror = () => resolve();
      window.speechSynthesis.speak(u);
    }catch(e){ resolve(); }
  });
}
async function speakQueue(items, targetBuzzyId){
  if(!('speechSynthesis' in window)) return;
  window.speechSynthesis.cancel();
  isSpeaking = true;
  if(targetBuzzyId === 'callBuzzy') setBuzzyClass('callBuzzy','talking',true);
  else if(targetBuzzyId === 'danceBuzzy') setBuzzyClass('danceBuzzy','dancing',true);
  else setBuzzyClass('heroBuzzy', currentMood, true);
  for(const part of items){
    if(!isSpeaking) break;
    await speakOne(part.text, part.lang);
  }
  isSpeaking = false;
  setBuzzyClass('heroBuzzy', currentMood, false);
  if(danceActive) setBuzzyClass('danceBuzzy','dancing',false);
  if(callActive) setBuzzyClass('callBuzzy', summary().missing.length ? 'sad' : 'happy', false);
}
function stopSpeech(){
  isSpeaking = false;
  if('speechSynthesis' in window) window.speechSynthesis.cancel();
  setBuzzyClass('heroBuzzy', currentMood, false);
}

function studentLabel(){ return (data.profile.student || 'buddy').trim(); }
function makeSpeechScripts(s){
  const name = studentLabel();
  const school = (data.profile.school || '').trim();
  const fromTxt = school ? ` from ${school}` : '';
  if(!s.items.length){
    return {
      en:`Hi ${name}! Add your subjects in the Timetable tab first so I can check your school bag!`,
      hi:`नमस्ते ${name}! पहले टाइमटेबल में अपने विषय जोड़ो, फिर मैं आपका बैग चेक करूँगा!`
    };
  }
  if(!s.missing.length){
    return {
      en:`Woohoo! Great job ${name}! All ${s.items.length} items are packed and ready for school. Let's dance!`,
      hi:`वाह ${name}! शाबाश! स्कूल बैग के सभी ${s.items.length} सामान तैयार हैं। चलो डांस करते हैं!`
    };
  }
  const listEn = s.missing.join(', ');
  const listHi = s.missing.join(' और ');
  return {
    en:`Door Bazaar reminder for ${name}${fromTxt}. You have packed ${s.packed.length} out of ${s.items.length} items. Still missing: ${listEn}. Please put them in your bag!`,
    hi:`डोर बाज़ार की ओर से ${name} के लिए याद दिलाया जा रहा है। ${s.items.length} में से ${s.packed.length} सामान रखे हैं। अभी बाकी हैं: ${listHi}। कृपया इन्हें बैग में रख लें!`
  };
}

function buildGossip(s){
  const name = studentLabel();
  if(!s.items.length){
    return {
      mood:'gossip',
      en:`Psst ${name}! My secret sensor says your timetable is empty. Tell me tomorrow's subjects!`,
      hi:`अरे ${name}! चुपके से बताता हूँ, आपका टाइमटेबल अभी खाली है!`
    };
  }
  if(!s.missing.length){
    const lines = [
      {mood:'happy', en:`Psst ${name}! Between us, the doorway LCD is bragging about how fast you packed all ${s.items.length} items!`, hi:`${name}, सच बताऊँ? आपका डोर एलसीडी सबको बता रहा है कि बैग पूरा तैयार है!`},
      {mood:'dancing', en:`Hey ${name}! Ready to zoom to school? Not even one pencil is missing today!`, hi:`वाह ${name}! आज एक भी चीज़ नहीं छूटी, क्या बात है!`}
    ];
    return lines[Math.floor(Math.random()*lines.length)];
  }
  const pick = s.missing[Math.floor(Math.random()*s.missing.length)];
  const lines = [
    {mood:'gossip', en:`Psst ${name}! Did you hear the gossip? Your ${pick} is hiding outside the bag!`, hi:`अरे ${name}! सुनो तो, ${pick} अभी तक बैग के बाहर छुप रहा है!`},
    {mood:'sad', en:`Oh no ${name}... ${s.missing.length} item${s.missing.length>1?'s are':' is'} still lonely outside the bag, like ${pick}!`, hi:`ओह नो ${name}! ${pick} अभी बाहर रह गया है, जल्दी रख लो!`},
    {mood:'gossip', en:`Hey ${name}, don't tell the teacher, I spotted ${pick} missing from your ${s.day} bag!`, hi:`सुनो ${name}, टीचर को मत बताना, मैंने देखा कि ${pick} बैग में नहीं है!`}
  ];
  return lines[Math.floor(Math.random()*lines.length)];
}

function triggerGossip(speakNow){
  if(callActive || danceActive || isSpeaking) return;
  const g = buildGossip(summary());
  setHeroMood(g.mood, g.en, g.hi, 5200);
  if(speakNow && audioUnlocked){
    const useHi = Math.random() < 0.4;
    speakQueue([{text: useHi ? g.hi : g.en, lang: useHi ? 'hi-IN' : 'en-IN'}], 'heroBuzzy');
  }
}

/* Profile & Header */
function refreshProfileUI(){
  const nm = (data.profile.student || '').trim();
  const sc = (data.profile.school || '').trim();
  const ph = (data.profile.parentPhone || '').trim();
  const init = (nm || 'S').charAt(0).toUpperCase();
  $('avatar').textContent = init;
  $('passAv').textContent = init;
  $('passName').textContent = nm || 'Student Name';
  $('passSchool').textContent = sc || 'School name not added';
  $('passPhone').textContent = ph ? 'Parent: ' + ph : 'Parent: —';
  const hr = new Date().getHours();
  const greet = hr < 12 ? 'Good morning' : hr < 17 ? 'Good afternoon' : 'Good evening';
  $('greetingTitle').textContent = nm ? `${greet}, ${nm}! 👋` : `${greet}! 👋`;
  if(IS_PARENT) $('parentBanner').classList.remove('hide');
}

/* LCD Simulator mirroring Door_Bazaar_Account_AutoCall.ino */
function pad16(str){
  str = String(str || '');
  if(str.length > 16) return str.slice(0,16);
  return str.padEnd(16, ' ');
}
function renderLCD(s, bannerMode){
  let l0 = '', l1 = '';
  if(bannerMode){
    l0 = 'PARENT ALERT'; l1 = 'Missing items!';
    $('lcdStateTag').textContent = 'ALERT';
  } else if(!s.items.length){
    l0 = 'Door Bazar Ready'; l1 = '192.168.4.1';
    $('lcdStateTag').textContent = 'READY';
  } else if(!s.missing.length){
    l0 = s.day.slice(0,3) + ': ALL PACKED!';
    l1 = 'Ready for school';
    $('lcdStateTag').textContent = 'PACKED';
  } else {
    l0 = s.day.slice(0,3) + ' Pack:' + s.packed.length + '/' + s.items.length;
    l1 = 'Miss:' + s.missing[lcdScrollIdx % s.missing.length];
    $('lcdStateTag').textContent = 'MISSING';
  }
  $('lcdScreen').textContent = pad16(l0) + '\n' + pad16(l1);
}
setInterval(() => {
  const s = summary();
  if(!callActive && s.missing.length > 1){
    lcdScrollIdx = (lcdScrollIdx + 1) % s.missing.length;
    renderLCD(s, false);
  }
}, 2200);

/* NodeMCU Sync */
function scheduleSync(s){
  clearTimeout(syncTimer);
  syncTimer = setTimeout(() => syncChecklistToNodeMCU(s), 220);
}
async function syncChecklistToNodeMCU(s){
  const params = new URLSearchParams({
    day: s.day.slice(0,3),
    packed: String(s.packed.length),
    total: String(s.items.length),
    missing: s.missing.join(','),
    student: data.profile.student || '',
    school: data.profile.school || '',
    phone: data.profile.parentPhone || ''
  });
  const ctrl = new AbortController();
  const to = setTimeout(() => ctrl.abort(), 2400);
  try{
    const res = await fetch(`${NODEMCU_BASE}/update?${params.toString()}`, {method:'GET', cache:'no-store', signal:ctrl.signal});
    clearTimeout(to);
    if(!res.ok) throw new Error('HTTP');
    $('connBadge').textContent = '● LCD Live';
    $('connBadge').className = 'status-badge ok';
    $('deviceConnection').textContent = '✓ Connected to NodeMCU. LCD updates are live.';
  }catch(err){
    clearTimeout(to);
    $('connBadge').textContent = '○ Offline / Demo';
    $('connBadge').className = 'status-badge warn';
    $('deviceConnection').textContent = '⚠ NodeMCU not reachable right now. Join DoorBazar Wi-Fi and open http://192.168.4.1.';
  }
}

async function sendParentCallRequest(){
  ensureAudio();
  const s = summary();
  const msg = $('buzzyTextEn');
  try{
    const res = await fetch(`${NODEMCU_BASE}/call?type=reminder`, {cache:'no-store'});
    if(!res.ok) throw new Error('fail');
    msg.textContent = `Calling parent receiver now (${s.missing.length} missing)!`;
    $('buzzyTextHi').textContent = 'पैरेंट फ़ोन पर अलर्ट भेज दिया गया है!';
    renderLCD(s, true);
    setTimeout(() => renderLCD(summary(), false), 3500);
  }catch(e){
    msg.textContent = 'Could not reach NodeMCU. Connect to DoorBazar Wi-Fi first, or tap Preview Call.';
    $('buzzyTextHi').textContent = 'NodeMCU से कनेक्शन नहीं मिला — पहले Preview Call आज़माएं।';
  }
}

/* Full-Screen Dance Celebration */
function spawnConfetti(){
  const colors = ['#fde047','#fb7185','#38bdf8','#4ade80','#f97316','#ffffff'];
  let html = '';
  for(let i=0;i<26;i++){
    const left = Math.round(Math.random()*100);
    const dur = (2.1 + Math.random()*2.2).toFixed(2);
    const del = (Math.random()*1.8).toFixed(2);
    html += `<div class="cf" style="left:${left}%;background:${colors[i%colors.length]};animation-duration:${dur}s;animation-delay:${del}s"></div>`;
  }
  $('confettiLayer').innerHTML = html;
}
function openDanceParty(){
  ensureAudio();
  const s = summary();
  danceActive = true;
  $('danceTitle').textContent = `Yay ${studentLabel()}! All Packed!`;
  $('danceSub').textContent = s.items.length ? `All ${s.items.length} items ready — time to groove!` : 'Buzzy is practicing his best dance moves!';
  $('danceOverlay').classList.remove('hide');
  setBuzzyClass('danceBuzzy','dancing',true);
  spawnConfetti();
  startDanceMusic();
  const sc = makeSpeechScripts(s.items.length ? s : {items:['bag'],packed:['bag'],missing:[],day:s.day});
  speakQueue([{text:sc.en,lang:'en-IN'},{text:sc.hi,lang:'hi-IN'}], 'danceBuzzy');
}
function closeDanceParty(){
  danceActive = false;
  stopDanceMusic();
  stopSpeech();
  $('danceOverlay').classList.add('hide');
  $('confettiLayer').innerHTML = '';
}

/* Full-Screen Incoming Call Reminder */
function openCallScreen(payload){
  callActive = true;
  const name = (payload.student || data.profile.student || 'your child').trim();
  const school = (payload.school || data.profile.school || '').trim();
  const missing = Array.isArray(payload.missing) ? payload.missing : [];
  const total = Number(payload.total || 0);
  const packed = Number(payload.packed || 0);
  $('callTitle').textContent = missing.length ? `Buzzy Alert: ${name}` : `Great News: ${name}!`;
  $('callSub').textContent = missing.length
    ? `${missing.length} item${missing.length===1?' is':'s are'} still missing${school?' • '+school:''}`
    : `School bag is fully packed${school?' • '+school:''}!`;
  $('callMissingChips').innerHTML = missing.length
    ? missing.map(m => `<span class="chip miss">${esc(m)}</span>`).join('')
    : '<span class="chip">All items packed ✓</span>';
  if(missing.length){
    callSpeechEn = `Good morning! This is Buzzy from Door Bazaar for ${name}${school?' at '+school:''}. Packed ${packed} of ${total} items. Missing items are: ${missing.join(', ')}. Please remind ${name} to pack them before leaving!`;
    callSpeechHi = `नमस्ते! मैं डोर बाज़ार से बज़ी बोल रहा हूँ। ${name} के स्कूल बैग में ${missing.join(' और ')} अभी रखना बाकी है। कृपया स्कूल जाने से पहले इन्हें रख लें। धन्यवाद!`;
    setBuzzyClass('callBuzzy','sad',false);
  } else {
    callSpeechEn = `Good news from Door Bazaar! ${name}'s school bag is completely packed with all ${total} items ready. Have a great day at school!`;
    callSpeechHi = `अच्छी खबर! ${name} का स्कूल बैग पूरी तरह तैयार है। सभी ${total} सामान रख लिए गए हैं। शुभ दिन!`;
    setBuzzyClass('callBuzzy','happy',false);
  }
  $('callScriptBox').textContent = `${callSpeechEn}\n\n${callSpeechHi}`;
  $('callScriptBox').classList.add('hide');
  $('callRingBtns').classList.remove('hide');
  $('callLiveBtns').classList.add('hide');
  $('callOverlay').classList.remove('hide');
  if(audioUnlocked) startRingtone();
}
function answerCall(){
  ensureAudio();
  stopRingtone();
  $('callRingBtns').classList.add('hide');
  $('callLiveBtns').classList.remove('hide');
  $('callScriptBox').classList.remove('hide');
  speakQueue([{text:callSpeechEn,lang:'en-IN'},{text:callSpeechHi,lang:'hi-IN'}], 'callBuzzy');
}
function closeCallScreen(){
  callActive = false;
  stopRingtone();
  stopSpeech();
  $('callOverlay').classList.add('hide');
}

/* Home Render */
function renderHome(){
  refreshProfileUI();
  const s = summary();
  const subs = data.timetable[s.day] || [];
  const ticks = data.ticks[s.date] || [];
  $('dayHeading').textContent = `${s.day}'s subjects`;
  $('subjects').innerHTML = subs.length
    ? subs.map(x => `<span class="chip">${esc(x)}</span>`).join('')
    : '<span class="muted">No subjects added for this day.</span>';
  $('checklist').innerHTML = s.items.length
    ? s.items.map(it => {
        const done = ticks.includes(it);
        return `<div class="checkrow ${done?'done':''}">
          <input type="checkbox" data-item="${attr(it)}" id="chk-${encodeURIComponent(it)}" ${done?'checked':''}>
          <label for="chk-${encodeURIComponent(it)}">${esc(it)}</label>
        </div>`;
      }).join('')
    : '<div class="empty">Add subjects in Timetable or essentials in Books to build your checklist.</div>';

  $('checklist').querySelectorAll('input').forEach(c => {
    c.onchange = () => {
      ensureAudio();
      playTickSound(c.checked);
      const a = data.ticks[s.date] || [];
      data.ticks[s.date] = c.checked ? [...new Set([...a, c.dataset.item])] : a.filter(x => x !== c.dataset.item);
      persist();
      renderHome();
    };
  });

  const p = s.items.length ? Math.round((s.packed.length / s.items.length) * 100) : 0;
  $('progressText').textContent = `${s.packed.length} of ${s.items.length} items packed`;
  $('percent').textContent = p + '%';
  $('progressBar').style.width = p + '%';

  const dot = $('heroBuzzy-dot');
  if(dot) dot.className = 'bz-dot' + (s.missing.length ? ' warn' : '');

  if(!isSpeaking && !moodRevertTimer){
    if(s.items.length && !s.missing.length){
      setHeroMood('happy', `All ${s.items.length} items packed! Ready for school!`, `शाबाश! सभी ${s.items.length} सामान तैयार हैं!`);
    } else if(s.missing.length){
      setHeroMood('sad', `${s.missing.length} item${s.missing.length>1?'s':''} left: ${s.missing.slice(0,3).join(', ')}${s.missing.length>3?'…':''}`, `अभी ${s.missing.length} सामान रखना बाकी है।`);
    } else {
      setHeroMood('happy', 'Add your school subjects in Timetable!', 'टाइमटेबल टैब में अपने विषय जोड़ें!');
    }
  }

  // Trigger full-screen Dance Party when transitioning to 100% packed
  const allNow = s.items.length > 0 && s.missing.length === 0;
  if(lastPackedState === false && allNow){
    setTimeout(() => openDanceParty(), 180);
  }
  lastPackedState = allNow;

  renderLCD(s, false);
  scheduleSync(s);
}

/* Timetable & Books Editors */
function renderDays(){
  $('days').innerHTML = DAYS.map(d => `<button class="daybtn ${d===editDay?'active':''}" data-day="${d}">${d.slice(0,3)}</button>`).join('');
  $('days').querySelectorAll('button').forEach(b => b.onclick = () => {
    readDayRows(); editDay = b.dataset.day; renderDays(); renderSubjectRows();
  });
}
function renderSubjectRows(){
  const list = data.timetable[editDay] || [];
  $('subjectsEdit').innerHTML = list.length
    ? list.map((s,i) => `<div class="rowinput"><div class="field" style="margin:0"><label>Subject ${i+1}</label><input class="subinput" value="${attr(s)}" placeholder="e.g. Mathematics"></div><button class="remove" data-remove="${i}" aria-label="Remove">✕</button></div>`).join('')
    : '<div class="empty">No subjects yet. Tap + Add subject below.</div>';
  $('subjectsEdit').querySelectorAll('[data-remove]').forEach(b => b.onclick = () => {
    readDayRows(); data.timetable[editDay].splice(+b.dataset.remove, 1); renderSubjectRows();
  });
}
function readDayRows(){
  const els = [...$('subjectsEdit').querySelectorAll('.subinput')];
  if(els.length || $('subjectsEdit').textContent.includes('No subjects')){
    data.timetable[editDay] = els.map(x => x.value.trim()).filter(Boolean);
  }
}
function renderMappings(){
  const entries = Object.entries(data.mappings || {});
  $('mappings').innerHTML = entries.map(([k,v],i) => `<div class="card" style="padding:12px;margin:10px 0;box-shadow:none">
    <div class="field" style="margin-top:0"><label>Subject</label><input class="map-sub" value="${attr(k)}" placeholder="Subject name"></div>
    <div class="field"><label>Books &amp; notebooks (comma separated)</label><input class="map-items" value="${attr((v||[]).join(', '))}" placeholder="Textbook, notebook"></div>
    <button class="remove" data-mapremove="${i}">Remove subject</button>
  </div>`).join('');
  $('essentials').value = (data.essentials || []).join(', ');
  $('mappings').querySelectorAll('[data-mapremove]').forEach(b => b.onclick = () => {
    const a = readMapRows(); a.splice(+b.dataset.mapremove, 1); data.mappings = Object.fromEntries(a); renderMappings();
  });
}
function readMapRows(){
  return [...$('mappings').querySelectorAll('.card')]
    .map(r => [r.querySelector('.map-sub').value.trim(), r.querySelector('.map-items').value.split(',').map(x=>x.trim()).filter(Boolean)])
    .filter(x => x[0])
    .map(([k,v]) => [k, v.length ? v : [k+' book']]);
}

function showPage(id){
  document.querySelectorAll('.panel').forEach(p => p.classList.toggle('hidden', p.id !== id));
  document.querySelectorAll('.nav button').forEach(b => b.classList.toggle('active', b.dataset.page === id));
  if(id === 'timetable'){ renderDays(); renderSubjectRows(); }
  if(id === 'setup'){ renderMappings(); }
  if(id === 'account'){
    $('schoolName').value = data.profile.school || '';
    $('profileStudentName').value = data.profile.student || '';
    $('parentPhone').value = data.profile.parentPhone || '';
    refreshProfileUI();
  }
}

/* Events */
document.addEventListener('pointerdown', () => { if(!audioUnlocked) ensureAudio(); }, {once:true});
$('audioUnlockBtn').onclick = () => { ensureAudio(); triggerGossip(true); };
$('parentEnableBtn').onclick = () => { ensureAudio(); $('parentEnableBtn').textContent = '✓ Alerts Ready'; };
document.querySelectorAll('.nav button').forEach(b => b.onclick = () => showPage(b.dataset.page));
$('datePick').value = isoToday();
$('datePick').onchange = () => { lastPackedState = null; renderHome(); };
$('resetBtn').onclick = () => { data.ticks[$('datePick').value] = []; persist(); lastPackedState = false; renderHome(); };
$('shareBtn').onclick = async () => {
  const s = summary();
  const txt = `Door Bazaar (${s.day})\nStudent: ${studentLabel()}\nPacked: ${s.packed.join(', ')||'None'}\nMissing: ${s.missing.join(', ')||'None'}`;
  if(navigator.share){ try{ await navigator.share({title:'Door Bazaar Checklist', text:txt}); }catch(e){} }
  else if(navigator.clipboard){ await navigator.clipboard.writeText(txt); alert('Checklist copied!'); }
  else alert(txt);
};
$('heroBuzzyTap').onclick = () => { ensureAudio(); triggerGossip(true); };
$('btnSpeakEn').onclick = () => {
  ensureAudio();
  const sc = makeSpeechScripts(summary());
  setHeroMood(summary().missing.length ? 'talking' : 'happy', sc.en, sc.hi, 6500);
  speakQueue([{text:sc.en, lang:'en-IN'}], 'heroBuzzy');
};
$('btnSpeakHi').onclick = () => {
  ensureAudio();
  const sc = makeSpeechScripts(summary());
  setHeroMood(summary().missing.length ? 'talking' : 'happy', sc.en, sc.hi, 6500);
  speakQueue([{text:sc.hi, lang:'hi-IN'}], 'heroBuzzy');
};
$('btnGossipNow').onclick = () => { ensureAudio(); triggerGossip(true); };
$('btnPreviewCall').onclick = () => {
  ensureAudio();
  const s = summary();
  openCallScreen({student:data.profile.student, school:data.profile.school, missing:s.missing, packed:s.packed.length, total:s.items.length});
};
$('btnCallParent').onclick = sendParentCallRequest;
$('danceTestBtn').onclick = openDanceParty;
document.querySelectorAll('[data-mood]').forEach(b => {
  b.onclick = () => {
    ensureAudio();
    const m = b.dataset.mood;
    if(m === 'dancing'){ setHeroMood('dancing','Woohoo! Watch Buzzy groove!','देखो बज़ी कैसे नाच रहा है!', 5000); playTone(523,.12,.06,'triangle',0); playTone(659,.15,.06,'triangle',.12); }
    else if(m === 'rolling'){ setHeroMood('rolling','Wheee! Rolling check!','घूम-घूम कर बैग चेक हो रहा है!', 4200); }
    else if(m === 'gossip'){ triggerGossip(true); }
    else if(m === 'sad'){ setHeroMood('sad','Oh no… check missing items!','अरे… कुछ सामान छूटा है क्या?', 4500); }
    else { setHeroMood('happy','Yay! High-five buddy!','शाबाश दोस्त! हाई-फाइव!', 4000); }
  };
});
$('toggleGossip').onclick = () => {
  autoGossipOn = !autoGossipOn;
  $('toggleGossip').classList.toggle('on', autoGossipOn);
  $('toggleGossip').textContent = 'Auto-Gossip: ' + (autoGossipOn ? 'ON' : 'OFF');
  $('gossipStatusText').textContent = autoGossipOn ? 'Gossip ON' : 'Gossip PAUSED';
};

$('addSubject').onclick = () => { readDayRows(); (data.timetable[editDay] = data.timetable[editDay]||[]).push(''); renderSubjectRows(); $('subjectsEdit').lastElementChild?.querySelector('input')?.focus(); };
$('saveTimetable').onclick = () => { readDayRows(); persist(); $('timetableMsg').textContent = editDay + ' timetable saved!'; renderHome(); };
$('addMapping').onclick = () => { const a = readMapRows(); a.push(['','']); data.mappings = Object.fromEntries(a); renderMappings(); $('mappings').lastElementChild?.querySelector('.map-sub')?.focus(); };
$('saveMappings').onclick = () => { data.mappings = Object.fromEntries(readMapRows()); persist(); $('setupMsg').textContent = 'Book list saved!'; renderHome(); };
$('saveEssentials').onclick = () => { data.essentials = $('essentials').value.split(',').map(x=>x.trim()).filter(Boolean); persist(); $('setupMsg').textContent = 'Everyday essentials saved!'; renderHome(); };
$('timetablePhoto').onchange = () => { $('photoMsg').textContent = $('timetablePhoto').files[0]?.name || 'No photo selected.'; };
$('saveProfile').onclick = () => {
  data.profile = {
    school: $('schoolName').value.trim(),
    student: $('profileStudentName').value.trim(),
    parentPhone: $('parentPhone').value.trim()
  };
  persist();
  refreshProfileUI();
  $('profileMsg').textContent = 'Account saved! Buzzy will now use this name in announcements & LCD sync.';
  renderHome();
};
$('openParentLink').onclick = () => { location.href = `${NODEMCU_BASE}/parent`; };

$('answerCallBtn').onclick = answerCall;
$('rejectCallBtn').onclick = closeCallScreen;
$('endCallBtn').onclick = closeCallScreen;
$('replayCallBtn').onclick = () => { ensureAudio(); speakQueue([{text:callSpeechEn,lang:'en-IN'},{text:callSpeechHi,lang:'hi-IN'}], 'callBuzzy'); };
$('danceCloseBtn').onclick = closeDanceParty;
$('danceReplayBtn').onclick = () => { ensureAudio(); startDanceMusic(); const sc = makeSpeechScripts(summary()); speakQueue([{text:sc.en,lang:'en-IN'},{text:sc.hi,lang:'hi-IN'}], 'danceBuzzy'); };

/* Parent Receiver Polling */
async function pollNodeMCU(){
  try{
    const res = await fetch(`${NODEMCU_BASE}/status`, {cache:'no-store'});
    if(!res.ok) throw new Error('status');
    const st = await res.json();
    $('connBadge').textContent = '● LCD Live';
    $('connBadge').className = 'status-badge ok';
    $('deviceConnection').textContent = '✓ Connected to NodeMCU. LCD and parent receiver are online.';
    if(IS_PARENT && Number(st.id) > lastRemoteCallId){
      lastRemoteCallId = Number(st.id);
      openCallScreen(st);
    }
  }catch(e){
    $('connBadge').textContent = '○ Waiting';
    $('connBadge').className = 'status-badge warn';
  }
}

/* Auto-Gossip Timer (speaks interactively without tapping) */
setInterval(() => {
  if(autoGossipOn && !callActive && !danceActive && !isSpeaking){
    triggerGossip(true);
  }
}, 16000);

renderHome();
if(IS_PARENT){
  pollNodeMCU();
  setInterval(pollNodeMCU, 1800);
}
</script>
</body>
</html>
)DBWEBSITE";

void addCorsHeaders() {
  server.sendHeader("Access-Control-Allow-Origin", "*");
  server.sendHeader("Access-Control-Allow-Methods", "GET, OPTIONS");
  server.sendHeader("Access-Control-Allow-Headers", "Content-Type");
  server.sendHeader("Cache-Control", "no-store");
}

void printLine(int row, String value) {
  if (value.length() > 16) value = value.substring(0, 16);
  while (value.length() < 16) value += " ";
  lcd.setCursor(0, row);
  lcd.print(value);
}

void parseMissing(String raw) {
  missingCount = 0;
  raw.trim();
  if (!raw.length()) return;
  int start = 0;
  while (missingCount < 16) {
    int comma = raw.indexOf(',', start);
    String item = (comma == -1) ? raw.substring(start) : raw.substring(start, comma);
    item.trim();
    if (item.length()) missingItems[missingCount++] = item;
    if (comma == -1) break;
    start = comma + 1;
  }
  scrollIndex = 0;
}

String jsonEscape(String value) {
  value.replace("\\", "\\\\");
  value.replace("\"", "\\\"");
  value.replace("\n", " ");
  value.replace("\r", " ");
  return value;
}

void updateLCD() {
  if (millis() < callBannerUntil) {
    printLine(0, "PARENT ALERT");
    printLine(1, "Missing items!");
    return;
  }
  if (totalCount == 0) {
    printLine(0, "Door Bazar Ready");
    printLine(1, "192.168.4.1");
    return;
  }
  if (missingCount == 0) {
    printLine(0, currentDay + ": ALL PACKED!");
    printLine(1, "Ready for school");
    return;
  }
  printLine(0, currentDay + " Pack:" + String(packedCount) + "/" + String(totalCount));
  printLine(1, "Miss:" + missingItems[scrollIndex % missingCount]);
}

void sendWebsite() {
  addCorsHeaders();
  server.send_P(200, "text/html; charset=utf-8", WEBSITE_HTML);
}

void setup() {
  Serial.begin(115200);
  delay(200);
  Wire.begin(D2, D1); // LCD SDA=D2, SCL=D1
  lcd.init();
  lcd.backlight();
  printLine(0, "Starting WiFi...");
  printLine(1, "Door Bazaar");

  WiFi.persistent(false);
  WiFi.mode(WIFI_AP);
  WiFi.softAPConfig(IPAddress(192, 168, 4, 1), IPAddress(192, 168, 4, 1), IPAddress(255, 255, 255, 0));
  bool apStarted = WiFi.softAP(AP_SSID, AP_PASS);
  Serial.println();
  Serial.println("===== DOOR BAZAAR BUZZY NODEMCU =====");
  Serial.print("Access point: "); Serial.println(apStarted ? "STARTED" : "FAILED");
  Serial.print("Wi-Fi name: "); Serial.println(AP_SSID);
  Serial.print("Wi-Fi password: "); Serial.println(AP_PASS);
  Serial.print("Open student app: http://"); Serial.println(WiFi.softAPIP());
  Serial.print("Open parent app:  http://"); Serial.print(WiFi.softAPIP()); Serial.println("/parent");

  server.on("/", HTTP_GET, sendWebsite);
  server.on("/parent", HTTP_GET, sendWebsite);
  server.on("/favicon.ico", HTTP_GET, [](){ addCorsHeaders(); server.send(204); });
  server.on("/update", HTTP_OPTIONS, [](){ addCorsHeaders(); server.send(204); });
  server.on("/status", HTTP_OPTIONS, [](){ addCorsHeaders(); server.send(204); });
  server.on("/call", HTTP_OPTIONS, [](){ addCorsHeaders(); server.send(204); });

  server.on("/update", HTTP_GET, [](){
    if (server.hasArg("day")) currentDay = server.arg("day").substring(0, 3);
    if (server.hasArg("packed")) packedCount = server.arg("packed").toInt();
    if (server.hasArg("total")) totalCount = server.arg("total").toInt();
    if (server.hasArg("missing")) parseMissing(server.arg("missing"));
    if (server.hasArg("student")) studentName = server.arg("student");
    if (server.hasArg("school")) schoolName = server.arg("school");
    if (server.hasArg("phone")) parentPhone = server.arg("phone");

    String signature = "";
    for (int i = 0; i < missingCount; i++) signature += missingItems[i] + "|";
    if (missingCount > 0 && lastAlertSignature == "") {
      callType = "missing";
      callId++;
      callBannerUntil = millis() + 3500;
      lastAlertSignature = signature;
    }
    if (missingCount == 0) lastAlertSignature = "";
    updateLCD();
    addCorsHeaders();
    server.send(200, "text/plain", "OK");
  });

  server.on("/call", HTTP_GET, [](){
    callType = server.hasArg("type") ? server.arg("type") : "reminder";
    callId++;
    callBannerUntil = millis() + 3500;
    updateLCD();
    addCorsHeaders();
    server.send(200, "text/plain", "CALL_QUEUED");
  });

  server.on("/status", HTTP_GET, [](){
    String json = "{\"id\":" + String(callId) +
      ",\"student\":\"" + jsonEscape(studentName) + "\"" +
      ",\"school\":\"" + jsonEscape(schoolName) + "\"" +
      ",\"phone\":\"" + jsonEscape(parentPhone) + "\"" +
      ",\"type\":\"" + jsonEscape(callType) + "\"" +
      ",\"day\":\"" + jsonEscape(currentDay) + "\"" +
      ",\"packed\":" + String(packedCount) +
      ",\"total\":" + String(totalCount) +
      ",\"missing\":[";
    for (int i = 0; i < missingCount; i++) {
      if (i) json += ",";
      json += "\"" + jsonEscape(missingItems[i]) + "\"";
    }
    json += "]}";
    addCorsHeaders();
    server.send(200, "application/json; charset=utf-8", json);
  });

  server.onNotFound([](){
    addCorsHeaders();
    if (server.method() == HTTP_OPTIONS) server.send(204);
    else server.send(404, "text/plain", "Not found. Open / or /parent.");
  });

  server.begin();
  printLine(0, "Door Bazar Ready");
  printLine(1, "192.168.4.1");
}

void loop() {
  server.handleClient();
  bool calling = millis() < callBannerUntil;
  if (wasCalling && !calling) updateLCD();
  wasCalling = calling;
  if (!calling && missingCount > 1 && millis() - lastScroll >= 2200) {
    lastScroll = millis();
    scrollIndex = (scrollIndex + 1) % missingCount;
    printLine(1, "Miss:" + missingItems[scrollIndex]);
  }
}