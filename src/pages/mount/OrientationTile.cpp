// A schematic pointing view driven by the same horizon coordinates as the Goto tile.
#include "OrientationTile.h"
#include "../htmlHeaders.h"
#include "../../lib/tasks/OnTask.h"

static const char orientationScript0[] PROGMEM = R"HTML(
<script>
(function() {
  var canvas=document.getElementById('mount_view'), ctx=canvas.getContext('2d');
  var modelNode=document.getElementById('mount_model'), model=modelNode.textContent;
  var message=document.getElementById('mount_view_status');
  var azNode=document.getElementById('gto_az1'), altNode=document.getElementById('gto_az2');
  var raNode=document.getElementById('gto_i1'), lstNode=document.getElementById('time_lst');
  var latNode=document.getElementById('site_lat'), pierNode=document.getElementById('mount_pier');
  var axisNode=document.getElementById('mount_axis1');
  function angle(s) {
    s=s.trim().replace(/\u2212/g,'-');
    if (!/^[+-]?\d/.test(s)) return NaN;
    var parts=s.match(/\d+(?:\.\d+)?/g);
    if (!parts || parts.length>3) return NaN;
    return (s.charAt(0)==='-'?-1:1)*(+parts[0]+(+(parts[1]||0))/60+(+(parts[2]||0))/3600);
  }
  function add(a,b,k) { return [a[0]+b[0]*k,a[1]+b[1]*k,a[2]+b[2]*k]; }
  function cross(a,b) { return [a[1]*b[2]-a[2]*b[1],a[2]*b[0]-a[0]*b[2],a[0]*b[1]-a[1]*b[0]]; }
  // Look from the southwest for southern equatorial mounts; otherwise northeast.
  var viewSign=1;
  function project(p) {
    var horizontal=viewSign*(p[1]-p[0])*0.72;
    return [160+horizontal*1.30, 120+(42+viewSign*(p[0]+p[1])*0.30-p[2]*0.82)*1.30];
  }
  function line(a,b,color,width) {
)HTML";

static const char orientationScript1[] PROGMEM = R"HTML(    a=project(a); b=project(b); ctx.strokeStyle=color; ctx.lineWidth=width;
    ctx.beginPath(); ctx.moveTo(a[0],a[1]); ctx.lineTo(b[0],b[1]); ctx.stroke();
  }
  function ring(center,u,v,r,color,width) {
    var last=add(center,u,r);
    for(var i=1;i<=32;i++) { var t=i*Math.PI/16, p=add(add(center,u,r*Math.cos(t)),v,r*Math.sin(t)); line(last,p,color,width); last=p; }
  }
  // Filled faces make the overlaps readable when the mount is on either pier side.
  function cylinder(faces,from,to,r,light,dark) {
    var axis=[to[0]-from[0],to[1]-from[1],to[2]-from[2]];
    var length=Math.hypot(axis[0],axis[1],axis[2]);
    axis=axis.map(function(v){return v/length;});
    var u=cross(axis,Math.abs(axis[2])<0.9?[0,0,1]:[0,1,0]);
    var n=Math.hypot(u[0],u[1],u[2]); u=u.map(function(v){return v/n;});
    var v=cross(axis,u), ends=[[],[]], steps=12;
    for(var i=0;i<steps;i++) {
      var t=i*2*Math.PI/steps, off=add(add([0,0,0],u,r*Math.cos(t)),v,r*Math.sin(t));
      ends[0].push(add(from,off,1)); ends[1].push(add(to,off,1));
    }
    faces.push({p:ends[0],c:dark},{p:ends[1],c:light});
    for(var j=0;j<steps;j++) {
      var k=(j+1)%steps;
      faces.push({p:[ends[0][j],ends[0][k],ends[1][k],ends[1][j]],c:j<steps/2?light:dark});
    }
  }
  function rectangularTube(faces,from,to,u,v,width,depth) {
    var ends=[[],[]], corners=[[-1,-1],[1,-1],[1,1],[-1,1]];
)HTML";

static const char orientationScript2[] PROGMEM = R"HTML(    for(var i=0;i<4;i++) {
      var offset=add(add([0,0,0],u,corners[i][0]*width),v,corners[i][1]*depth);
      ends[0].push(add(from,offset,1)); ends[1].push(add(to,offset,1));
    }
    faces.push({p:ends[0],c:'#718695'},{p:ends[1],c:'#b5c6d0'});
    for(var j=0;j<4;j++) {
      var k=(j+1)%4;
      faces.push({p:[ends[0][j],ends[0][k],ends[1][k],ends[1][j]],c:j<2?'#b5c6d0':'#718695'});
    }
  }
  function rockerPanel(faces,along,across,side) {
    // Wide lower panel with sloping shoulders up to the altitude bearing.
    var profile=[[-24,12],[24,12],[24,43],[12,68],[-12,68],[-24,43]];
    var surfaces=[[],[]];
    for(var i=0;i<profile.length;i++) {
      var p=add([0,0,profile[i][1]],along,profile[i][0]);
      surfaces[0].push(add(p,across,side-4));
      surfaces[1].push(add(p,across,side+4));
    }
    faces.push({p:surfaces[0],c:'#718695'},{p:surfaces[1],c:'#9bafba'});
    for(var j=0;j<profile.length;j++) {
      var k=(j+1)%profile.length;
      faces.push({p:[surfaces[0][j],surfaces[0][k],surfaces[1][k],surfaces[1][j]],c:j<3?'#a6bbc8':'#617786'});
    }
  }
  function bearingShape(walls,face,inner,outer,u,v,r) {
    var back=[],front=[],steps=24;
    for(var i=0;i<steps;i++) {
      var t=i*2*Math.PI/steps;
      var offset=add(add([0,0,0],u,r*Math.cos(t)),v,r*Math.sin(t));
      back.push(add(inner,offset,1)); front.push(add(outer,offset,1));
    }
)HTML";

