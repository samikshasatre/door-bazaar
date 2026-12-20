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

const char WEBSITE_HTML[] PROGMEM = R"DBWEBSITE(
<!doctype html>
<html lang="en">
<head>
<meta charset="utf-8"><meta name="viewport" content="width=device-width,initial-scale=1,viewport-fit=cover"><meta name="theme-color" content="#3157d5"><link rel="manifest" href="./manifest.webmanifest"><link rel="icon" href="./icon.svg" type="image/svg+xml">
<title>Door Bazaar Checklist — Mobile</title>
<style>
:root{--blue:#3157d5;--blue2:#eaf0ff;--ink:#172033;--muted:#697386;--bg:#f4f6fb;--card:#fff;--line:#e7eaf1;--green:#16834a;--amber:#9a5b00;--shadow:0 8px 24px #26365b0c}*{box-sizing:border-box}body{margin:0;background:var(--bg);color:var(--ink);font:15px/1.45 system-ui,-apple-system,BlinkMacSystemFont,"Segoe UI",sans-serif;padding-bottom:88px}button,input,select,textarea{font:inherit}button{cursor:pointer}.top{background:linear-gradient(135deg,#233d9c,#5273ed);color:#fff;padding:20px 18px 25px;border-radius:0 0 26px 26px}.toprow{display:flex;align-items:center;justify-content:space-between;max-width:650px;margin:auto}.brand{font-size:12px;letter-spacing:1.2px;font-weight:800;opacity:.96}.tagline{font-size:10px;letter-spacing:1.5px;font-weight:800;margin-top:4px;color:#dce5ff}.avatar{height:38px;width:38px;border-radius:50%;background:#ffffff25;display:grid;place-items:center;font-weight:800}.top h1{font-size:25px;margin:17px 0 3px}.top p{margin:0;color:#e5eaff;font-size:13px}.wrap{max-width:650px;margin:auto;padding:0 15px}.datebar{display:flex;align-items:center;justify-content:space-between;margin:18px 0 12px}.datebar h2{font-size:17px;margin:0}.datebar input{max-width:145px;border:1px solid var(--line);border-radius:10px;padding:8px;background:white;color:var(--ink)}.card{background:var(--card);border:1px solid var(--line);border-radius:18px;padding:16px;margin:12px 0;box-shadow:var(--shadow)}.card h3{font-size:16px;margin:0 0 4px}.muted{color:var(--muted);font-size:13px}.subjectchips{display:flex;gap:7px;flex-wrap:wrap;margin-top:12px}.chip{background:var(--blue2);color:#2946ae;border-radius:30px;padding:6px 10px;font-size:12px;font-weight:700}.progresshead{display:flex;justify-content:space-between;align-items:center;margin:12px 0 8px}.progresshead strong{font-size:14px}.percent{color:var(--green);font-weight:800}.bar{height:9px;border-radius:20px;background:#edf0f5;overflow:hidden}.bar span{display:block;height:100%;background:#20a05b;border-radius:20px;width:0;transition:width .2s}.sectiontitle{display:flex;justify-content:space-between;align-items:center;margin:20px 2px 8px}.sectiontitle h3{margin:0;font-size:17px}.count{font-size:12px;color:var(--muted)}.checkrow{display:flex;align-items:center;gap:12px;padding:13px 0;border-bottom:1px solid var(--line)}.checkrow:last-child{border:0;padding-bottom:2px}.checkrow input{width:21px;height:21px;accent-color:var(--green);flex:none}.checkrow label{flex:1;font-weight:600}.checkrow.done label{text-decoration:line-through;color:#929aaa}.itemtag{font-size:10px;color:var(--muted);font-weight:500;display:block}.btn{border:0;border-radius:12px;padding:11px 14px;font-weight:750}.primary{background:var(--blue);color:white}.secondary{background:var(--blue2);color:#2946ae}.ghost{background:#f1f3f8;color:#39445a}.btnrow{display:flex;gap:8px;flex-wrap:wrap;margin-top:13px}.lcd{background:#17271d;color:#b8f7a8;border-radius:14px;padding:14px;font:13px/1.5 ui-monospace,monospace;margin-top:10px}.lcd strong{display:block;font-size:19px;letter-spacing:.5px}.field{display:grid;gap:6px;margin:12px 0}.field label{font-size:13px;font-weight:700}.field input,.field select,.field textarea{width:100%;padding:12px;border:1px solid #d8deea;border-radius:11px;background:#fff;color:var(--ink)}.days{display:flex;gap:6px;overflow:auto;padding:3px 0 8px}.daybtn{border:1px solid var(--line);background:#fff;border-radius:10px;padding:9px 13px;white-space:nowrap;color:var(--muted)}.daybtn.active{background:var(--blue2);color:#2946ae;border-color:#b8c7ff;font-weight:800}.rowinput{display:grid;grid-template-columns:1fr auto;gap:8px;align-items:center;margin:9px 0}.remove{border:0;background:#fff0ed;color:#b42318;border-radius:9px;padding:10px}.notice{background:#fff8e8;border:1px solid #f1d89d;border-radius:12px;padding:12px;color:#80520a;font-size:12px;margin:12px 0}.nav{position:fixed;z-index:5;bottom:0;left:0;right:0;background:#ffffffef;backdrop-filter:blur(12px);border-top:1px solid var(--line);padding:8px 10px calc(8px + env(safe-area-inset-bottom));display:grid;grid-template-columns:repeat(3,1fr);gap:5px}.nav button{border:0;background:transparent;color:#7a8496;padding:6px 2px;border-radius:11px;font-size:11px;font-weight:700;display:grid;justify-items:center;gap:3px}.nav button span{font-size:20px;line-height:1.1}.nav button.active{color:var(--blue);background:var(--blue2)}.panel.hidden{display:none}.empty{text-align:center;padding:22px;color:var(--muted);font-size:13px}.smallnote{font-size:11px;color:var(--muted);text-align:center;padding:12px 8px 22px}.uploadbox{border:1.5px dashed #b9c6e8;border-radius:13px;padding:14px;background:#f8faff}.uploadbox input{font-size:12px}.hide{display:none!important}@media(min-width:700px){body{padding-bottom:20px}.top{border-radius:0 0 28px 28px}.nav{position:static;max-width:650px;margin:0 auto 20px;border:1px solid var(--line);border-radius:15px}.wrap{padding:0 20px}}

.call-overlay{position:fixed;inset:0;z-index:50;background:linear-gradient(160deg,#14245e,#3157d5 65%,#5273ed);color:white;display:grid;place-items:center;padding:24px}.call-content{width:min(100%,420px);text-align:center}.call-brand{font-size:12px;letter-spacing:1.5px;font-weight:800;opacity:.9}.call-avatar{width:104px;height:104px;border-radius:50%;margin:42px auto 20px;background:#ffffff20;display:grid;place-items:center;font-size:48px;border:1px solid #ffffff50}.call-content h2{font-size:25px;margin:10px 0}.call-content p{color:#e2e9ff}.call-state{margin-top:32px;font-weight:700;animation:callpulse 1.3s infinite}.call-actions{display:flex;justify-content:center;gap:28px;margin-top:55px}.call-actions button{border:0;border-radius:50px;padding:15px 20px;color:white;font-weight:800;min-width:120px}.call-reject{background:#d93c50}.call-answer{background:#16834a}@keyframes callpulse{50%{opacity:.45}}

</style></head>
<body>
<header class="top"><div class="toprow"><div><div class="brand">DOOR BAZAAR CHECKLIST</div><div class="tagline">PACK SMART. GO SMART.</div></div><div class="avatar" id="avatar">S</div></div><div class="wrap" style="padding:0"><h1>Good evening! 👋</h1><p>Let's get tomorrow's school bag ready.</p></div></header>
<div class="wrap">
<section id="home" class="panel">
 <div class="datebar"><h2>🎒 Packing checklist</h2><input id="datePick" type="date" aria-label="Choose packing date"></div>
 <div class="card"><div><h3 id="dayHeading">Tomorrow's subjects</h3><div class="muted">Your timetable creates this checklist automatically.</div></div><div id="subjects" class="subjectchips"></div><div class="progresshead"><strong id="progressText">0 of 0 items packed</strong><span id="percent" class="percent">0%</span></div><div class="bar"><span id="progressBar"></span></div><div id="checklist"></div><div class="btnrow"><button class="btn secondary" id="reset">Reset ticks</button><button class="btn ghost" id="share">Share checklist</button></div></div>

 <div class="card" id="voiceReminderCard">
  <h3>🔔 Parent voice reminder</h3>
  <p class="muted">Announce today's missing items in English + Hindi using your device voice. No paid API needed.</p>
  <div class="field"><label for="studentName">Student name</label><input id="studentName" type="text" maxlength="50" placeholder="e.g. Aarav"></div>
  <div class="btnrow">
   <button class="btn primary" id="startVoiceReminder">☎ Start voice reminder</button>
   <button class="btn secondary" id="notifyParent">🔔 Send test notification</button>
  </div>
  <p class="muted" id="voiceStatus" aria-live="polite">Ready to announce using your browser's built-in voice.</p>
  <div id="voiceAudio" class="hide">
   <div class="field"><label>English announcement</label><p class="muted" id="englishAnnouncement"></p></div>
   <div class="field"><label>Hindi announcement</label><p class="muted" id="hindiAnnouncement" lang="hi"></p></div>
  </div>
 </div>

 <div class="card"><h3>Door Bazaar Checklist display</h3><p class="muted">Preview of what your doorway LCD will show.</p><div class="lcd"><span>DOOR BAZAAR</span><strong id="lcd1">PACKED: 0/0</strong><span id="lcd2">Add your timetable</span></div></div>
 <div class="notice"><span id="deviceConnection">Checking NodeMCU connection…</span><br>Connect both phones to the NodeMCU Wi-Fi network <b>DoorBazar</b>. Keep the parent receiver page open at <b>192.168.4.1/parent</b> to receive in-app calls and English + Hindi announcements.</div>
 </section>
 <section id="timetable" class="panel hidden">
  <div class="card"><h3>📅 My weekly timetable</h3><p class="muted">Choose a day and add the subjects you have at school.</p><div id="days" class="days"></div><div id="subjectsEdit"></div><div class="btnrow"><button class="btn secondary" id="addSubject">＋ Add subject</button><button class="btn primary" id="saveTimetable">Save timetable</button></div><p id="timetableMsg" class="muted" aria-live="polite"></p></div>
  <div class="card"><h3>Upload timetable photo</h3><p class="muted">Keep a photo of your school timetable here for reference. Photo-to-timetable reading will be added later.</p><div class="uploadbox"><input type="file" id="timetablePhoto" accept="image/*"><p id="photoMsg" class="muted">No photo selected.</p></div></div>
 </section>
 <section id="setup" class="panel hidden">
  <div class="card"><h3>📚 Books for each subject</h3><p class="muted">Enter the books and notebooks needed for each subject, separated by commas.</p><div id="mappings"></div><div class="btnrow"><button class="btn secondary" id="addMapping">＋ Add subject</button><button class="btn primary" id="saveMappings">Save book list</button></div></div>
  <div class="card"><h3>🎒 Everyday essentials</h3><p class="muted">These appear every school day.</p><div class="field"><label for="essentials">Items (separate with commas)</label><textarea id="essentials" rows="3" placeholder="ID card, Water bottle, Lunch box"></textarea></div><button class="btn primary" id="saveEssentials">Save essentials</button><p id="setupMsg" class="muted"></p></div>
  <div class="card"><h3>👨‍👩‍👧 Parent reminders</h3><p class="muted">Set preferred reminder times. Actual phone calls will need parent consent and a connected calling service.</p><div class="field"><label for="parentPhone">Parent mobile number</label><input id="parentPhone" type="tel" placeholder="e.g. 9876543210" inputmode="tel"></div><div class="field"><label for="eveningTime">Evening packing reminder</label><input id="eveningTime" type="time" value="19:00"></div><div class="field"><label for="nightTime">Missing-items follow-up</label><input id="nightTime" type="time" value="21:00"></div><button class="btn primary" id="saveReminders">Save reminder preferences</button><p id="reminderMsg" class="muted"></p></div>
 </section>
 <div class="smallnote">Door Bazaar Checklist • Mobile-first prototype • Data stays in this browser</div>
</div>

<div id="incomingCall" class="call-overlay hide" role="dialog" aria-modal="true" aria-labelledby="callTitle">
 <div class="call-content">
  <div class="call-brand">DOOR BAZAAR CHECKLIST</div>
  <div class="call-avatar">🎒</div>
  <h2 id="callTitle">Incoming voice reminder</h2>
  <p id="callSubtitle">Your child's school bag reminder</p>
  <p class="call-state" id="callState">Door Bazaar is calling…</p>
  <div class="call-actions">
   <button class="call-reject" id="rejectCall">✕ Reject</button>
   <button class="call-answer" id="answerCall">☎ Answer</button>
  </div>
 </div>
</div>

<nav class="nav" aria-label="Main navigation"><button class="active" data-page="home"><span>☑</span>Checklist</button><button data-page="timetable"><span>🗓</span>Timetable</button><button data-page="setup"><span>⚙</span>Setup</button></nav>
<script>
const DAYS=['Monday','Tuesday','Wednesday','Thursday','Friday','Saturday','Sunday'];
const DEFAULT={timetable:{Monday:['Maths','Science','English'],Tuesday:['English','History'],Wednesday:['Maths','Computer'],Thursday:['Science','Geography'],Friday:['Maths','English'],Saturday:['Science','Computer'],Sunday:[]},mappings:{Maths:['Maths textbook','Maths notebook'],Science:['Science textbook','Science notebook'],English:['English textbook','English notebook'],History:['History textbook'],Computer:['Computer notebook'],Geography:['Geography textbook']},essentials:['School ID card','Water bottle','Lunch box'],ticks:{},reminders:{phone:'',evening:'19:00',night:'21:00'}};
const $=id=>document.getElementById(id);let data;try{data=JSON.parse(localStorage.getItem('dbp-mobile-data'))||DEFAULT}catch(e){data=structuredClone(DEFAULT)};let editDay='Monday';
function persist(){localStorage.setItem('dbp-mobile-data',JSON.stringify(data))}function esc(s){return String(s).replace(/[&<>"']/g,c=>({'&':'&amp;','<':'&lt;','>':'&gt;','"':'&quot;',"'":'&#39;'}[c]))}function attr(s){return esc(s)}
function isoToday(){let d=new Date();return new Date(d.getTime()-d.getTimezoneOffset()*60000).toISOString().slice(0,10)}function dayOf(v){return DAYS[(new Date(v+'T12:00:00').getDay()+6)%7]}function itemsFor(v){let all=[...data.essentials];(data.timetable[dayOf(v)]||[]).forEach(s=>(data.mappings[s]||[s+' book']).forEach(x=>all.push(x)));return [...new Set(all)]}
// NodeMCU is the local hub. When this page is served by ESP8266, same-origin requests are used.
const NODEMCU_BASE = (location.hostname === '192.168.4.1' || location.hostname === '192.168.4.2') ? '' : 'http://192.168.4.1';
async function syncChecklistToNodeMCU(date,items,ticks){
 const packed=items.filter(x=>ticks.includes(x));
 const missing=items.filter(x=>!ticks.includes(x));
 const params=new URLSearchParams({day:dayOf(date).slice(0,3),packed:String(packed.length),total:String(items.length),missing:missing.join(',')});
 try{
  await fetch(`${NODEMCU_BASE}/update?${params.toString()}`,{method:'GET',cache:'no-store'});
  const el=$('deviceConnection'); if(el) el.textContent='✓ Connected to NodeMCU. LCD updates are live.';
 }catch(error){
  const el=$('deviceConnection'); if(el) el.textContent='⚠ NodeMCU not reachable. Connect this device to DoorBazar Wi-Fi and open 192.168.4.1.';
 }
}
async function sendManualParentCall(){
 const s=currentPackingSummary();
 const params=new URLSearchParams({type:'reminder'});
 try{
  const response=await fetch(`${NODEMCU_BASE}/call?${params.toString()}`,{cache:'no-store'});
  if(!response.ok) throw new Error('NodeMCU did not accept the call request');
  $('voiceStatus').textContent='Parent app alerted. Keep the parent receiver page open.';
 }catch(e){$('voiceStatus').textContent='Could not reach NodeMCU. Connect to DoorBazar Wi-Fi first.';}
}
function renderHome(){let v=$('datePick').value||isoToday(),day=dayOf(v),subs=data.timetable[day]||[],items=itemsFor(v),ticks=data.ticks[v]||[];$('dayHeading').textContent=day+"'s subjects";$('subjects').innerHTML=subs.length?subs.map(s=>`<span class="chip">${esc(s)}</span>`).join(''):'<span class="muted">No subjects added for this day.</span>';$('checklist').innerHTML=items.length?items.map(it=>`<div class="checkrow ${ticks.includes(it)?'done':''}"><input type="checkbox" data-item="${attr(it)}" id="i-${encodeURIComponent(it)}" ${ticks.includes(it)?'checked':''}><label for="i-${encodeURIComponent(it)}">${esc(it)}</label></div>`).join(''):'<div class="empty">Add subjects in Timetable to create your checklist.</div>';$('checklist').querySelectorAll('input').forEach(c=>c.onchange=()=>{let a=data.ticks[v]||[];data.ticks[v]=c.checked?[...new Set([...a,c.dataset.item])]:a.filter(x=>x!==c.dataset.item);persist();renderHome()});let n=items.filter(x=>ticks.includes(x)).length,p=items.length?Math.round(n/items.length*100):0;$('progressText').textContent=`${n} of ${items.length} items packed`;$('percent').textContent=p+'%';$('progressBar').style.width=p+'%';$('lcd1').textContent=`PACKED: ${n}/${items.length}`;$('lcd2').textContent=n===items.length&&items.length?'All items ready!':items.length?`Missing: ${items.length-n} items`:'Add your timetable';syncChecklistToNodeMCU(v,items,ticks)}
function renderDays(){$('days').innerHTML=DAYS.map(d=>`<button class="daybtn ${d===editDay?'active':''}" data-day="${d}">${d.slice(0,3)}</button>`).join('');$('days').querySelectorAll('button').forEach(b=>b.onclick=()=>{readDayRows();editDay=b.dataset.day;renderDays();renderSubjectRows()})}
function renderSubjectRows(){$('subjectsEdit').innerHTML=(data.timetable[editDay]||[]).map((s,i)=>`<div class="rowinput"><div class="field" style="margin:0"><label>Subject ${i+1}</label><input class="subinput" value="${attr(s)}" placeholder="e.g. Mathematics"></div><button class="remove" data-remove="${i}" aria-label="Remove subject">✕</button></div>`).join('')||'<div class="empty">No subjects yet. Add one below.</div>';$('subjectsEdit').querySelectorAll('[data-remove]').forEach(b=>b.onclick=()=>{readDayRows();data.timetable[editDay].splice(+b.dataset.remove,1);renderSubjectRows()})}
function readDayRows(){if(!$('subjectsEdit'))return;let els=[...$('subjectsEdit').querySelectorAll('.subinput')];if(els.length||$('subjectsEdit').textContent.includes('No subjects'))data.timetable[editDay]=els.map(x=>x.value.trim()).filter(Boolean)}
function renderMappings(){let entries=Object.entries(data.mappings);$('mappings').innerHTML=entries.map(([k,v],i)=>`<div class="card" style="padding:12px;margin:10px 0;box-shadow:none"><div class="field"><label>Subject</label><input class="map-sub" value="${attr(k)}" placeholder="Subject name"></div><div class="field"><label>Books and notebooks</label><input class="map-items" value="${attr(v.join(', '))}" placeholder="Textbook, notebook"></div><button class="remove" data-mapremove="${i}">Remove subject</button></div>`).join('');$('essentials').value=data.essentials.join(', ');$('mappings').querySelectorAll('[data-mapremove]').forEach(b=>b.onclick=()=>{let a=readMapRows();a.splice(+b.dataset.mapremove,1);data.mappings=Object.fromEntries(a);renderMappings()})}
function readMapRows(){return [...$('mappings').querySelectorAll('.card')].map(r=>[r.querySelector('.map-sub').value.trim(),r.querySelector('.map-items').value.split(',').map(x=>x.trim()).filter(Boolean)]).filter(x=>x[0]).map(([k,v])=>[k,v.length?v:[k+' book']])}
function showPage(id){document.querySelectorAll('.panel').forEach(p=>p.classList.toggle('hidden',p.id!==id));document.querySelectorAll('.nav button').forEach(b=>b.classList.toggle('active',b.dataset.page===id));if(id==='timetable'){renderDays();renderSubjectRows()}if(id==='setup'){renderMappings();$('parentPhone').value=data.reminders.phone||'';$('eveningTime').value=data.reminders.evening||'19:00';$('nightTime').value=data.reminders.night||'21:00'}}
document.querySelectorAll('.nav button').forEach(b=>b.onclick=()=>showPage(b.dataset.page));$('datePick').value=isoToday();$('datePick').onchange=renderHome;$('reset').onclick=()=>{data.ticks[$('datePick').value]=[];persist();renderHome()};$('share').onclick=async()=>{let v=$('datePick').value,items=itemsFor(v),ticks=data.ticks[v]||[],txt=`Door Bazaar Checklist — ${dayOf(v)}\nPacked: ${items.filter(x=>ticks.includes(x)).join(', ')||'None'}\nMissing: ${items.filter(x=>!ticks.includes(x)).join(', ')||'None'}`;if(navigator.share){try{await navigator.share({title:'School bag checklist',text:txt})}catch(e){}}else if(navigator.clipboard){await navigator.clipboard.writeText(txt);alert('Checklist copied!')}else alert(txt)};
$('addSubject').onclick=()=>{readDayRows();data.timetable[editDay].push('');renderSubjectRows();$('subjectsEdit').lastElementChild?.querySelector('input')?.focus()};$('saveTimetable').onclick=()=>{readDayRows();persist();$('timetableMsg').textContent=editDay+' timetable saved!';renderHome()};$('addMapping').onclick=()=>{let a=readMapRows();a.push(['','']);data.mappings=Object.fromEntries(a);renderMappings();$('mappings').lastElementChild?.querySelector('.map-sub')?.focus()};$('saveMappings').onclick=()=>{data.mappings=Object.fromEntries(readMapRows());persist();$('setupMsg').textContent='Book mappings saved!';renderHome()};$('saveEssentials').onclick=()=>{data.essentials=$('essentials').value.split(',').map(x=>x.trim()).filter(Boolean);persist();$('setupMsg').textContent='Everyday essentials saved!';renderHome()};$('saveReminders').onclick=()=>{data.reminders={phone:$('parentPhone').value.trim(),evening:$('eveningTime').value,night:$('nightTime').value};persist();$('reminderMsg').textContent='Reminder preferences saved on this device. Calls are not active yet.'};$('timetablePhoto').onchange=()=>{$('photoMsg').textContent=$('timetablePhoto').files[0]?.name||'No photo selected.'};
// Door Bazaar browser TTS integration — no ElevenLabs/API/backend required.
let generatedVoice = null;
let speechVoices = [];
function loadSpeechVoices(){
 if(!('speechSynthesis' in window)) return;
 speechVoices=window.speechSynthesis.getVoices();
}
if('speechSynthesis' in window){
 loadSpeechVoices();
 window.speechSynthesis.onvoiceschanged=loadSpeechVoices;
}
function currentPackingSummary(){
 const v=$('datePick').value||isoToday(), items=itemsFor(v), ticks=data.ticks[v]||[];
 return {date:v,day:dayOf(v),items,packedItems:items.filter(x=>ticks.includes(x)),missingItems:items.filter(x=>!ticks.includes(x))};
}
function buildParentAnnouncements(){
 const summary=currentPackingSummary();
 const studentName=($('studentName').value||'your child').trim().slice(0,50);
 if(!summary.items.length){$('voiceStatus').textContent='Add a timetable and essentials first.';return null;}
 const missing=summary.missingItems;
 let englishMessage, hindiMessage;
 if(missing.length){
  englishMessage=`Good morning. This is a Door Bazaar school bag reminder for ${studentName}. ${missing.length} item${missing.length===1?' is':'s are'} still missing: ${missing.join(', ')}. Please remind your child to pack ${missing.length===1?'this item':'these items'} before leaving. Thank you.`;
  hindiMessage=`सुप्रभात। ${studentName} के स्कूल बैग के लिए डोर बाज़ार की ओर से याद दिलाया जा रहा है। ${missing.join(' और ')} अभी बैग में रखना बाकी ${missing.length===1?'है':'हैं'}। कृपया स्कूल जाने से पहले बच्चे को ${missing.length===1?'यह सामान':'ये सभी सामान'} रखने की याद दिलाएं। धन्यवाद।`;
 }else{
  englishMessage=`Good morning. Great job, ${studentName}! The school bag is fully packed. All ${summary.items.length} items are ready. Have a wonderful day at school.`;
  hindiMessage=`सुप्रभात। बहुत अच्छा, ${studentName}! स्कूल बैग पूरी तरह तैयार है। सभी ${summary.items.length} सामान रख लिए गए हैं। आपका स्कूल में दिन शुभ हो।`;
 }
 generatedVoice={englishMessage,hindiMessage};
 $('englishAnnouncement').textContent=englishMessage;
 $('hindiAnnouncement').textContent=hindiMessage;
 $('voiceAudio').classList.remove('hide');
 $('voiceStatus').textContent=missing.length?`${missing.length} item(s) missing. Your English + Hindi voice reminder is ready.`:'Bag is fully packed! A congratulatory reminder is ready.';
 return generatedVoice;
}
function speakText(text, language){
 return new Promise((resolve,reject)=>{
  if(!('speechSynthesis' in window)){reject(new Error('This browser does not support text-to-speech. Try Chrome or Edge.'));return;}
  const utterance=new SpeechSynthesisUtterance(text);
  utterance.lang=language;
  utterance.rate=0.9;
  utterance.pitch=1;
  const prefix=language.toLowerCase().split('-')[0];
  const voice=speechVoices.find(v=>v.lang.toLowerCase()===language.toLowerCase())||speechVoices.find(v=>v.lang.toLowerCase().startsWith(prefix+'-'))||speechVoices.find(v=>v.lang.toLowerCase().startsWith(prefix));
  if(voice) utterance.voice=voice;
  utterance.onend=()=>resolve();
  utterance.onerror=(event)=>reject(new Error(event.error||'Speech playback failed'));
  window.speechSynthesis.speak(utterance);
 });
}
function openIncomingCall(){
 const summary=currentPackingSummary();
 $('callSubtitle').textContent=summary.missingItems.length?`${summary.missingItems.length} item(s) are still missing`:'The school bag is ready!';
 $('callState').textContent='Door Bazaar is calling…';
 $('incomingCall').classList.remove('hide');
}
function closeIncomingCall(){
 $('incomingCall').classList.add('hide');
 if('speechSynthesis' in window) window.speechSynthesis.cancel();
}
$('startVoiceReminder').onclick=async()=>{
 if(!('speechSynthesis' in window)){$('voiceStatus').textContent='Text-to-speech is not supported in this browser. Please use Chrome or Edge.';return;}
 const result=buildParentAnnouncements();
 if(!result)return;
 await sendManualParentCall();
 openIncomingCall();
};
$('rejectCall').onclick=()=>{closeIncomingCall();$('voiceStatus').textContent='Reminder declined. You can start it again whenever you are ready.';};
$('answerCall').onclick=async()=>{
 if(!generatedVoice){closeIncomingCall();return;}
 window.speechSynthesis.cancel();
 $('answerCall').disabled=true;
 try{
  $('callState').textContent='Connected — playing English reminder…';
  await speakText(generatedVoice.englishMessage,'en-IN');
  $('callState').textContent='Playing Hindi reminder…';
  await speakText(generatedVoice.hindiMessage,'hi-IN');
  closeIncomingCall();
  $('voiceStatus').textContent='Announcement completed in English and Hindi.';
 }catch(e){
  $('callState').textContent=e.message+' Check that your device has the required language voice installed.';
  $('voiceStatus').textContent='Voice playback issue: '+e.message;
 }finally{$('answerCall').disabled=false;}
};
$('notifyParent').onclick=async()=>{
 if(!('Notification' in window)){$('voiceStatus').textContent='This browser does not support notifications.';return;}
 let permission=Notification.permission;
 if(permission==='default')permission=await Notification.requestPermission();
 if(permission!=='granted'){$('voiceStatus').textContent='Notification permission was not granted.';return;}
 const s=currentPackingSummary();
 new Notification('Door Bazaar Checklist',{body:s.missingItems.length?`${s.missingItems.length} item(s) still need packing: ${s.missingItems.join(', ')}`:'Great! The school bag is fully packed.',icon:'./icon.svg'});
 $('voiceStatus').textContent='Test notification displayed on this device. Parent-device push setup comes in the next stage.';
};


// Parent phone listens to the NodeMCU and displays the same incoming-call screen.
const IS_PARENT_RECEIVER = location.pathname.toLowerCase().includes('/parent');
let lastRemoteCallId = 0;
function buildRemoteAnnouncements(status){
 const missing=Array.isArray(status.missing)?status.missing:[];
 const studentName=($('studentName')?.value||'your child').trim().slice(0,50);
 let englishMessage,hindiMessage;
 if(missing.length){
  englishMessage=`Door Bazaar reminder for ${studentName}. The following school items are still missing: ${missing.join(', ')}. Please pack them before leaving for school.`;
  hindiMessage=`डोर बाज़ार की ओर से याद दिलाया जा रहा है। ${studentName} के स्कूल बैग में ये सामान रखना बाकी है: ${missing.join(' और ')}। कृपया स्कूल जाने से पहले इन्हें रख लें।`;
 }else{
  englishMessage=`Good news! ${studentName}'s school bag is fully packed. All items are ready.`;
  hindiMessage=`अच्छी खबर! ${studentName} का स्कूल बैग पूरी तरह तैयार है। सभी सामान रख लिए गए हैं।`;
 }
 generatedVoice={englishMessage,hindiMessage};
 $('callSubtitle').textContent=missing.length?`${missing.length} item(s) are still missing`: 'The school bag is ready!';
 $('callState').textContent='Door Bazaar is calling…';
 $('incomingCall').classList.remove('hide');
}
async function pollNodeMCU(){
 try{
  const response=await fetch(`${NODEMCU_BASE}/status`,{cache:'no-store'});
  if(!response.ok) throw new Error('status unavailable');
  const status=await response.json();
  const el=$('deviceConnection'); if(el) el.textContent='✓ Connected to NodeMCU. LCD and parent receiver are online.';
  if(IS_PARENT_RECEIVER && Number(status.id)>lastRemoteCallId){
   lastRemoteCallId=Number(status.id);
   buildRemoteAnnouncements(status);
  }
 }catch(e){
  const el=$('deviceConnection'); if(el) el.textContent='⚠ Waiting for NodeMCU. Join DoorBazar Wi-Fi, then reload this page.';
 }
}
if(IS_PARENT_RECEIVER){pollNodeMCU();setInterval(pollNodeMCU,1500);}

renderHome();
if('serviceWorker' in navigator && location.protocol!=='file:' && !location.hostname.startsWith('192.168.4.')){navigator.serviceWorker.register('./sw.js').catch(err=>console.warn('Service worker registration failed',err));}
</script></body></html>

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
  WiFi.softAPConfig(IPAddress(192,168,4,1), IPAddress(192,168,4,1), IPAddress(255,255,255,0));
  bool apStarted = WiFi.softAP(AP_SSID, AP_PASS);
  Serial.println();
  Serial.println("===== DOOR BAZAAR NODEMCU =====");
  Serial.print("Access point: "); Serial.println(apStarted ? "STARTED" : "FAILED");
  Serial.print("Wi-Fi name: "); Serial.println(AP_SSID);
  Serial.print("Wi-Fi password: "); Serial.println(AP_PASS);
  Serial.print("Open student app: http://"); Serial.println(WiFi.softAPIP());
  Serial.print("Open parent app:  http://"); Serial.print(WiFi.softAPIP()); Serial.println("/parent");

  server.on("/", HTTP_GET, sendWebsite);
  server.on("/parent", HTTP_GET, sendWebsite);
  server.on("/update", HTTP_OPTIONS, [](){ addCorsHeaders(); server.send(204); });
  server.on("/status", HTTP_OPTIONS, [](){ addCorsHeaders(); server.send(204); });
  server.on("/call", HTTP_OPTIONS, [](){ addCorsHeaders(); server.send(204); });

  server.on("/update", HTTP_GET, [](){
    if (server.hasArg("day")) currentDay = server.arg("day").substring(0,3);
    if (server.hasArg("packed")) packedCount = server.arg("packed").toInt();
    if (server.hasArg("total")) totalCount = server.arg("total").toInt();
    if (server.hasArg("missing")) parseMissing(server.arg("missing"));

    String signature = "";
    for (int i=0; i<missingCount; i++) signature += missingItems[i] + "|";
    if (missingCount > 0 && signature != lastAlertSignature) {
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
      ",\"type\":\"" + jsonEscape(callType) +
      "\",\"day\":\"" + jsonEscape(currentDay) +
      "\",\"packed\":" + String(packedCount) +
      ",\"total\":" + String(totalCount) +
      ",\"missing\":[";
    for (int i=0; i<missingCount; i++) {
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
