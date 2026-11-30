#pragma once

// Static assets are streamed from flash; all view state lives in the browser.
static const char overviewCSS[] FLASHPROG = R"====(
<style>
.tabnav button.active{color:#2c66b3}html.dark-mode .tabnav button.active{color:#6aa9ff}
.hp-filters{display:flex;flex-wrap:wrap;gap:12px;align-items:end;padding:14px 16px}.hp-filters label{display:flex;flex-direction:column;gap:4px;font-size:12px}.hp-filters label:first-child{flex:1;min-width:170px}.hp-filters input,.hp-filters select{font:inherit;background:var(--bg-surface);color:var(--text-primary);border:1px solid var(--border);border-radius:5px;padding:8px;min-height:44px}.hp-filters output{align-self:center;font-size:12px}.hp-labels{display:flex;flex-wrap:wrap;gap:4px;margin-top:5px}.hp-labels span{font-size:10px;padding:2px 5px;background:var(--bg-elevated);border:1px solid var(--border);border-radius:4px;color:var(--text-primary)}#Heatpump table{table-layout:fixed}#Heatpump th:first-child{width:75px}#Heatpump td{overflow-wrap:anywhere}#Heatpump tr[hidden]{display:none}.hp-note{padding:12px 16px;color:var(--text-secondary);font-size:12px}.hp-status{margin:12px 0;padding:10px;border-left:3px solid var(--accent);background:var(--bg-elevated)}.ov-head{display:flex;flex-wrap:wrap;gap:12px;align-items:center;margin:16px 0}.ov-head h2{margin-right:auto;font-size:20px}.ov-metrics,.ov-zones{display:grid;grid-template-columns:repeat(4,1fr);gap:12px}.ov-zones{grid-template-columns:repeat(3,1fr);margin:14px 0}.ov-box,.ov-hydraulic{padding:16px;border:1px solid var(--border);border-radius:8px;background:var(--bg-surface)}.ov-box h3,.ov-hydraulic h3{font-size:14px;margin-bottom:12px}.ov-number{display:block;font-size:27px;font-weight:600}.ov-label,.ov-note{font-size:12px;color:var(--text-secondary)}.ov-hydraulic{margin-top:14px}.ov-flow{display:grid;grid-template-columns:1fr 1.4fr 1fr;gap:20px;align-items:center}.ov-machine{padding:20px;border:2px solid var(--border);border-radius:6px;text-align:center}.ov-machine b{display:block}.ov-pipe{display:flex;justify-content:space-between;gap:8px;border-bottom:3px solid var(--orange);padding:8px 0}.ov-return{border-color:var(--accent);margin-top:12px}.ov-valve{border-left:3px solid var(--orange);padding:12px}.ov-valve b{display:block}.ov-pair{display:flex;flex-wrap:wrap;gap:22px}.ov-pair b{display:block;font-size:23px}.ov-note{margin-top:12px}.hp-filters :focus-visible{outline:3px solid var(--accent);outline-offset:2px}
@media(max-width:650px){.hp-filters label:first-child{flex-basis:100%}.hp-filters label{flex:1 1 40%;min-width:0}.hp-filters select{width:100%}#Heatpump th:first-child{width:54px}#Heatpump th,#Heatpump td{padding:9px 5px;font-size:11px}.ov-metrics{grid-template-columns:repeat(2,1fr)}.ov-zones,.ov-flow{grid-template-columns:1fr}.ov-machine{padding:12px}.ov-pair{gap:30px}}
@media(prefers-reduced-motion:reduce){#Heatpump .update-effect{animation:none}}
</style>
)====";

static const char overviewBody[] FLASHPROG = R"====(
<div id='Overview' class='tab-pane'>
<div class='ov-head'><h2>Overview</h2><b id='ov-mode'>Waiting for data</b></div>
<p id='ov-status' class='hp-status' role='status'>Loading heat pump values…</p>
<div class='ov-metrics'>
<div class='ov-box'><span class='ov-label'>Compressor</span><strong class='ov-number'><span data-ov='8'>—</span> Hz</strong><span class='ov-label'>Inverter frequency</span></div>
<div class='ov-box'><span class='ov-label'>Outside</span><strong class='ov-number'><span data-ov='14'>—</span> °C</strong><span class='ov-label'>Outdoor sensor</span></div>
<div class='ov-box'><span class='ov-label'>Water flow</span><strong class='ov-number'><span data-ov='1'>—</span> L/min</strong><span class='ov-label'>Pump flow rate</span></div>
<div class='ov-box'><span class='ov-label'>ΔT water</span><strong class='ov-number'><span id='ov-delta'>—</span> K</strong><span class='ov-label'>Outlet − return</span></div>
</div>
<section class='ov-hydraulic' aria-label='Simplified hydraulic overview'><h3>Heat pump → water circuit</h3><div class='ov-flow'>
<div class='ov-machine'><span class='ov-label'>HEAT PUMP</span><b id='ov-machine'>—</b></div>
<div><div class='ov-pipe'><span>Outlet →</span><b><span data-ov='6'>—</span> °C</b></div><span class='ov-label'>Target <span data-ov='7'>—</span> °C</span><div class='ov-pipe ov-return'><span>← Return</span><b><span data-ov='5'>—</span> °C</b></div></div>
<div class='ov-valve'><span class='ov-label'>3-WAY VALVE</span><b id='ov-valve'>—</b><span class='ov-label'>Reported valve state</span></div>
</div></section>
<div class='ov-zones'>
<section class='ov-box'><h3>Heating circuit 1</h3><div class='ov-pair'><div><span class='ov-label'>WATER ACTUAL</span><b><span data-ov='36'>—</span> °C</b></div><div><span class='ov-label'>WATER TARGET</span><b><span data-ov='42'>—</span> °C</b></div></div><p class='ov-note' id='ov-zone1'>—</p></section>
<section class='ov-box'><h3>Heating circuit 2</h3><div class='ov-pair'><div><span class='ov-label'>WATER ACTUAL</span><b><span data-ov='37'>—</span> °C</b></div><div><span class='ov-label'>WATER TARGET</span><b><span data-ov='43'>—</span> °C</b></div></div><p class='ov-note' id='ov-zone2'>—</p></section>
<section class='ov-box'><h3>Domestic hot water</h3><div class='ov-pair'><div><span class='ov-label'>TANK ACTUAL</span><b><span data-ov='10'>—</span> °C</b></div><div><span class='ov-label'>TANK TARGET</span><b><span data-ov='9'>—</span> °C</b></div></div><p class='ov-note' id='ov-dhw'>—</p></section>
</div><p class='ov-note'>Read-only · Reported heat pump values. Unavailable readings show —. Diagram shows function, not installation piping.</p>
</div>
)====";

static const char overviewJS[] FLASHPROG = R"====(
<script>
var hpRows=[],hpValues={},hpPending={},hpLoading=true,hpError=false,hpAge=-1,hpAgeAt=0,hpTimeout=60,hpConnected=false,hpRender=0,hpSocketOpened=false,hpStatusRevision=0;
var ovTopics=[0,1,4,5,6,7,8,9,10,14,20,26,36,37,42,43,94,100];
function hpText(id,value){var e=document.getElementById(id);if(e&&e.textContent!==String(value))e.textContent=value;}
function hpMeta(topic){var m=/^(TOP|XTOP|OPT)(\d+)$/.exec(topic);return m&&topicMeta[m[1]]?parseInt(topicMeta[m[1]].charAt(Number(m[2])),32)||0:0;}
function hpLabels(cell,meta){var box=document.createElement('div');box.className='hp-labels';[[1,'Actual value'],[2,'Target value'],[4,'Parameter']].forEach(function(t){if(meta&t[0]){var e=document.createElement('span');e.textContent=t[1];box.appendChild(e);}});var level=meta>>3;if(level){var e=document.createElement('span');e.textContent=['','Basic','Advanced','Expert'][level];box.appendChild(e);}else{var e=document.createElement('span');e.textContent='Unclassified';box.appendChild(e);}cell.appendChild(box);}
function filterHeatpump(){var q=document.getElementById('hpSearch').value.trim().toLowerCase(),type=Number(document.getElementById('hpType').value),level=Number(document.getElementById('hpLevel').value),n=0;hpRows.forEach(function(r){var show=r.search.indexOf(q)!==-1&&(!type||(r.meta&type))&&(!level||(r.meta>>3)===level);r.row.hidden=!show;if(show)n++;});hpText('hpCount',n+' / '+hpRows.length+' topics');document.getElementById('hpNoMatch').hidden=hpLoading||hpError||n!==0;}
function resetHeatpump(){['hpSearch','hpType','hpLevel'].forEach(function(id){document.getElementById(id).value='';});filterHeatpump();}
function hpStatus(s){hpAge=Number(s.age);hpTimeout=Number(s.timeout)||60;hpAgeAt=performance.now();hpStatusRevision++;hpSchedule();}
function hpConnection(connected){hpConnected=connected;hpSchedule();}
function hpValue(topic,value,description){var nr=/^TOP(\d+)$/.exec(topic);if(nr&&ovTopics.indexOf(Number(nr[1]))!==-1){hpValues[nr[1]]={value:value,description:description};hpSchedule();}}
function hpLive(item){if(hpLoading)hpPending[item.topic]=item;hpValue(item.topic,item.value,item.description);}
function hpSchedule(){if(!hpRender)hpRender=requestAnimationFrame(function(){hpRender=0;if(document.getElementById('Overview').classList.contains('active'))renderOverview();});}
function ovNumber(n){var t=hpValues[n];if((n===9||n===10)&&hpValues[100]&&Number(hpValues[100].value)===0)return null;if(hpAge<0||!t||t.value===null||t.value===''||String(t.description).toLowerCase()==='unknown')return null;var v=Number(t.value);return Number.isFinite(v)&&v!==-128?v:null;}
function ovDescription(n){var t=hpValues[n];return ovNumber(n)===null?'—':t.description;}
function renderOverview(){document.querySelectorAll('[data-ov]').forEach(function(e){var v=ovNumber(Number(e.dataset.ov));var text=v===null?'—':String(Math.round(v*100)/100);if(e.textContent!==text)e.textContent=text;});var outlet=ovNumber(6),inlet=ovNumber(5);hpText('ov-delta',outlet===null||inlet===null?'—':(outlet-inlet).toFixed(1));var mode=hpAge<0?'Waiting for data':ovNumber(26)===1?'Defrosting':ovNumber(0)===0?'Off':ovDescription(4);hpText('ov-mode',mode);hpText('ov-machine',mode);hpText('ov-valve',ovNumber(20)===0?'Space heating':ovNumber(20)===1?'Domestic hot water':'—');var zones=ovNumber(94);[1,2].forEach(function(n){var available=ovNumber(n===1?36:37)!==null;hpText('ov-zone'+n,!available?'Water sensor unavailable':zones===null?'Zone selection unavailable':zones===2||zones===n-1?'Selected zone':'Zone not selected');});hpText('ov-dhw',ovNumber(100)===0?'Tank not installed':ovNumber(20)===1?'Valve directed to tank':ovNumber(10)===null?'Tank sensor unavailable':'Valve not directed to tank');var age=hpAge<0?-1:Math.floor(hpAge+(performance.now()-hpAgeAt)/1000);var status=hpError?'Could not load values. Reload this page to retry.':hpLoading?'Loading heat pump values…':!hpConnected?'Device connection lost. Displayed values may be stale.':age<0?'No heat pump data received. Check the heat pump connection.':age>hpTimeout?'Heat pump data is stale. Last received '+age+' s ago.':'Heat pump data received '+age+' s ago.';hpText('ov-status',status);}
function hpSnapshot(d,revision){var body=document.getElementById('heishavalues');body.textContent='';hpRows=[];hpValues={};if(revision===hpStatusRevision)hpStatus(d.heatpumpStatus);['heatpump','heatpump extra','heatpump optional'].forEach(function(key){(d[key]||[]).forEach(function(item){if(key==='heatpump'&&hpAge<0)item.Value='—';var pending=hpPending[item.Topic];if(pending){item.Value=pending.value;item.Description=pending.description;}var row=buildRow(item,'Topic');var meta=hpMeta(item.Topic);hpLabels(row.querySelector('[data-name]'),meta);body.appendChild(row);hpRows.push({row:row,meta:meta,search:(item.Topic+' '+item.Name+' '+item.Name.replace(/_/g,' ')).toLowerCase()});hpValue(item.Topic,item.Value,item.Description);});});hpPending={};hpLoading=false;hpError=false;hpText('hpMeta',hpAge<0?'No heat pump data':'Reported values');filterHeatpump();hpSchedule();}
document.addEventListener('DOMContentLoaded',function(){['hpSearch','hpType','hpLevel'].forEach(function(id){document.getElementById(id).addEventListener('input',filterHeatpump);});setInterval(hpSchedule,1000);});
</script>
)====";