static const char orientationScript3[] PROGMEM = R"HTML(    for(var j=0;j<steps;j++) {
      var mid=(j+0.5)*2*Math.PI/steps;
      var normal=add(add([0,0,0],u,Math.cos(mid)),v,Math.sin(mid));
      if(viewSign*(normal[0]+normal[1])+normal[2]*0.73>0) {
        var k=(j+1)%steps;
        walls.push({p:[back[j],back[k],front[k],front[j]],c:'#617786'});
      }
    }
    face.push({p:front,c:'#879eac'});
  }
  function paintFaces(faces) {
    faces.forEach(function(f) {
      f.depth=f.p.reduce(function(sum,p){return sum+viewSign*(p[0]+p[1])+p[2]*0.73;},0)/f.p.length;
    });
    faces.sort(function(a,b){return a.depth-b.depth;});
    faces.forEach(function(f) {
      var p=project(f.p[0]); ctx.beginPath(); ctx.moveTo(p[0],p[1]);
      for(var i=1;i<f.p.length;i++) { p=project(f.p[i]); ctx.lineTo(p[0],p[1]); }
      ctx.closePath(); ctx.fillStyle=f.c; ctx.fill(); ctx.strokeStyle='#455560'; ctx.lineWidth=0.6; ctx.stroke();
    });
  }
  function draw() {
    model=modelNode.textContent;
    var az=angle(azNode.textContent), alt=angle(altNode.textContent), lat=angle(latNode.textContent);
    viewSign=(model==='gem'||model==='fork')&&isFinite(lat)&&lat<0?-1:1;
    ctx.clearRect(0,0,320,220);
    if(model==='unknown') { message.textContent='Mount type unavailable'; return; }
    if (!isFinite(az)||!isFinite(alt)||alt < -90||alt > 90||az < 0||az > 360) {
      message.textContent='Pointing unavailable'; return;
    }
    message.textContent='';
    var a=az*Math.PI/180, h=alt*Math.PI/180;
    var d=[Math.sin(a)*Math.cos(h),Math.cos(a)*Math.cos(h),Math.sin(h)];
)HTML";

