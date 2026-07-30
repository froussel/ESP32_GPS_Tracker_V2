const char HTML_PAGE[] PROGMEM=R"rawliteral(
<!DOCTYPE html>
<html lang="fr">
<head>
<meta charset="utf-8">
<meta name="viewport" content="width=device-width,initial-scale=1">
<title>ESP32 GPS Tracker</title>
<link rel="stylesheet" href="https://unpkg.com/leaflet/dist/leaflet.css">
<style>
html,body{
  margin:0;
  padding:0;
  height:100%;
  font-family:Arial,Helvetica,sans-serif;
}
header{
  background:#1976d2;
  color:white;
  padding:12px;
  text-align:center;
  font-size:20px;
  font-weight:bold;
}
nav{
  background:#eeeeee;
  padding:10px;
  text-align:center;
}
nav a{
  display:inline-block;
  margin:4px;
  padding:8px 14px;
  text-decoration:none;
  color:#000;
  background:#ffffff;
  border:1px solid #bdbdbd;
  border-radius:4px;
}
nav a:hover{
  background:#1976d2;
  color:white;
}
#info{
  padding:8px;
  text-align:center;
  background:#fafafa;
  border-bottom:1px solid #cccccc;
}
#map{
  width:100%;
  height:calc(100vh - 150px);
}
</style>
</head>
<body>
<header>ESP32 GPS Tracker</header>
<nav>
<a href="/">Carte</a>
<a href="/download">GPX</a>
<a href="/admin">Administration</a>
<a href="/ota">OTA</a>
</nav>
<div id="info">
Version : %VERSION%
</div>
<div id="map"></div>
<script src="https://unpkg.com/leaflet/dist/leaflet.js"></script>
<script>
const map=L.map("map").setView([46.5,2.5],6);
L.tileLayer("https://tile.openstreetmap.org/{z}/{x}/{y}.png",{
  maxZoom:19,
  attribution:"© OpenStreetMap"
}).addTo(map);
const track=L.polyline([],{
  color:"red",
  weight:4
}).addTo(map);

let marker=null;
async function refreshMap(){
  try{
    const response=await fetch("/data");
    if(!response.ok){
      return;
    }
    const data=await response.json();
    if(!data.points||data.points.length==0){
      return;
    }
    const latlngs=[];
    for(let i=0;i<data.points.length;i++){
      latlngs.push([data.points[i].lat,data.points[i].lon]);
    }
    track.setLatLngs(latlngs);
    const last=latlngs[latlngs.length-1];
    if(marker){
      marker.setLatLng(last);
    }else{
      marker=L.marker(last).addTo(map);
    }
    document.getElementById("info").innerHTML=
      "Version : %VERSION% | "+
      "Points : "+data.points.length+
      " | Cap : "+Number(data.heading).toFixed(1)+"°"+
      " | Satellites : "+data.satellites;
    if(track.getBounds().isValid()){
      map.fitBounds(track.getBounds(),{padding:[20,20]});
    }
  }catch(e){
    console.log(e);
  }
}
refreshMap();
setInterval(refreshMap,2000);
</script>
</body>
</html>
)rawliteral";



const char ADMIN_PAGE[] PROGMEM=R"rawliteral(
<!DOCTYPE html>
<html lang="fr">
<head>
<meta charset="utf-8">
<meta name="viewport" content="width=device-width,initial-scale=1">
<title>Administration</title>
<style>
body{
  font-family:Arial,Helvetica,sans-serif;
  background:#f2f2f2;
  margin:0;
}
header{
  background:#1976d2;
  color:white;
  text-align:center;
  padding:15px;
  font-size:22px;
}
main{
  max-width:700px;
  margin:auto;
  padding:15px;
}
table{
  width:100%;
  border-collapse:collapse;
  background:white;
}
td{
  border:1px solid #cccccc;
  padding:8px;
}
tr:nth-child(even){
  background:#f7f7f7;
}
button{
  width:100%;
  padding:12px;
  margin-top:10px;
  font-size:16px;
}
a{
  text-decoration:none;
}
</style>
</head>
<body>
<header>Administration</header>
<main>
<table id="info">
<tr><td>Version</td><td id="version">%VERSION%</td></tr>
<tr><td>Adresse IP</td><td id="ip">...</td></tr>
<tr><td>SSID</td><td id="ssid">...</td></tr>
<tr><td>RSSI</td><td id="rssi">...</td></tr>
<tr><td>Satellites</td><td id="sat">...</td></tr>
<tr><td>Points GPS</td><td id="points">...</td></tr>
<tr><td>Flash</td><td id="flash">...</td></tr>
<tr><td>OTA libre</td><td id="freeota">...</td></tr>
<tr><td>RAM libre</td><td id="heap">...</td></tr>
<tr><td>Uptime</td><td id="uptime">...</td></tr>
</table>
<button onclick="location.href='/'">Carte</button>
<button onclick="location.href='/download'">Télécharger GPX</button>
<button onclick="location.href='/ota'">Mise à jour OTA</button>
<button onclick="if(confirm('Effacer la trace ?'))location.href='/erase';">Effacer la trace</button>
<button onclick="if(confirm('Redémarrer ?'))location.href='/restart';">Redémarrer</button>
</main>
<script>
async function refresh(){
  const r=await fetch("/status");
  const s=await r.json();
  document.getElementById("ip").innerHTML=s.ip;
  document.getElementById("ssid").innerHTML=s.ssid;
  document.getElementById("rssi").innerHTML=s.rssi+" dBm";
  document.getElementById("sat").innerHTML=s.satellites;
  document.getElementById("points").innerHTML=s.points;
  document.getElementById("flash").innerHTML=s.flash+" Mo";
  document.getElementById("freeota").innerHTML=s.freeota+" Ko";
  document.getElementById("heap").innerHTML=s.heap+" Ko";
  document.getElementById("uptime").innerHTML=s.uptime;
}
refresh();
setInterval(refresh,5000);
</script>
</body>
</html>
)rawliteral";


