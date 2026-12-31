#include <SPI.h>
#include <LoRa.h>
#include <WiFi.h>
#include <WebSocketsServer.h>
#include <WebServer.h>

#define SS_PIN   5
#define RST_PIN  14
#define DIO0_PIN 2
#define LORA_FREQ 433E6

const char* ssid     = "YOUR_WIFI_SSID";
const char* password = "YOUR_WIFI_PASSWORD";

WebServer httpServer(80);
WebSocketsServer wsServer(81);

struct SensorData {
  int   pkt = 0;
  float tc=0,tf=0,hum=0,hic=0,hif=0;
  String irL="-",irR="-",irF="-",irA="-";
  int   irc=0,raw=0,aqi=0;
  float volt=0,co2=0,co=0;
  String aqiCat="-";
  float nh3=0,nox=0,o3=0,alc=0,tol=0,ace=0,o2=0;
  String airQ="-";
  int   rssi=0;
  float snr=0;
} data;

float extractFloat(String s, String key) {
  int i = s.indexOf(key + ":");
  if (i < 0) return 0;
  i += key.length() + 1;
  int j = s.indexOf(",", i);
  return (j < 0 ? s.substring(i) : s.substring(i, j)).toFloat();
}

int extractInt(String s, String key) {
  int i = s.indexOf(key + ":");
  if (i < 0) return 0;
  i += key.length() + 1;
  int j = s.indexOf(",", i);
  return (j < 0 ? s.substring(i) : s.substring(i, j)).toInt();
}

String extractStr(String s, String key) {
  int i = s.indexOf(key + ":");
  if (i < 0) return "-";
  i += key.length() + 1;
  int j = s.indexOf(",", i);
  return (j < 0 ? s.substring(i) : s.substring(i, j));
}

String buildJSON() {
  String j = "{";
  j += "\"pkt\":"     + String(data.pkt)    + ",";
  j += "\"tc\":"      + String(data.tc,1)   + ",";
  j += "\"tf\":"      + String(data.tf,1)   + ",";
  j += "\"hum\":"     + String(data.hum,1)  + ",";
  j += "\"hic\":"     + String(data.hic,1)  + ",";
  j += "\"hif\":"     + String(data.hif,1)  + ",";
  j += "\"irL\":\"" + data.irL + "\",";
  j += "\"irR\":\"" + data.irR + "\",";
  j += "\"irF\":\"" + data.irF + "\",";
  j += "\"irA\":\"" + data.irA + "\",";
  j += "\"irc\":"     + String(data.irc)    + ",";
  j += "\"raw\":"     + String(data.raw)    + ",";
  j += "\"volt\":"    + String(data.volt,2) + ",";
  j += "\"co2\":"     + String(data.co2,1)  + ",";
  j += "\"co\":"      + String(data.co,2)   + ",";
  j += "\"aqi\":"     + String(data.aqi)    + ",";
  j += "\"aqiCat\":\"" + data.aqiCat + "\",";
  j += "\"nh3\":"     + String(data.nh3,2)  + ",";
  j += "\"nox\":"     + String(data.nox,2)  + ",";
  j += "\"o3\":"      + String(data.o3,2)   + ",";
  j += "\"alc\":"     + String(data.alc,2)  + ",";
  j += "\"tol\":"     + String(data.tol,2)  + ",";
  j += "\"ace\":"     + String(data.ace,2)  + ",";
  j += "\"o2\":"      + String(data.o2,1)   + ",";
  j += "\"airQ\":\"" + data.airQ + "\",";
  j += "\"rssi\":"    + String(data.rssi)   + ",";
  j += "\"snr\":"     + String(data.snr,1);
  j += "}";
  return j;
}

void parsePacket1(String s) {
  data.pkt    = extractInt(s,   "PKT");
  data.tc     = extractFloat(s, "TC");
  data.tf     = extractFloat(s, "TF");
  data.hum    = extractFloat(s, "HUM");
  data.hic    = extractFloat(s, "HIC");
  data.hif    = extractFloat(s, "HIF");
  data.irL    = extractStr(s,   "IRL");
  data.irR    = extractStr(s,   "IRR");
  data.irF    = extractStr(s,   "IRF");
  data.irA    = extractStr(s,   "IRA");
  data.irc    = extractInt(s,   "IRC");
  data.raw    = extractInt(s,   "RAW");
  data.volt   = extractFloat(s, "VOLT");
  data.co2    = extractFloat(s, "CO2");
  data.co     = extractFloat(s, "CO");
  data.aqi    = extractInt(s,   "AQI");
  data.aqiCat = extractStr(s,   "AQIC");
}