static const char orientationScript4[] PROGMEM = R"HTML(    var z=[0,0,1], x=[1,0,0], y=[0,1,0], base=[0,0,0], pivot=[0,0,72];
    var equatorial=model==='gem'||model==='fork';
    var polar, decAxis, hinge, hub, tubeSign;
    if(equatorial) {
      var ra=angle(raNode.textContent), lst=angle(lstNode.textContent);
      var pier=+pierNode.textContent;
      var mechanical=angle(axisNode.textContent), useAxis=isFinite(mechanical);
      // At home OnStep can report no pier side; use its east-side home pose.
      if(model==='gem' && pier===0) pier=1;
      if(!isFinite(lat)||Math.abs(lat)>90||(!useAxis && (!isFinite(ra)||!isFinite(lst)||
         (model==='gem' && pier!==1 && pier!==2)))) {
        message.textContent='Equatorial orientation unavailable'; return;
      }
      var l=lat*Math.PI/180, ha=useAxis?mechanical*Math.PI/180:(lst-ra)*Math.PI/12;
      polar=[0,Math.cos(l),Math.sin(l)];
      var equator=[0,-Math.sin(l),Math.cos(l)];
      decAxis=add([Math.cos(ha),0,0],equator,Math.sin(ha));
      // Avoid drawing exactly on the coordinate singularity. Keep this
      // visual-only and use the mechanical axis to choose the approach.
      var poleDot=d[0]*polar[0]+d[1]*polar[1]+d[2]*polar[2];
      var poleLimit=Math.PI/10800; // one arcminute
      if(Math.abs(poleDot)>Math.cos(poleLimit)) {
        var away=cross(decAxis,polar);
        var awaySign=useAxis && pier===2?-1:1;
)HTML";

static const char orientationScript5[] PROGMEM = R"HTML(        d=add(add([0,0,0],polar,(poleDot<0?-1:1)*Math.cos(poleLimit)),away,awaySign*Math.sin(poleLimit));
      }
      hinge=[0,0,43];
      hub=add(hinge,polar,lat<0?-32:32);
      tubeSign=useAxis?1:(pier===1?1:-1);
      if(model==='gem') pivot=add(hub,decAxis,tubeSign*30);
      else { hub=[0,0,50]; pivot=add(hub,polar,lat<0?-22:22); }
    }
    function support(side,height) { return [Math.cos(a)*side,-Math.sin(a)*side,height]; }
    ring(base,x,y,62,'#536575',1);
    ctx.fillStyle='#9eafbd'; ctx.font='12px sans-serif';
    var front=project([0,viewSign*75,0]), side=project([viewSign*75,0,0]);
    ctx.fillText(viewSign<0?'S':'N',front[0]-4,front[1]+4); ctx.fillText(viewSign<0?'W':'E',side[0]-4,side[1]+4);
    if(model==='dob') {
      var baseFaces=[], leftFaces=[], rightFaces=[], leftRim=[], rightRim=[], leftBearing=[], rightBearing=[], tubeFaces=[];
      var along=[Math.sin(a),Math.cos(a),0], across=[Math.cos(a),-Math.sin(a),0];
      pivot=[0,0,68];
      cylinder(baseFaces,[0,0,5],[0,0,12],40,'#a6bbc8','#687e8c');
      rockerPanel(leftFaces,along,across,-26);
      rockerPanel(rightFaces,along,across,26);
      bearingShape(leftRim,leftBearing,support(-16.5,68),support(-30.1,68),along,z,9);
      bearingShape(rightRim,rightBearing,support(16.5,68),support(30.1,68),along,z,9);
      cylinder(tubeFaces,add(pivot,d,-40),add(pivot,d,52),16.5,'#aec6d5','#657e8e');
)HTML";

