#ifndef CONFIG_H
#define CONFIG_H

//=============================================================================
// ESP32 GPS Tracker V2
//=============================================================================

constexpr char FW_NAME[]="ESP32 GPS Tracker";
constexpr char FW_VERSION[]=__DATE__" "__TIME__;
constexpr char HOSTNAME[]="esp32-gps";

//=============================================================================
// OTA
//=============================================================================

constexpr char OTA_USER[]="admin";
constexpr char OTA_PASSWORD[]="gps123";

//=============================================================================
// WiFi
//=============================================================================

constexpr char DEFAULT_STA_SSID[]="Bison";
constexpr char DEFAULT_STA_PASSWORD[]="00700700";
constexpr char AP_SSID[]="ESP32-GPS-Config";
constexpr char AP_PASSWORD[]="";

//=============================================================================
// GPIO
//=============================================================================

constexpr uint8_t GPS_RX_PIN=20;
constexpr uint8_t GPS_TX_PIN=21;
constexpr uint8_t BTN1_PIN=9;
constexpr uint8_t BTN2_PIN=10;
constexpr uint8_t LED_PIN=8;
constexpr bool LED_ACTIVE_LOW=true;

//=============================================================================
// GPS
//=============================================================================

constexpr uint32_t GPS_BAUDRATE=9600;
constexpr uint32_t LOG_PERIOD_MS=1000;
constexpr uint32_t STATUS_PERIOD_MS=5000;

//=============================================================================
// WiFi
//=============================================================================

constexpr uint32_t WIFI_CONNECT_TIMEOUT_MS=15000;
constexpr uint32_t AP_LISTEN_TIMEOUT_MS=30000;

//=============================================================================
// LittleFS
//=============================================================================

constexpr char TRACK_FILE[]="/track.dat";
constexpr char WIFI_CFG_FILE[]="/wifi.cfg";

//=============================================================================
// OTA
//=============================================================================

constexpr uint16_t HTTP_PORT=80;
constexpr size_t OTA_BUFFER_SIZE=4096;

//=============================================================================
// Version
//=============================================================================

constexpr char BUILD_DATE[]=__DATE__;
constexpr char BUILD_TIME[]=__TIME__;

//=============================================================================
// Types
//=============================================================================

struct Point{
  float lat;
  float lon;
};

enum class RunMode:uint8_t{
  Record,
  Export
};

struct GpsState{
  double lastLat=0;
  double lastLon=0;
  double heading=0;
  uint32_t pointCount=0;
};

struct WifiState{
  String ssid=DEFAULT_STA_SSID;
  String password=DEFAULT_STA_PASSWORD;
  bool connected=false;
  bool credentialsReceived=false;
};

struct SystemState{
  RunMode mode=RunMode::Export;
  uint32_t lastLog=0;
  uint32_t lastStatus=0;
};

//=============================================================================
// Debug
//=============================================================================

#define DEBUG_SERIAL 1

#if DEBUG_SERIAL
#define DBG(...) Serial.printf(__VA_ARGS__)
#define DBGLN(x) Serial.println(x)
#else
#define DBG(...)
#define DBGLN(x)
#endif

#endif