void parsePacket2(String s) {
  data.nh3  = extractFloat(s, "NH3");
  data.nox  = extractFloat(s, "NOX");
  data.o3   = extractFloat(s, "O3");
  data.alc  = extractFloat(s, "ALC");
  data.tol  = extractFloat(s, "TOL");
  data.ace  = extractFloat(s, "ACE");
  data.o2   = extractFloat(s, "O2");
  data.airQ = extractStr(s,   "AIR");
}

void onWebSocketEvent(uint8_t num, WStype_t type, uint8_t* payload, size_t length) {
  switch (type) {
    case WStype_CONNECTED: {
      String json = buildJSON();
      wsServer.sendTXT(num, json);
      Serial.printf("[WS] Client #%u connected\n", num);
    }
    break;
    case WStype_DISCONNECTED:
      Serial.printf("[WS] Client #%u disconnected\n", num);
      break;
    default: break;
  }
}

const char INDEX_HTML[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html lang="en">
<head>
<meta charset="UTF-8"/>
<meta name="viewport" content="width=device-width,initial-scale=1"/>
<title>IoT Dashboard</title>
<style>
  *{box-sizing:border-box;margin:0;padding:0}
  body{font-family:'Segoe UI',sans-serif;background:#0f172a;color:#e2e8f0;min-height:100vh}
  header{background:#1e293b;padding:16px 24px;display:flex;align-items:center;justify-content:space-between;border-bottom:1px solid #334155}
  header h1{font-size:18px;font-weight:600;color:#f1f5f9}
  #status{font-size:12px;padding:4px 12px;border-radius:20px;background:#dc2626;color:#fff}
  #status.ok{background:#16a34a}
  .grid{display:grid;grid-template-columns:repeat(auto-fit,minmax(280px,1fr));gap:16px;padding:20px}
  .card{background:#1e293b;border-radius:12px;padding:18px;border:1px solid #334155}
  .card h2{font-size:12px;text-transform:uppercase;letter-spacing:1px;color:#64748b;margin-bottom:14px}
  .metrics{display:grid;grid-template-columns:1fr 1fr;gap:10px}
  .metric{background:#0f172a;border-radius:8px;padding:12px}
  .metric .label{font-size:11px;color:#64748b;margin-bottom:4px}
  .metric .value{font-size:20px;font-weight:600;color:#f1f5f9}
  .metric .unit{font-size:11px;color:#94a3b8;margin-left:2px}
  .badge{display:inline-block;padding:3px 10px;border-radius:20px;font-size:11px;font-weight:600}
  .GOOD,.ALL_CLEAR{background:#14532d;color:#86efac}
  .MODERATE{background:#713f12;color:#fde68a}
  .POOR,.UNHEALTHY,.UNHEALTHY_SEN,.LEFT_BLOCKED,.RIGHT_BLOCKED,.FRONT_BLOCKED,.BOTH_SIDES{background:#7f1d1d;color:#fca5a5}
  .HAZARDOUS,.VERY_UNHEALTHY{background:#581c87;color:#e9d5ff}
  .DETECTED{background:#7f1d1d;color:#fca5a5}
  .CLEAR{background:#14532d;color:#86efac}
  .ir-row{display:flex;gap:8px;align-items:center;margin-bottom:8px}
  .ir-label{font-size:12px;color:#94a3b8;width:50px}
  .aqi-bar{height:8px;border-radius:4px;background:#334155;margin-top:6px;overflow:hidden}
  .aqi-fill{height:100%;border-radius:4px;transition:width 0.5s}
  #pktNum{font-size:12px;color:#64748b}
  .signal-row{display:flex;gap:12px;margin-top:8px}
  .signal-item{flex:1;background:#0f172a;border-radius:8px;padding:10px;text-align:center}
  .signal-item .label{font-size:10px;color:#64748b}
  .signal-item .value{font-size:16px;font-weight:600;color:#38bdf8}
  table{width:100%;border-collapse:collapse;font-size:13px}
  td{padding:6px 4px;border-bottom:1px solid #1e293b;color:#94a3b8}
  td:last-child{text-align:right;color:#f1f5f9;font-weight:500}
</style>
</head>
<body>
<header>
  <h1>IoT Sensor Dashboard</h1>
  <div style="display:flex;gap:12px;align-items:center">
    <span id="pktNum">Packet: —</span>
    <span id="status">Disconnected</span>
  </div>
</header>
<div class="grid">
  <div class="card">
    <h2>Temperature & Humidity</h2>
    <div class="metrics">
      <div class="metric"><div class="label">Temp</div><div class="value" id="tc">—<span class="unit">°C</span></div></div>
      <div class="metric"><div class="label">Humidity</div><div class="value" id="hum">—<span class="unit">%</span></div></div>
      <div class="metric"><div class="label">Heat Index</div><div class="value" id="hic">—<span class="unit">°C</span></div></div>
      <div class="metric"><div class="label">Temp (F)</div><div class="value" id="tf">—<span class="unit">°F</span></div></div>
    </div>
  </div>
  <div class="card">
    <h2>Air Quality Index</h2>
    <div style="display:flex;align-items:baseline;gap:10px;margin-bottom:8px">
      <span style="font-size:36px;font-weight:700;color:#f1f5f9" id="aqi">—</span>
      <span id="aqiCat" class="badge">—</span>
    </div>
    <div class="aqi-bar"><div class="aqi-fill" id="aqiFill" style="width:0%;background:#16a34a"></div></div>
    <div style="font-size:11px;color:#64748b;margin-top:6px">CO2: <span id="co2">—</span> ppm &nbsp;|&nbsp; Raw ADC: <span id="raw">—</span></div>
  </div>
  <div class="card">
    <h2>IR Proximity Sensors</h2>
    <div class="ir-row"><span class="ir-label">Left</span><span id="irL" class="badge">—</span></div>
    <div class="ir-row"><span class="ir-label">Right</span><span id="irR" class="badge">—</span></div>
    <div class="ir-row"><span class="ir-label">Front</span><span id="irF" class="badge">—</span></div>
    <div style="margin-top:10px;padding-top:10px;border-top:1px solid #334155">
      <span style="font-size:12px;color:#64748b">Alert: </span>
      <span id="irA" class="badge">—</span>
      <span style="font-size:12px;color:#64748b;margin-left:10px">Objects: </span>
      <span style="font-size:14px;font-weight:600;color:#f1f5f9" id="irc">—</span>
    </div>
  </div>
  <div class="card">
    <h2>Gas Readings</h2>
    <table>
      <tr><td>CO</td><td><span id="co">—</span> ppm</td></tr>
      <tr><td>NH3</td><td><span id="nh3">—</span> ppm</td></tr>
      <tr><td>NOx</td><td><span id="nox">—</span> ppm</td></tr>
      <tr><td>O3</td><td><span id="o3">—</span> ppm</td></tr>
      <tr><td>Alcohol</td><td><span id="alc">—</span> ppm</td></tr>
      <tr><td>Toluene</td><td><span id="tol">—</span> ppm</td></tr>
      <tr><td>Acetone</td><td><span id="ace">—</span> ppm</td></tr>
      <tr><td>O2</td><td><span id="o2">—</span> %</td></tr>
    </table>
  </div>
  <div class="card">
    <h2>LoRa Link Quality</h2>
    <div class="signal-row">
      <div class="signal-item"><div class="label">RSSI</div><div class="value" id="rssi">—</div><div class="label">dBm</div></div>
      <div class="signal-item"><div class="label">SNR</div><div class="value" id="snr">—</div><div class="label">dB</div></div>
      <div class="signal-item"><div class="label">Voltage</div><div class="value" id="volt">—</div><div class="label">V</div></div>
    </div>
  </div>
</div>
<script>
const ws = new WebSocket('ws://' + location.hostname + ':81');
ws.onopen = () => {
  document.getElementById('status').textContent = 'Connected';
  document.getElementById('status').className = 'ok';
};
ws.onclose = () => {
  document.getElementById('status').textContent = 'Disconnected';
  document.getElementById('status').className = '';
};
ws.onmessage = (e) => {
  const d = JSON.parse(e.data);
  document.getElementById('pktNum').textContent = 'Packet: #' + d.pkt;
  document.getElementById('tc').innerHTML  = d.tc  + '<span class="unit">°C</span>';
  document.getElementById('tf').innerHTML  = d.tf  + '<span class="unit">°F</span>';
  document.getElementById('hum').innerHTML = d.hum + '<span class="unit">%</span>';
  document.getElementById('hic').innerHTML = d.hic + '<span class="unit">°C</span>';
  document.getElementById('aqi').textContent = d.aqi;
  const aqiEl = document.getElementById('aqiCat');
  aqiEl.textContent = d.aqiCat.replace(/_/g,' ');
  aqiEl.className = 'badge ' + d.aqiCat;
  const pct = Math.min(d.aqi / 300 * 100, 100);
  const col = d.aqi<=50?'#16a34a':d.aqi<=100?'#ca8a04':d.aqi<=150?'#ea580c':'#dc2626';
  document.getElementById('aqiFill').style.width = pct + '%';
  document.getElementById('aqiFill').style.background = col;
  document.getElementById('co2').textContent = d.co2;
  document.getElementById('raw').textContent = d.raw;
  ['irL','irR','irF'].forEach(id => {
    const el = document.getElementById(id);
    el.textContent = d[id];
    el.className = 'badge ' + d[id];
  });
  const irAEl = document.getElementById('irA');
  irAEl.textContent = d.irA.replace(/_/g,' ');
  irAEl.className = 'badge ' + d.irA;
  document.getElementById('irc').textContent = d.irc;
  document.getElementById('co').textContent  = d.co;
  document.getElementById('nh3').textContent = d.nh3;
  document.getElementById('nox').textContent = d.nox;
  document.getElementById('o3').textContent  = d.o3;
  document.getElementById('alc').textContent = d.alc;
  document.getElementById('tol').textContent = d.tol;
  document.getElementById('ace').textContent = d.ace;
  document.getElementById('o2').textContent  = d.o2;
  document.getElementById('rssi').textContent = d.rssi;
  document.getElementById('snr').textContent  = d.snr;
  document.getElementById('volt').textContent = d.volt;
};
</script>
</body>
</html>
)rawliteral";

void handleRoot() {
  httpServer.send_P(200, "text/html", INDEX_HTML);
}

void setup() {
  Serial.begin(115200);

  WiFi.begin(ssid, password);
  Serial.print("Connecting WiFi");
  while (WiFi.status() != WL_CONNECTED) { delay(500); Serial.print("."); }
  Serial.println("\nIP: " + WiFi.localIP().toString());

  SPI.begin(18, 19, 23, SS_PIN);
  LoRa.setPins(SS_PIN, RST_PIN, DIO0_PIN);
  if (!LoRa.begin(LORA_FREQ)) {
    Serial.println("LoRa FAILED!"); while (1);
  }
  LoRa.setSpreadingFactor(7);
  LoRa.setSignalBandwidth(125E3);
  LoRa.setCodingRate4(5);
  LoRa.setSyncWord(0xF3);

  httpServer.on("/", handleRoot);
  httpServer.begin();
  wsServer.begin();
  wsServer.onEvent(onWebSocketEvent);

  Serial.println("Ready! Open: http://" + WiFi.localIP().toString());
}

void loop() {
  httpServer.handleClient();
  wsServer.loop();

  int packetSize = LoRa.parsePacket();
  if (!packetSize) return;

  String received = "";
  while (LoRa.available()) received += (char)LoRa.read();

  data.rssi = LoRa.packetRssi();
  data.snr  = LoRa.packetSnr();

  Serial.println("RX: " + received);

  if (received.startsWith("PKT2:"))     parsePacket2(received);
  else if (received.startsWith("PKT:")) parsePacket1(received);

  String json = buildJSON();
  wsServer.broadcastTXT(json);
}