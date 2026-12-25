#include "webfiles.h"
#include <Arduino.h>
#include <ESPmDNS.h>
#include <LittleFS.h>
#include <WebServer.h>
#include "alarm.h"
#include "radio.h"

#define ALARM_BUSY "Not possible while the alarm is sounding: press Snooze or Off first"
#define TMP_FILE "/upload.tmp"
#define RESERVE_BYTES 16384  // LittleFS needs some free space for itself

static WebServer server(80);
static QueueHandle_t commands;
static File upload;
static String upload_name, upload_error;
static size_t upload_size;

static const char PAGE[] PROGMEM = R"HTML(<!DOCTYPE html>
<html lang="en"><head><meta charset="utf-8"><meta name="viewport" content="width=device-width,initial-scale=1">
<title>Wekker</title><style>
body{font:16px system-ui,sans-serif;max-width:640px;margin:0 auto;padding:16px;background:#101418;color:#eee}
h1{font-size:24px}section{background:#1b2229;border-radius:10px;padding:16px;margin:16px 0}
.f{display:flex;flex-wrap:wrap;gap:8px;align-items:center;padding:10px 0;border-top:1px solid #333}
.n{flex:1 1 180px;overflow-wrap:anywhere}small{color:#9ab}
button{font:inherit;padding:8px 12px;border:0;border-radius:6px;background:#2196f3;color:#fff;cursor:pointer}
button.d{background:#b3261e}button:disabled{background:#455}input{font:inherit;color:inherit;max-width:100%}
#m{min-height:24px;color:#ffca6a;font-weight:bold;position:sticky;top:0;background:#101418;padding:8px 0}progress{width:100%}
</style></head><body><h1>Wekker: alarm sounds</h1><div id="m" role="status"></div>
<section><b>Upload</b> <small>MP3; an existing file with the same name is replaced</small>
<p><input type="file" id="u" accept=".mp3,audio/mpeg" aria-label="MP3 file"> <button id="b">Upload</button></p>
<progress id="p" max="1" value="0" hidden></progress></section>
<section><b>Sounds</b> <small id="s"></small><div id="l"></div><p><button id="x">Stop playing</button></p></section>
<script>
const $=i=>document.getElementById(i),msg=t=>$('m').textContent=t,kb=n=>Math.round(n/1024)+' KB';
async function post(u,o){const r=await fetch(u,{method:'POST',body:new URLSearchParams(o)});const t=await r.text();msg(t);load()}
function btn(t,f,c){const b=document.createElement('button');b.textContent=t;b.onclick=f;if(c)b.className=c;return b}
async function load(){const d=await(await fetch('/api/files')).json();$('s').textContent=kb(d.free)+' free';
$('l').replaceChildren();
if(!d.files.some(f=>f.name==d.alarm))msg('The alarm sound '+d.alarm+' is missing: the alarm will start with the radio.');
for(const f of d.files){const r=document.createElement('div');r.className='f';const n=document.createElement('span');n.className='n';
n.textContent=f.name+' ';const s=document.createElement('small');s.textContent=kb(f.size)+(f.name==d.alarm?' - alarm sound':'');n.append(s);
const a=btn('Use as alarm',()=>post('/api/alarm',{file:f.name}));a.disabled=f.name==d.alarm;
r.append(n,btn('Play',()=>post('/api/play',{file:f.name})),a,btn('Delete',()=>confirm('Delete '+f.name+'?')&&post('/api/delete',{file:f.name}),'d'));$('l').append(r)}}
$('x').onclick=()=>post('/api/stop',{});
$('b').onclick=()=>{const f=$('u').files[0];if(!f)return msg('Choose an MP3 file first.');
const x=new XMLHttpRequest(),d=new FormData();d.append('file',f);$('p').hidden=false;$('b').disabled=true;
x.upload.onprogress=e=>$('p').value=e.loaded/e.total;x.onloadend=()=>{$('p').hidden=true;$('b').disabled=false;msg(x.responseText||'Upload failed');load()};
x.open('POST','/api/upload?size='+f.size);x.send(d)};
load().catch(()=>msg('The clock does not respond.'));
</script></body></html>)HTML";

// Only plain names, so nothing outside the root folder can be reached
static String clean_name(String name) {
  int cut = max(name.lastIndexOf('/'), name.lastIndexOf('\\'));
  name = name.substring(cut + 1);
  for (size_t i = 0; i < name.length(); i++)
    if (!isalnum((unsigned char)name[i]) && !strchr("._- ", name[i])) name[i] = '_';
  name.trim();
  if (name.length() > 44) name = name.substring(0, 40) + ".mp3";
  String low = name;
  low.toLowerCase();
  if (!low.endsWith(".mp3") || low.length() < 5) return "";
  return "/" + name;
}

static size_t free_bytes() {
  size_t used = LittleFS.usedBytes() + RESERVE_BYTES, total = LittleFS.totalBytes();
  return used < total ? total - used : 0;
}

static void send_command(WebCommandType type, const String &file = "") {
  WebCommand c = {type, ""};
  strlcpy(c.file, file.c_str(), sizeof(c.file));
  xQueueSend(commands, &c, pdMS_TO_TICKS(500));
}

// Before changing a file: stop a preview, and leave a running alarm alone
static bool release_files() {
  if (alarm_phase() == ALARM_SOUND) return false;
  if (radio_file_open()) send_command(WEB_STOP);
  for (int i = 0; i < 30 && radio_file_open(); i++) delay(100);
  return !radio_file_open();
}

static bool requested_file(String &path) {
  path = clean_name(server.arg("file"));
  if (path.length() && LittleFS.exists(path)) return true;
  server.send(404, "text/plain", "File not found");
  return false;
}

static void handle_list() {
  String j = "{\"free\":" + String(free_bytes()) + ",\"alarm\":\"" + String(alarm_file + 1) + "\",\"files\":[";
  File root = LittleFS.open("/");
  bool first = true;
  for (File f = root.openNextFile(); f; f = root.openNextFile()) {
    String path = clean_name(f.name());
    if (f.isDirectory() || !path.length()) continue;
    j += String(first ? "" : ",") + "{\"name\":\"" + path.substring(1) + "\",\"size\":" + f.size() + "}";
    first = false;
  }
  server.send(200, "application/json", j + "]}");
}

static void handle_upload_data() {
  HTTPUpload &u = server.upload();
  if (u.status == UPLOAD_FILE_START) {
    upload_error = "";
    upload_size = 0;
    upload_name = clean_name(u.filename);
    if (LittleFS.exists(TMP_FILE)) LittleFS.remove(TMP_FILE);
    if (!upload_name.length()) upload_error = "Only MP3 files are accepted";
    else if ((size_t)server.arg("size").toInt() > free_bytes()) upload_error = "Not enough free space";
    else if (!(upload = LittleFS.open(TMP_FILE, "w"))) upload_error = "Cannot write to the file system";
  } else if (u.status == UPLOAD_FILE_WRITE && upload_error == "") {
    if (upload.write(u.buf, u.currentSize) != u.currentSize) upload_error = "Not enough free space";
    upload_size += u.currentSize;
  } else if (u.status == UPLOAD_FILE_END || u.status == UPLOAD_FILE_ABORTED) {
    if (upload) upload.close();
    if (u.status == UPLOAD_FILE_ABORTED) upload_error = "Upload interrupted";
  }
}

static void handle_upload_done() {
  if (upload_error == "" && !upload_size) upload_error = "The file is empty";
  if (upload_error == "" && !release_files()) upload_error = ALARM_BUSY;
  if (upload_error == "" && !LittleFS.rename(TMP_FILE, upload_name)) upload_error = "Cannot save the file";
  if (upload_error != "" && LittleFS.exists(TMP_FILE)) LittleFS.remove(TMP_FILE);
  server.send(upload_error == "" ? 200 : 400, "text/plain", upload_error == "" ? upload_name.substring(1) + " uploaded" : upload_error);
  upload_name = "";
  upload_size = 0;
}

static void handle_delete() {
  String path;
  if (!requested_file(path)) return;
  if (!release_files()) return server.send(409, "text/plain", ALARM_BUSY);
  bool ok = LittleFS.remove(path);
  server.send(ok ? 200 : 500, "text/plain", ok ? path.substring(1) + " deleted" : String("Cannot delete the file"));
}

static void handle_play() {
  String path;
  if (!requested_file(path)) return;
  if (alarm_phase() == ALARM_SOUND) return server.send(409, "text/plain", ALARM_BUSY);
  send_command(WEB_PLAY, path);
  server.send(200, "text/plain", "Playing " + path.substring(1));
}

static void handle_alarm() {
  String path;
  if (!requested_file(path)) return;
  send_command(WEB_SET_ALARM_FILE, path);
  delay(50);  // let the UI loop store it before the page reloads the list
  server.send(200, "text/plain", "Saved");
}

static void web_task(void *) {
  for (;;) {
    server.handleClient();
    delay(5);
  }
}

void webfiles_begin(const char *hostname) {
  commands = xQueueCreate(8, sizeof(WebCommand));
  if (LittleFS.exists(TMP_FILE)) LittleFS.remove(TMP_FILE);
  if (MDNS.begin(hostname)) MDNS.addService("http", "tcp", 80);
  server.on("/", HTTP_GET, [] { server.send_P(200, "text/html", PAGE); });
  server.on("/api/files", HTTP_GET, handle_list);
  server.on("/api/upload", HTTP_POST, handle_upload_done, handle_upload_data);
  server.on("/api/delete", HTTP_POST, handle_delete);
  server.on("/api/play", HTTP_POST, handle_play);
  server.on("/api/stop", HTTP_POST, [] { send_command(WEB_STOP); server.send(200, "text/plain", "Stopped"); });
  server.on("/api/alarm", HTTP_POST, handle_alarm);
  server.onNotFound([] { server.send(404, "text/plain", "Not found"); });
  server.begin();
  xTaskCreatePinnedToCore(web_task, "web", 8 * 1024, NULL, 1, NULL, 0);
}

bool webfiles_get_command(WebCommand *command) { return commands && xQueueReceive(commands, command, 0) == pdTRUE; }
