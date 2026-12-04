const fields = [
  {id:101,name:"NorthField",crop:"Wheat",moisture:12,temp:31,health:"Critical"},
  {id:102,name:"EastField",crop:"Rice",moisture:48,temp:29,health:"Healthy"},
  {id:103,name:"SouthField",crop:"Cotton",moisture:22,temp:37,health:"Warning"},
  {id:104,name:"WestField",crop:"Maize",moisture:33,temp:34,health:"Healthy"},
  {id:105,name:"CanalField",crop:"Wheat",moisture:18,temp:36,health:"Warning"},
  {id:106,name:"OrchardField",crop:"Maize",moisture:28,temp:33,health:"Healthy"},
  {id:107,name:"RiverField",crop:"Rice",moisture:52,temp:30,health:"Healthy"},
  {id:108,name:"HillField",crop:"Cotton",moisture:9,temp:41,health:"Critical"},
  {id:109,name:"GreenField",crop:"Wheat",moisture:31,temp:27,health:"Healthy"},
  {id:110,name:"DeltaField",crop:"Rice",moisture:44,temp:32,health:"Warning"},
  {id:111,name:"CentralField",crop:"Maize",moisture:24,temp:35,health:"Warning"},
  {id:112,name:"SunriseField",crop:"Cotton",moisture:27,temp:39,health:"Warning"},
  {id:113,name:"ValleyField",crop:"Wheat",moisture:38,temp:26,health:"Healthy"},
  {id:114,name:"GardenField",crop:"Maize",moisture:21,temp:34,health:"Warning"},
  {id:115,name:"BorderField",crop:"Cotton",moisture:16,temp:42,health:"Critical"}
];

const diseaseMap = {
  yellowing:{disease:"Possible nutrient deficiency",advice:"Check soil nutrients and crop water condition.",bucket:4},
  brownspots:{disease:"Possible leaf spot disease",advice:"Inspect affected leaves and confirm with crop-specific guidance.",bucket:2},
  wilting:{disease:"Possible water stress or root problem",advice:"Check soil moisture and inspect roots.",bucket:7},
  whitepatches:{disease:"Possible powdery mildew",advice:"Improve airflow and confirm disease before treatment.",bucket:1},
  stuntedgrowth:{disease:"Possible nutrient or root issue",advice:"Check nutrients, soil condition and crop growth stage.",bucket:4}
};

let irrigationQueue = [];
const alerts = [
  {priority:10,field:108,message:"Critical low soil moisture"},
  {priority:9,field:115,message:"Extreme temperature stress"},
  {priority:7,field:110,message:"High humidity disease risk"}
];

const pageTitles = {
  dashboard:"Dashboard",fields:"Field Management",trees:"Field Search",
  disease:"Disease Check",alerts:"Alerts",irrigation:"Irrigation",
  network:"Water Routes",advisory:"Advisory",integrated:"Full Analysis"
};

const pageSubtitles = {
  dashboard:"Overview of the smart farming system and where each feature is used.",
  fields:"This section manages field records using BST and AVL for searching and organizing data.",
  trees:"This section shows how BST and AVL are used to compare normal and balanced searching.",
  disease:"This section uses a Hash Table to quickly search crop diseases from symptoms.",
  alerts:"This section uses a Max Heap so the highest-priority alert stays at the top.",
  irrigation:"This section uses a Circular Queue to schedule irrigation requests in FIFO order.",
  network:"This section uses Graph and BFS to find the shortest water route.",
  advisory:"This section shows smart farming recommendations based on project rules.",
  integrated:"This section combines BST, AVL, Hash Table, Max Heap, Queue and BFS in one flow."
};

function showToast(message){
  const t=document.getElementById("toast");
  t.textContent=message;
  t.classList.add("show");
  setTimeout(()=>t.classList.remove("show"),1800);
}

function showPage(id){
  document.querySelectorAll(".page").forEach(p=>p.classList.remove("active"));
  document.querySelectorAll(".nav-item").forEach(n=>n.classList.remove("active"));
  document.getElementById(id).classList.add("active");
  document.querySelector(`.nav-item[data-page="${id}"]`)?.classList.add("active");
  document.getElementById("pageTitle").textContent=pageTitles[id];
  document.getElementById("pageSubtitle").textContent=pageSubtitles[id];
  document.getElementById("sidebar").classList.remove("open");
  window.scrollTo({top:0,behavior:"smooth"});
}

document.querySelectorAll(".nav-item").forEach(btn=>{
  btn.addEventListener("click",()=>showPage(btn.dataset.page));
});
document.querySelectorAll("[data-jump]").forEach(btn=>{
  btn.addEventListener("click",()=>showPage(btn.dataset.jump));
});
document.getElementById("menuBtn").addEventListener("click",()=>{
  document.getElementById("sidebar").classList.toggle("open");
});

