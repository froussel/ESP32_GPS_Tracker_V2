void eraseTrack(){
  if(LittleFS.exists(TRACK_FILE)){
    LittleFS.remove(TRACK_FILE);
  }
  File file=LittleFS.open(TRACK_FILE,"w");
  if(file){
    file.close();
  }
  gpsState.pointCount=0;
  gpsState.lastLat=0;
  gpsState.lastLon=0;
  gpsState.heading=0;
  DBGLN("Trace effacee");
}

void addPoint(double lat,double lon){
  Point p;
  p.lat=lat;
  p.lon=lon;
  File file=LittleFS.open(TRACK_FILE,FILE_APPEND);
  if(!file){
    DBG("Impossible d'ouvrir %s\n",TRACK_FILE);
    return;
  }
  if(file.write((uint8_t*)&p,sizeof(Point))!=sizeof(Point)){
    DBGLN("Erreur ecriture");
    file.close();
    return;
  }
  file.close();
  gpsState.pointCount++;
}

uint32_t countExistingPoints(){
  if(!LittleFS.exists(TRACK_FILE)){
    return 0;
  }
  File file=LittleFS.open(TRACK_FILE,"r");
  if(!file){
    return 0;
  }
  uint32_t count=file.size()/sizeof(Point);
  file.close();
  return count;
}


double getHeading(double lat1,double lon1,double lat2,double lon2){
  double phi1=lat1*DEG_TO_RAD;
  double phi2=lat2*DEG_TO_RAD;
  double dLon=(lon2-lon1)*DEG_TO_RAD;
  double y=sin(dLon)*cos(phi2);
  double x=cos(phi1)*sin(phi2)-sin(phi1)*cos(phi2)*cos(dLon);
  double heading=atan2(y,x)*RAD_TO_DEG;
  if(heading<0){
    heading+=360.0;
  }
  return heading;
}

void printStatus(){
  DBG("Sat:%02d ",gps.satellites.isValid()?gps.satellites.value():0);
  if(gps.location.isValid()){
    DBG("Lat:%.6f ",gps.location.lat());
    DBG("Lon:%.6f ",gps.location.lng());
  }else{
    DBG("Lat:--- Lon:--- ");
  }
  DBG("Cap:%.1f ",gpsState.heading);
  DBG("Pts:%lu ",(unsigned long)gpsState.pointCount);
  if(wifiState.connected){
    DBG("IP:%s",WiFi.localIP().toString().c_str());
  }
  Serial.println();
}

void handleData(){
  File file=LittleFS.open(TRACK_FILE,"r");
  server.setContentLength(CONTENT_LENGTH_UNKNOWN);
  server.send(200,"application/json","");
  server.sendContent("{\"heading\":");
  server.sendContent(String(gpsState.heading,1));
  server.sendContent(",\"satellites\":");
  server.sendContent(String(gps.satellites.isValid()?gps.satellites.value():0));
  server.sendContent(",\"points\":[");
  bool first=true;
  Point p;
  while(file&&file.available()>=sizeof(Point)){
    file.read((uint8_t*)&p,sizeof(Point));
    if(!first){
      server.sendContent(",");
    }
    first=false;
    server.sendContent("{\"lat\":");
    server.sendContent(String(p.lat,6));
    server.sendContent(",\"lon\":");
    server.sendContent(String(p.lon,6));
    server.sendContent("}");
  }
  if(file){
    file.close();
  }
  server.sendContent("]}");
}

void handleDownload(){
  if(!LittleFS.exists(TRACK_FILE)){
    server.send(404,"text/plain","Aucune trace");
    return;
  }
  File file=LittleFS.open(TRACK_FILE,"r");
  if(!file){
    server.send(500,"text/plain","Erreur ouverture");
    return;
  }
  server.setContentLength(CONTENT_LENGTH_UNKNOWN);
  server.sendHeader("Content-Disposition","attachment; filename=\"trace.gpx\"");
  server.send(200,"application/gpx+xml","");
  server.sendContent("<?xml version=\"1.0\" encoding=\"UTF-8\"?>\n");
  server.sendContent("<gpx version=\"1.1\" creator=\"ESP32 GPS Tracker\" xmlns=\"http://www.topografix.com/GPX/1/1\">\n");
  server.sendContent("<trk>\n");
  server.sendContent("<name>Trace GPS</name>\n");
  server.sendContent("<trkseg>\n");
  Point p;
  while(file.available()>=sizeof(Point)){
    file.read((uint8_t*)&p,sizeof(Point));
    server.sendContent("<trkpt lat=\"");
    server.sendContent(String(p.lat,6));
    server.sendContent("\" lon=\"");
    server.sendContent(String(p.lon,6));
    server.sendContent("\"></trkpt>\n");
  }
  file.close();
  server.sendContent("</trkseg>\n");
  server.sendContent("</trk>\n");
  server.sendContent("</gpx>\n");
}