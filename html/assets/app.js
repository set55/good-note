
(function(){
var root=document.documentElement;
try{var t=localStorage.getItem('theme');if(t)root.setAttribute('data-theme',t);}catch(e){}
window.toggleTheme=function(){var dark=root.getAttribute('data-theme')==='dark'||
(!root.getAttribute('data-theme')&&matchMedia('(prefers-color-scheme: dark)').matches);
var n=dark?'light':'dark';root.setAttribute('data-theme',n);try{localStorage.setItem('theme',n);}catch(e){}
renderMermaid(true);};
// ```mermaid 的圖：照目前主題畫；收起的 <details> 裡量不到大小，打開時才畫；換主題時重畫
function isDark(){var t=root.getAttribute('data-theme');return t?t==='dark':matchMedia('(prefers-color-scheme: dark)').matches;}
function renderMermaid(redo){
  if(!window.mermaid)return;
  mermaid.initialize({startOnLoad:false,securityLevel:'strict',theme:isDark()?'dark':'default'});
  var nodes=[].slice.call(document.querySelectorAll('pre.mermaid')).filter(function(p){
    if(p.dataset.src===undefined)p.dataset.src=p.textContent;
    if(redo&&p.getAttribute('data-processed')){p.removeAttribute('data-processed');p.textContent=p.dataset.src;}
    if(p.getAttribute('data-processed'))return false;
    for(var d=p.closest('details');d;d=d.parentElement.closest('details'))if(!d.open)return false;
    return true;});
  if(nodes.length)mermaid.run({nodes:nodes});
}
window.toggleAnswers=function(open){document.querySelectorAll('details.answer').forEach(function(d){d.open=open;});};
window.toggleBoxes=function(open){document.querySelectorAll('details.answer-fold').forEach(function(d){d.open=open;});};
window.toggleMenu=function(){document.querySelector('nav.side').classList.toggle('open');};
// 作答框：按「儲存」透過 tools/serve.py 寫回 .md 原稿
function fit(ta){ta.style.height='auto';ta.style.height=(ta.scrollHeight+2)+'px';}
window.saveAnswer=function(btn){
  var box=btn.closest('.answer-box'),ta=box.querySelector('textarea'),st=box.querySelector('.status');
  if(location.protocol==='file:'){st.textContent='要存檔請用 python3 tools/serve.py 開啟';return Promise.resolve();}
  btn.disabled=true;st.className='status';st.textContent='儲存中…';
  return fetch('/api/save',{method:'POST',headers:{'Content-Type':'application/json'},
    body:JSON.stringify({file:box.dataset.file,line:+box.dataset.line,original:ta.defaultValue,content:ta.value,
      insert:box.dataset.insert==='1',anchor:box.dataset.anchor})})
  .then(function(r){return r.json().then(function(j){return {ok:r.ok,j:j};});})
  .then(function(x){
    btn.disabled=false;
    if(!x.ok){st.className='status err';st.textContent='✗ '+x.j.error;return;}
    var line=+box.dataset.line;
    document.querySelectorAll('.answer-box').forEach(function(b){
      if(b!==box&&b.dataset.file===box.dataset.file&&+b.dataset.line>line)b.dataset.line=+b.dataset.line+x.j.delta;});
    if(x.j.line!==undefined){box.dataset.line=x.j.line;delete box.dataset.insert;delete box.dataset.anchor;}
    ta.defaultValue=ta.value;box.classList.remove('dirty');
    st.textContent='✓ 已儲存 '+new Date().toLocaleTimeString();})
  .catch(function(e){btn.disabled=false;st.className='status err';st.textContent='✗ 連不到 serve.py：'+e;});
};
// 英文閱讀檢測：計時區塊（.rc-timer）管它後面到下一個 h2 之前的文章（.rc-passage）與題目
function fmtSec(a,b){var s=Math.round((new Date(b)-new Date(a))/1000);return Math.floor(s/60)+' 分 '+(s%60)+' 秒';}
function rcSection(timer){var els=[],e=timer.nextElementSibling;while(e&&e.tagName!=='H2'){els.push(e);e=e.nextElementSibling;}return els;}
function rcSetup(timer){
  var d=timer.dataset,els=rcSection(timer),btn=timer.querySelector('.rc-btn'),info=timer.querySelector('.rc-info'),
      st=timer.querySelector('.status');
  var passage=els.filter(function(e){return e.classList.contains('rc-passage');}),
      rest=els.filter(function(e){return !e.classList.contains('rc-passage');});
  var stage=!d.start?0:!d.readDone?1:!d.submit?2:3;
  function hide(list,h){list.forEach(function(e){e.classList.toggle('rc-hidden',h);});}
  hide(passage,stage===0||stage===2);hide(rest,stage<2);
  var lines=['文章 '+d.words+' 字；閱讀建議 '+Math.round(d.readLimit/60)+' 分鐘內、答題建議 '+Math.round(d.answerLimit/60)+' 分鐘內（超過照樣可以交，只會標「超時」）。'];
  if(d.start)lines.push('開始讀：'+d.start.replace('T',' '));
  if(d.readDone)lines.push('讀完：'+d.readDone.replace('T',' ')+'（閱讀 '+fmtSec(d.start,d.readDone)+'，約 '+
    Math.round(d.words/((new Date(d.readDone)-new Date(d.start))/60000))+' 字／分）');
  if(d.submit)lines.push('交卷：'+d.submit.replace('T',' ')+'（答題 '+fmtSec(d.readDone,d.submit)+'）');
  info.innerHTML=lines.map(function(l){return '<div>'+l.replace(/&/g,'&amp;').replace(/</g,'&lt;')+'</div>';}).join('');
  if(stage===3){btn.remove();st.textContent='✓ 已交卷';
    rest.forEach(function(e){e.querySelectorAll('.answer-box').forEach(function(b){var ta=b.querySelector('textarea'),sv=b.querySelector('.save');
      if(ta)ta.readOnly=true;if(sv)sv.disabled=true;});});return;}
  btn.textContent=['開始讀（文章會出現，開始計時）','讀完了（文章收起，題目出現）','交卷（先存所有作答框）'][stage];
  if(location.protocol==='file:'){btn.disabled=true;st.textContent='要計時請用 python3 tools/serve.py 開啟';return;}
  btn.onclick=function(){
    if(stage===2&&!confirm('交卷後就不能再改作答，確定？'))return;
    btn.disabled=true;st.className='status';st.textContent='處理中…';
    // 先記時間（按下的那一刻），再存作答框：每存一格都要重建 HTML（約 2～3 秒），先存會把交卷時間往後推
    fetch('/api/stamp',{method:'POST',headers:{'Content-Type':'application/json'},
      body:JSON.stringify({file:d.file,line:+d.line,field:['start','read_done','submit'][stage]})})
    .then(function(r){return r.json().then(function(j){return {ok:r.ok,j:j};});})
    .then(function(x){
      if(!x.ok)throw new Error(x.j.error);
      // 不重新整理頁面：直接把時間填進 data-*，重畫這一段（文章／題目立刻出現）
      d[['start','readDone','submit'][stage]]=x.j.time;
      var chain=Promise.resolve();
      rest.forEach(function(e){e.querySelectorAll('.answer-box.dirty .save').forEach(function(b){
        chain=chain.then(function(){return window.saveAnswer(b);});});});
      return chain;})
    .then(function(){
      if(document.querySelector('.answer-box.dirty'))throw new Error('交卷時間已記下，但有作答框沒存成功：先按那一格的「儲存」，再重新整理');
      btn.disabled=false;st.textContent='';rcSetup(timer);
      rest.forEach(function(e){e.querySelectorAll('.answer-box textarea').forEach(fit);});})
    .catch(function(e){btn.disabled=false;st.className='status err';st.textContent='✗ '+e.message;});
  };
}
window.addEventListener('beforeunload',function(e){
  if(document.querySelector('.answer-box.dirty')){e.preventDefault();e.returnValue='';}});
// 程式碼區塊的「複製」按鈕；navigator.clipboard 只在 localhost／https 能用，file:// 改用 execCommand
function copyText(text){
  if(navigator.clipboard&&window.isSecureContext)return navigator.clipboard.writeText(text);
  return new Promise(function(ok,fail){var ta=document.createElement('textarea');ta.value=text;
    ta.style.position='fixed';ta.style.opacity='0';document.body.appendChild(ta);ta.select();
    var r=false;try{r=document.execCommand('copy');}catch(e){}document.body.removeChild(ta);r?ok():fail();});
}
// 行號：只在 <body class="lineno"> 的頁面，替標了語言的區塊加左邊一欄（不放進 <code>，複製時不會帶到）
function addLineNumbers(){
  if(!document.body.classList.contains('lineno'))return;
  document.querySelectorAll('main pre>code[class*="language-"]').forEach(function(code){
    var pre=code.parentNode,n=code.textContent.replace(/\n$/,'').split('\n').length,nums=[];
    for(var i=1;i<=n;i++)nums.push(i);
    var g=document.createElement('span');g.className='ln-gutter';g.setAttribute('aria-hidden','true');
    g.textContent=nums.join('\n');pre.insertBefore(g,code);pre.classList.add('has-ln');});
}
function addCopyButtons(){
  document.querySelectorAll('main pre:not(.mermaid)').forEach(function(pre){
    var wrap=document.createElement('div');wrap.className='code-wrap';
    pre.parentNode.insertBefore(wrap,pre);wrap.appendChild(pre);
    var b=document.createElement('button');b.className='copy-btn';b.type='button';b.textContent='複製';
    b.onclick=function(){var code=pre.querySelector('code')||pre;
      copyText(code.textContent).then(function(){b.textContent='✓ 已複製';b.classList.add('done');},
        function(){b.textContent='複製失敗';})
      .then(function(){setTimeout(function(){b.textContent='複製';b.classList.remove('done');},1500);});};
    wrap.appendChild(b);});
}
document.addEventListener('DOMContentLoaded',function(){
  addLineNumbers();
  addCopyButtons();
  document.querySelectorAll('.rc-timer').forEach(rcSetup);
  renderMermaid(false);
  document.querySelectorAll('details').forEach(function(d){d.addEventListener('toggle',function(){if(d.open)renderMermaid(false);});});
  // 收起時 textarea 量不到高度，打開自我練習框、作答框時再算一次
  document.querySelectorAll('details.self-practice,details.answer-fold').forEach(function(d){d.addEventListener('toggle',function(){
    if(d.open)d.querySelectorAll('textarea').forEach(fit);});});
  document.querySelectorAll('main h1[id],main h2[id],main h3[id],main h4[id]').forEach(function(h){
    var a=document.createElement('a');a.className='anchor';a.href='#'+h.id;a.textContent='#';h.appendChild(a);});
  document.querySelectorAll('.answer-box textarea').forEach(function(ta){
    var box=ta.closest('.answer-box'),st=box.querySelector('.status');fit(ta);
    if(box.classList.contains('locked'))return;
    if(location.protocol==='file:'){ta.readOnly=true;box.querySelector('.save').disabled=true;
      st.textContent='唯讀：用 python3 tools/serve.py 開啟才能作答存檔';return;}
    ta.addEventListener('input',function(){fit(ta);var d=ta.value!==ta.defaultValue;box.classList.toggle('dirty',d);
      st.className='status';st.textContent=d?'未儲存':'';});
    ta.addEventListener('keydown',function(e){if((e.ctrlKey||e.metaKey)&&e.key==='s'){e.preventDefault();
      saveAnswer(box.querySelector('.save'));}});});
  var links=[].slice.call(document.querySelectorAll('nav.side li a'));
  if(!links.length||!('IntersectionObserver' in window))return;
  var map={};links.forEach(function(a){map[decodeURIComponent(a.hash.slice(1))]=a;});
  var obs=new IntersectionObserver(function(es){es.forEach(function(e){if(e.isIntersecting&&map[e.target.id]){
    links.forEach(function(a){a.classList.remove('active');});map[e.target.id].classList.add('active');}});},
    {rootMargin:'0px 0px -75% 0px'});
  document.querySelectorAll('main h2[id],main h3[id]').forEach(function(h){obs.observe(h);});
});
})();
