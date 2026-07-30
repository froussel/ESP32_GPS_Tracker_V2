void loadWifiCredentials(){
  staSsid=DEFAULT_STA_SSID;
  staPassword=DEFAULT_STA_PASSWORD;
  if(!LittleFS.exists(WIFI_CFG_FILE)){
    wifiState.ssid=staSsid;
    wifiState.password=staPassword;
    return;
  }
  File file=LittleFS.open(WIFI_CFG_FILE,"r");
  if(!file){
    wifiState.ssid=staSsid;
    wifiState.password=staPassword;
    return;
  }
  staSsid=file.readStringUntil('\n');
  staPassword=file.readStringUntil('\n');
  file.close();
  staSsid.trim();
  staPassword.trim();
  if(staSsid.length()==0){
    staSsid=DEFAULT_STA_SSID;
    staPassword=DEFAULT_STA_PASSWORD;
  }
  wifiState.ssid=staSsid;
  wifiState.password=staPassword;
}

void saveWifiCredentials(const String &ssid,const String &password){
  File file=LittleFS.open(WIFI_CFG_FILE,"w");
  if(!file){
    DBGLN("Impossible de creer wifi.cfg");
    return;
  }
  file.println(ssid);
  file.println(password);
  file.close();
  staSsid=ssid;
  staPassword=password;
  wifiState.ssid=ssid;
  wifiState.password=password;
  DBGLN("Configuration WiFi enregistree");
}