function renderFields(){
  const body=document.getElementById("fieldTable");
  body.innerHTML=fields.map(f=>`
    <tr>
      <td><strong>${f.id}</strong></td>
      <td>${f.name}</td>
      <td>${f.crop}</td>
      <td>${f.moisture}%</td>
      <td>${f.temp} Â°C</td>
      <td><span class="health-pill ${f.health}">${f.health}</span></td>
    </tr>`).join("");
  document.getElementById("fieldCount").textContent=fields.length;
}
renderFields();

document.getElementById("toggleAddField").addEventListener("click",()=>{
  document.getElementById("addFieldForm").classList.toggle("hidden");
});
document.getElementById("addFieldBtn").addEventListener("click",()=>{
  const id=Number(document.getElementById("newId").value);
  const name=document.getElementById("newName").value.trim();
  const crop=document.getElementById("newCrop").value;
  const moisture=Number(document.getElementById("newMoisture").value);
  if(!id||!name||Number.isNaN(moisture)){showToast("Enter complete field details");return}
  if(fields.some(f=>f.id===id)){showToast("Field ID already exists");return}
  const health=moisture<15?"Critical":moisture<25?"Warning":"Healthy";
  fields.push({id,name,crop,moisture,temp:30,health});
  renderFields();
  document.getElementById("addFieldForm").classList.add("hidden");
  showToast("Frontend demo field added");
});

document.getElementById("runTreeSearch").addEventListener("click",()=>{
  const id=Number(document.getElementById("treeSearchId").value);
  if(id<101||id>115){showToast("Use a field ID from 101 to 115");return}
  const bst=[];
  for(let i=101;i<=id;i++) bst.push(i);
  const avlPaths={
    101:[108,104,102,101],102:[108,104,102],103:[108,104,102,103],
    104:[108,104],105:[108,104,106,105],106:[108,104,106],
    107:[108,104,106,107],108:[108],109:[108,112,110,109],
    110:[108,112,110],111:[108,112,110,111],112:[108,112],
    113:[108,112,114,113],114:[108,112,114],115:[108,112,114,115]
  };
  const avl=avlPaths[id]||[108];
  document.getElementById("bstPath").textContent=bst.join(" â†’ ");
  document.getElementById("bstComparisons").textContent=`${bst.length} comparisons`;
  document.getElementById("avlPath").textContent=avl.join(" â†’ ");
  document.getElementById("avlComparisons").textContent=`${avl.length} comparisons`;
});

function renderBuckets(){
  const buckets=Array.from({length:10},()=>[]);
  Object.entries(diseaseMap).forEach(([key,val])=>buckets[val.bucket].push(key));
  document.getElementById("hashBuckets").innerHTML=buckets.map((arr,i)=>`
    <div class="bucket">
      <span>Bucket ${i}</span>
      <div class="chain">${arr.length?arr.map(x=>`<i>${x}</i>`).join("<b>â†’</b>"):"<i>EMPTY</i>"}</div>
    </div>`).join("");
}
renderBuckets();

document.getElementById("diseaseSearchBtn").addEventListener("click",()=>{
  const key=document.getElementById("symptomInput").value.trim().toLowerCase();
  const r=diseaseMap[key];
  const box=document.getElementById("diseaseResult");
  if(!r){
    box.innerHTML=`<span>Hash lookup</span><strong>No matching symptom found.</strong><p>Use: yellowing, brownspots, wilting, whitepatches or stuntedgrowth.</p>`;
    return;
  }
  box.innerHTML=`<span>Bucket ${r.bucket}</span><strong>${r.disease}</strong><p>${r.advice}</p>`;
});

function renderAlerts(){
  document.getElementById("alertCount").textContent=alerts.length;
  document.getElementById("alertList").innerHTML=alerts
    .sort((a,b)=>b.priority-a.priority)
    .map((a,i)=>`<div class="alert-item"><span class="priority">P${a.priority}</span><strong>Field ${a.field} Â· ${a.message}</strong><span>${i===0?"ROOT":"Heap"}</span></div>`).join("");
  document.getElementById("heapRoot").textContent=`P${alerts[0].priority} Â· Field ${alerts[0].field}`;
}
renderAlerts();

function renderQueue(){
  const visual=document.getElementById("queueVisual");
  if(!irrigationQueue.length){
    visual.innerHTML=`<div class="empty-state">Queue is empty</div>`;
  } else {
    visual.innerHTML=irrigationQueue.map((q,i)=>`
      <div class="queue-box"><b>${i===0?"FRONT Â· ":""}Field ${q.field}</b><span>${q.minutes} minutes</span></div>`).join("");
  }
  const total=irrigationQueue.reduce((s,q)=>s+q.minutes,0);
  document.getElementById("queueSummary").textContent=`${irrigationQueue.length} requests Â· ${total} min`;
}
renderQueue();