static const char orientationScript6[] PROGMEM = R"HTML(      cylinder(tubeFaces,add(pivot,d,49),add(pivot,d,53),17.5,'#879eac','#526977');
      cylinder(tubeFaces,add(pivot,d,53),add(pivot,d,54),15,'#344c5a','#263b47');
      // Compare each side at the altitude pivot from the current camera.
      var rightNear=viewSign*(Math.cos(a)-Math.sin(a))>=0;
      paintFaces(baseFaces);
      paintFaces(rightNear?leftFaces:rightFaces);
      paintFaces(rightNear?leftRim:rightRim);
      paintFaces(tubeFaces);
      line(add(pivot,d,54),add(pivot,d,69),'#f3b45d',2);
      paintFaces(rightNear?rightFaces:leftFaces);
      paintFaces(rightNear?rightRim:leftRim);
      paintFaces(rightNear?rightBearing:leftBearing);
    } else {
      line([0,0,18],[-42,-25,0],'#81919e',4); line([0,0,18],[42,-25,0],'#81919e',4); line([0,0,18],[0,48,0],'#81919e',4);
      line([0,0,18],[0,0,43],'#aebbc5',8);
      if(equatorial && model==='gem') {
        var counterSign=-tubeSign;
        var counterEnd=add(hub,decAxis,counterSign*48);
        var weightCenter=add(hub,decAxis,counterSign*38);
        var faces=[];
        cylinder(faces,[0,0,18],hinge,5,'#96aab8','#617786');
        cylinder(faces,hinge,hub,7,'#b5c6d0','#718695');
        // The section inside the counterweight is hidden; leave the exposed
        // ends separate so they can still be depth-sorted with other parts.
)HTML";

static const char orientationScript7[] PROGMEM = R"HTML(        cylinder(faces,counterEnd,add(weightCenter,decAxis,counterSign*4),2,'#c6d3da','#718695');
        cylinder(faces,add(weightCenter,decAxis,-counterSign*4),add(hub,decAxis,counterSign*12),2,'#c6d3da','#718695');
        // The housing meets the tube surface (12 units from its center).
        cylinder(faces,add(hub,decAxis,counterSign*12),add(pivot,decAxis,counterSign*12),7,'#c0d0da','#778d9c');
        cylinder(faces,add(weightCenter,decAxis,-4),add(weightCenter,decAxis,4),9,'#a6b8c2','#627987');
        cylinder(faces,add(pivot,d,-34),add(pivot,d,45),12,'#aec6d5','#657e8e');
        paintFaces(faces);
        line(add(pivot,d,45),add(pivot,d,60),'#f3b45d',2);
      } else if(equatorial) {
        var forkFaces=[];
        var forkDepth=cross(polar,decAxis);
        cylinder(forkFaces,[0,0,18],hub,5,'#96aab8','#617786');
        cylinder(forkFaces,add(hub,decAxis,-25),add(hub,decAxis,25),5,'#a6bbc8','#687e8c');
        rectangularTube(forkFaces,add(hub,decAxis,-25),add(pivot,decAxis,-25),decAxis,forkDepth,5,5);
        rectangularTube(forkFaces,add(hub,decAxis,25),add(pivot,decAxis,25),decAxis,forkDepth,5,5);
        cylinder(forkFaces,add(pivot,decAxis,-25),add(pivot,decAxis,25),2,'#c6d3da','#718695');
        // A compact Schmidt-Cassegrain tube, with a rear cell and corrector rim.
        cylinder(forkFaces,add(pivot,d,-28),add(pivot,d,32),13.5,'#aec6d5','#657e8e');
        cylinder(forkFaces,add(pivot,d,-30),add(pivot,d,-25),14.5,'#879eac','#526977');
)HTML";

static const char orientationScript8[] PROGMEM = R"HTML(        cylinder(forkFaces,add(pivot,d,28),add(pivot,d,34),14.5,'#879eac','#526977');
        cylinder(forkFaces,add(pivot,d,34),add(pivot,d,35),12,'#496879','#304653');
        paintFaces(forkFaces);
        line(add(pivot,d,35),add(pivot,d,50),'#f3b45d',2);
      } else if(model==='fork_alt') {
        var altForkFaces=[];
        cylinder(altForkFaces,[0,0,18],[0,0,43],5,'#96aab8','#617786');
        cylinder(altForkFaces,support(-25,48),support(25,48),5,'#a6bbc8','#687e8c');
        cylinder(altForkFaces,support(-25,48),support(-25,72),5,'#b5c6d0','#718695');
        cylinder(altForkFaces,support(25,48),support(25,72),5,'#b5c6d0','#718695');
        cylinder(altForkFaces,support(-25,72),support(25,72),2,'#c6d3da','#718695');
        cylinder(altForkFaces,add(pivot,d,-34),add(pivot,d,45),12,'#aec6d5','#657e8e');
        paintFaces(altForkFaces);
        line(add(pivot,d,45),add(pivot,d,60),'#f3b45d',2);
      }
    }
  }
  var inputs=[azNode,altNode,raNode,lstNode,latNode,pierNode,axisNode,modelNode];
  var lastInput=null, drawPending=false;
  function refresh() {
    drawPending=false;
    var current=inputs.map(function(node){return node.textContent;}).join('|');
    if(current===lastInput) return;
    lastInput=current;
    draw();
  }
  function scheduleDraw() {
    if(drawPending) return;
    drawPending=true;
)HTML";

