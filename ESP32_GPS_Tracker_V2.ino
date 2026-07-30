#include "Config.h"
#include <WiFi.h>
#include <WebServer.h>
#include <TinyGPSPlus.h>
#include <LittleFS.h>
#include <Update.h>
#include <ESPmDNS.h>
#include "esp_sleep.h"

WebServer server(HTTP_PORT);
TinyGPSPlus gps;

HardwareSerial GPSSerial(1);

String staSsid=DEFAULT_STA_SSID;
String staPassword=DEFAULT_STA_PASSWORD;

GpsState gpsState;
WifiState wifiState;
SystemState systemState;

void ledOn();
void ledOff();
void eraseTrack();
void addPoint(double lat,double lon);
uint32_t countExistingPoints();
double getHeading(double lat1,double lon1,double lat2,double lon2);
void printStatus();

void loadWifiCredentials();
void saveWifiCredentials(const String &ssid,const String &password);

void startConfigAPAndWait();

void handleRoot();
void handleData();
void handleDownload();

void handleAdmin();
void handleStatus();
void handleRestart();
void handleErase();

bool checkAuth();
void handleOTA();
void handleOTAUpload();

void setup(){
  delay(2000);
  Serial.begin(115200);
  Serial.println();
  Serial.println();
  Serial.println(FW_NAME);
  Serial.print("Version : ");
  Serial.println(FW_VERSION);
  pinMode(LED_PIN,OUTPUT);
  ledOff();
  pinMode(BTN1_PIN,INPUT_PULLUP);
  pinMode(BTN2_PIN,INPUT_PULLUP);
  if(!LittleFS.begin(true)){
    Serial.println("Erreur LittleFS");
    while(true){
      delay(1000);
    }
  }
  GPSSerial.begin(GPS_BAUDRATE,SERIAL_8N1,GPS_RX_PIN,GPS_TX_PIN);
  systemState.mode=digitalRead(BTN1_PIN)==LOW?RunMode::Record:RunMode::Export;
  if(systemState.mode==RunMode::Record){
    Serial.println("Mode enregistrement");
    eraseTrack();
    WiFi.mode(WIFI_OFF);
  }else{
    Serial.println("Mode export");
    gpsState.pointCount=countExistingPoints();
    loadWifiCredentials();
	
	
	    WiFi.mode(WIFI_STA);
    WiFi.setHostname(HOSTNAME);
    WiFi.begin(staSsid.c_str(),staPassword.c_str());
    Serial.print("Connexion WiFi : ");
    Serial.println(staSsid);
    uint32_t wifiStart=millis();
    while(WiFi.status()!=WL_CONNECTED && millis()-wifiStart<WIFI_CONNECT_TIMEOUT_MS){
      delay(500);
      Serial.print(".");
    }
    Serial.println();
    if(WiFi.status()!=WL_CONNECTED){
      Serial.println("Connexion impossible");
      startConfigAPAndWait();
    }
    wifiState.connected=true;
    Serial.print("IP : ");
    Serial.println(WiFi.localIP());
    if(MDNS.begin(HOSTNAME)){
      Serial.print("mDNS : http://");
      Serial.print(HOSTNAME);
      Serial.println(".local");
    }else{
      Serial.println("Erreur mDNS");
    }
    server.on("/",HTTP_GET,handleRoot);
    server.on("/data",HTTP_GET,handleData);
    server.on("/download",HTTP_GET,handleDownload);
    server.on("/admin",HTTP_GET,handleAdmin);
    server.on("/status",HTTP_GET,handleStatus);
    server.on("/restart",HTTP_GET,handleRestart);
    server.on("/erase",HTTP_GET,handleErase);
    server.on("/ota",HTTP_GET,handleOTA);
    server.on("/update",HTTP_POST,[](){
      server.sendHeader("Connection","close");
      server.send(200,"text/plain",Update.hasError()?"ECHEC":"OK");
      delay(1000);
      ESP.restart();
    },handleOTAUpload);
    server.onNotFound([](){
      server.send(404,"text/plain","404");
    });
    server.begin();
    Serial.println("Serveur Web démarré");
  }
  ledOn();
}

void loop(){
  if(systemState.mode==RunMode::Export){
    server.handleClient();
    MDNS.update();
    if(millis()-systemState.lastStatus>=STATUS_PERIOD_MS){
      systemState.lastStatus=millis();
      printStatus();
    }
    return;
  }
  while(GPSSerial.available()){
    gps.encode(GPSSerial.read());
  }
  if(digitalRead(BTN2_PIN)==LOW){
    Serial.println("BTN2 : RESET manuel de la trace");
    for(uint8_t i=0;i<3;i++){
      ledOff();
      delay(80);
      ledOn();
      delay(80);
    }
    eraseTrack();
    delay(500);
  }
  if(millis()-systemState.lastLog>=LOG_PERIOD_MS){
    systemState.lastLog=millis();
    if(gps.location.isValid()){
      addPoint(gps.location.lat(),gps.location.lng());
      ledOff();
      delay(30);
      ledOn();
    }
    printStatus();
  }
  if(gps.location.isUpdated()&&gps.location.isValid()){
    double lat=gps.location.lat();
    double lon=gps.location.lng();
    if(gpsState.lastLat!=0&&gpsState.lastLon!=0){
      gpsState.heading=getHeading(gpsState.lastLat,gpsState.lastLon,lat,lon);
    }
    gpsState.lastLat=lat;
    gpsState.lastLon=lon;
  }
}