document.getElementById("enqueueBtn").addEventListener("click",()=>{
  const field=Number(document.getElementById("queueFieldId").value);
  const minutes=Number(document.getElementById("queueMinutes").value);
  if(!field||!minutes){showToast("Enter field ID and minutes");return}
  if(irrigationQueue.some(q=>q.field===field)){showToast("Field already in queue");return}
  irrigationQueue.push({field,minutes});
  renderQueue();
  showToast("Request added at REAR");
});
document.getElementById("dequeueBtn").addEventListener("click",()=>{
  if(!irrigationQueue.length){showToast("Queue is empty");return}
  const q=irrigationQueue.shift();
  renderQueue();
  showToast(`Processed Field ${q.field}`);
});

const routes={
  108:{path:"Reservoir â†’ 101 â†’ 103 â†’ 108",hops:3},
  105:{path:"Reservoir â†’ 101 â†’ 102 â†’ 105",hops:3},
  110:{path:"Reservoir â†’ 101 â†’ 103 â†’ 106 â†’ 110",hops:4}
};
document.getElementById("routeBtn").addEventListener("click",()=>{
  const id=document.getElementById("routeDestination").value;
  const r=routes[id];
  document.getElementById("routeResult").innerHTML=`<span>BFS shortest-hop route</span><strong>${r.path}</strong><p>${r.hops} hops using parent reconstruction.</p>`;
});

document.getElementById("cropBtn").addEventListener("click",()=>{
  const rain=Number(document.getElementById("rainInput").value);
  const temp=Number(document.getElementById("tempInput").value);
  let text="No strong match";
  if(rain>150) text="Suggested: Rice";
  else if(rain>=40&&rain<=150&&temp<=30) text="Suggested: Wheat / Maize";
  else if(rain<100&&temp>=20) text="Suggested: Cotton";
  document.getElementById("cropResult").textContent=text;
});
document.getElementById("fertBtn").addEventListener("click",()=>{
  const n=Number(document.getElementById("nInput").value);
  const p=Number(document.getElementById("pInput").value);
  const k=Number(document.getElementById("kInput").value);
  const low=[];
  if(n<40) low.push("N");
  if(p<20) low.push("P");
  if(k<20) low.push("K");
  document.getElementById("fertResult").textContent=low.length?`${low.join(", ")} appear low.`:"NPK values are within project thresholds.";
});
document.getElementById("yieldBtn").addEventListener("click",()=>{
  const crop=document.getElementById("yieldCrop").value;
  const area=Number(document.getElementById("areaInput").value);
  const rate={Wheat:1.2,Rice:1.5,Cotton:.8,Maize:1.4}[crop];
  document.getElementById("yieldResult").textContent=`Estimated: ${(area*rate).toFixed(1)} tons`;
});

document.getElementById("analysisBtn").addEventListener("click",async()=>{
  const fieldId=Number(document.getElementById("analysisField").value);
  const symptom=document.getElementById("analysisSymptom").value;
  const field=fields.find(f=>f.id===fieldId);
  const steps=[...document.querySelectorAll(".flow-step")];
  steps.forEach(s=>s.classList.remove("running","done"));
  const log=document.getElementById("analysisLog");
  log.innerHTML="";
  const lines=[
    `[BST] Field ${fieldId} found: ${field.name}`,
    `[AVL] Balanced lookup completed`,
    symptom==="none"?"[HASH] Disease lookup skipped":`[HASH] ${diseaseMap[symptom]?.disease||"No symptom match"}`,
    field.health==="Critical"?`[HEAP] Priority alert created for ${field.name}`:`[HEAP] No critical alert required`,
    field.moisture<25?`[QUEUE] Irrigation request recommended`:`[QUEUE] Moisture level does not require immediate queueing`,
    `[BFS] ${routes[fieldId]?.path||"Reservoir route available through farm graph"}`
  ];
  for(let i=0;i<steps.length;i++){
    steps[i].classList.add("running");
    const p=document.createElement("p");
    p.className=i===3&&field.health==="Critical"?"warn":"ok";
    p.textContent=lines[i];
    log.appendChild(p);
    await new Promise(r=>setTimeout(r,300));
    steps[i].classList.remove("running");
    steps[i].classList.add("done");
  }
  const final=document.createElement("p");
  final.textContent=`Analysis complete Â· BST height 15 vs AVL height 4`;
  log.appendChild(final);
  showToast("Integrated DS workflow completed");
});