static const char orientationScript9[] PROGMEM = R"HTML(    if(window.requestAnimationFrame) window.requestAnimationFrame(refresh); else setTimeout(refresh,0);
  }
  inputs.forEach(function(node) {
    new MutationObserver(scheduleDraw).observe(node,{childList:true,subtree:true,characterData:true});
  });
  refresh();
})();
</script>
)HTML";

const char *orientationModel()
{
  switch (status.mountType) {
    case MT_GEM: return "gem";
    case MT_FORK: return "fork";
    case MT_FORKALT: return "fork_alt";
    case MT_ALTAZM: return "dob";
    default: return "unknown";
  }
}

void orientationTile(String &data)
{
  char temp[160];
  snprintf_P(temp, sizeof(temp), html_tile_beg, "22em", "15em", "Orientation");
  data.concat(temp);
  data.concat(F("<div style='float:right;text-align:right' id='mount_view_status' class='c'></div><br /><hr><canvas id='mount_view' width='320' height='220' style='display:block;width:280px;max-width:100%;height:auto;margin:auto' aria-label='Schematic mount pointing direction'></canvas><span id='mount_model' style='display:none'>"));
  data.concat(orientationModel());
  data.concat(F("</span><span id='mount_pier' style='display:none'>"));
  data.concat(String(status.pierSide));
  data.concat(F("</span><span id='mount_axis1' style='display:none'>"));
  data.concat(state.mountAxis1Str);
  data.concat(F("</span>"));
  data.concat(FPSTR(html_tile_end));
  www.sendContentAndClear(data);
}

#if defined(ESP8266) && OPERATIONAL_MODE == WIFI
static void sendOrientationChunk(const char *chunk)
{
  const size_t length = strlen_P(chunk);
  for (size_t offset = 0; offset < length; ) {
    size_t count = length - offset;
    if (count > 512) count = 512;
    www.sendContent_P(chunk + offset, count);
    offset += count;
    // The web server runs as a task; service higher-priority IP commands too.
    tasks.yield();
  }
}
#endif

// The Goto tile supplies the coordinate elements used by this script.
// Send directly from flash on ESP8266 to avoid allocating a String for each chunk.
void orientationTileScript(String &data)
{
  #if defined(ESP8266) && OPERATIONAL_MODE == WIFI
    if (data.length()) { www.sendContentAndClear(data); }
    sendOrientationChunk(orientationScript0);
    sendOrientationChunk(orientationScript1);
    sendOrientationChunk(orientationScript2);
    sendOrientationChunk(orientationScript3);
    sendOrientationChunk(orientationScript4);
    sendOrientationChunk(orientationScript5);
    sendOrientationChunk(orientationScript6);
    sendOrientationChunk(orientationScript7);
    sendOrientationChunk(orientationScript8);
    sendOrientationChunk(orientationScript9);
  #else
  data.concat(FPSTR(orientationScript0));
  www.sendContentAndClear(data);
  data.concat(FPSTR(orientationScript1));
  www.sendContentAndClear(data);
  data.concat(FPSTR(orientationScript2));
  www.sendContentAndClear(data);
  data.concat(FPSTR(orientationScript3));
  www.sendContentAndClear(data);
  data.concat(FPSTR(orientationScript4));
  www.sendContentAndClear(data);
  data.concat(FPSTR(orientationScript5));
  www.sendContentAndClear(data);
  data.concat(FPSTR(orientationScript6));
  www.sendContentAndClear(data);
  data.concat(FPSTR(orientationScript7));
  www.sendContentAndClear(data);
  data.concat(FPSTR(orientationScript8));
  www.sendContentAndClear(data);
  data.concat(FPSTR(orientationScript9));
  www.sendContentAndClear(data);
  #endif
}