const char ADMIN_PAGE[] PROGMEM=R"rawliteral(
<!DOCTYPE html>
<html lang="fr">
<head>
<meta charset="utf-8">
<meta name="viewport" content="width=device-width,initial-scale=1">
<title>Administration</title>
<style>
body{
  font-family:Arial,Helvetica,sans-serif;
  background:#f2f2f2;
  margin:0;
}
header{
  background:#1976d2;
  color:white;
  text-align:center;
  padding:15px;
  font-size:22px;
}
main{
  max-width:700px;
  margin:auto;
  padding:15px;
}
table{
  width:100%;
  border-collapse:collapse;
  background:white;
}
td{
  border:1px solid #cccccc;
  padding:8px;
}
tr:nth-child(even){
  background:#f7f7f7;
}
button{
  width:100%;
  padding:12px;
  margin-top:10px;
  font-size:16px;
}
a{
  text-decoration:none;
}
</style>
</head>
<body>
<header>Administration</header>
<main>
<table id="info">
<tr><td>Version</td><td id="version">%VERSION%</td></tr>
<tr><td>Adresse IP</td><td id="ip">...</td></tr>
<tr><td>SSID</td><td id="ssid">...</td></tr>
<tr><td>RSSI</td><td id="rssi">...</td></tr>
<tr><td>Satellites</td><td id="sat">...</td></tr>
<tr><td>Points GPS</td><td id="points">...</td></tr>
<tr><td>Flash</td><td id="flash">...</td></tr>
<tr><td>OTA libre</td><td id="freeota">...</td></tr>
<tr><td>RAM libre</td><td id="heap">...</td></tr>
<tr><td>Uptime</td><td id="uptime">...</td></tr>
</table>
<button onclick="location.href='/'">Carte</button>
<button onclick="location.href='/download'">Télécharger GPX</button>
<button onclick="location.href='/ota'">Mise à jour OTA</button>
<button onclick="if(confirm('Effacer la trace ?'))location.href='/erase';">Effacer la trace</button>
<button onclick="if(confirm('Redémarrer ?'))location.href='/restart';">Redémarrer</button>
</main>
<script>
async function refresh(){
  const r=await fetch("/status");
  const s=await r.json();
  document.getElementById("ip").innerHTML=s.ip;
  document.getElementById("ssid").innerHTML=s.ssid;
  document.getElementById("rssi").innerHTML=s.rssi+" dBm";
  document.getElementById("sat").innerHTML=s.satellites;
  document.getElementById("points").innerHTML=s.points;
  document.getElementById("flash").innerHTML=s.flash+" Mo";
  document.getElementById("freeota").innerHTML=s.freeota+" Ko";
  document.getElementById("heap").innerHTML=s.heap+" Ko";
  document.getElementById("uptime").innerHTML=s.uptime;
}
refresh();
setInterval(refresh,5000);
</script>
</body>
</html>
)rawliteral";

const char CONFIG_PAGE[] PROGMEM=R"rawliteral(
<!DOCTYPE html>
<html lang="fr">
<head>
<meta charset="utf-8">
<meta name="viewport" content="width=device-width,initial-scale=1">
<title>Configuration WiFi</title>
<style>
body{
  margin:0;
  font-family:Arial,Helvetica,sans-serif;
  background:#f2f2f2;
}
header{
  background:#1976d2;
  color:white;
  text-align:center;
  padding:15px;
  font-size:22px;
}
main{
  max-width:500px;
  margin:auto;
  padding:20px;
}
.card{
  background:white;
  padding:20px;
  border-radius:6px;
  box-shadow:0 2px 6px rgba(0,0,0,.2);
}
label{
  display:block;
  margin-top:15px;
  font-weight:bold;
}
input{
  width:100%;
  box-sizing:border-box;
  padding:10px;
  font-size:16px;
}
button{
  width:100%;
  margin-top:20px;
  padding:12px;
  font-size:16px;
}
#msg{
  margin-top:20px;
  text-align:center;
  font-weight:bold;
}
</style>
</head>
<body>
<header>Configuration WiFi</header>
<main>
<div class="card">
<label>Nom du réseau (SSID)</label>
<input id="ssid" maxlength="32" placeholder="Nom du réseau">
<label>Mot de passe</label>
<input id="password" type="password" maxlength="64" placeholder="Mot de passe">
<button onclick="save()">Enregistrer</button>
<div id="msg"></div>
</div>
</main>
<script>
function save(){
  let ssid=document.getElementById("ssid").value.trim();
  let password=document.getElementById("password").value;
  if(ssid.length==0){
    alert("Entrez le nom du réseau.");
    return;
  }
  let xhr=new XMLHttpRequest();
  xhr.open("POST","/savewifi",true);
  xhr.setRequestHeader("Content-Type","application/x-www-form-urlencoded");
  xhr.onreadystatechange=function(){
    if(xhr.readyState==4){
      if(xhr.status==200){
        document.getElementById("msg").innerHTML="Configuration enregistrée. Redémarrage...";
        setTimeout(function(){
          location.reload();
        },3000);
      }else{
        document.getElementById("msg").innerHTML="Erreur.";
      }
    }
  };
  xhr.send("ssid="+encodeURIComponent(ssid)+"&password="+encodeURIComponent(password));
}
</script>
</body>
</html>
)rawliteral";