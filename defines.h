#define CURRENT_FIRMWARE_VERSION 12

#define PASSWORD "RoundClockPassword"
#define HOSTNAME "RondKlokje"

#define SSID_ADDR 0 // String[60]
#define WIFI_PASSWORD_ADDR (SSID_ADDR + sizeof(ssid)) // String[60]
#define BRIGHTNESS_ADDR (WIFI_PASSWORD_ADDR + sizeof(wifiPassword)) // int
#define AUTO_UPDATE_ADDR (BRIGHTNESS_ADDR + sizeof(int)) // uint8_t

// Automatic updates are only off when exactly this value is stored. Clocks that never stored it keep updating.
#define AUTO_UPDATE_OFF 0xA5
#define AUTO_UPDATE_ON 0x01

// The timezone to sync the date/time to, using NTP
#define TZ_Europe_Amsterdam "CET-1CEST,M3.5.0,M10.5.0/3"
#define MY_TZ TZ_Europe_Amsterdam

// NTP server list to use for syncing time.
#define NTP_SERVER "pool.ntp.org"

// Reboot when there has been no wifi connection for this long (in milliseconds)
#define WIFI_REBOOT_INTERVAL (60 * 60 * 1000UL)

#define NUMBER_OF_FACE_FILES 3

#define TFT_VCC 3V3  // 3V3
#define TFT_GND GND  // GND
#define TFT_DIN MOSI // SPI MOSI, IO23
#define TFT_CLK SCK  // SPI SCLK, IO18
#define TFT_CS  SS   // SPI CS  , IO5
#define TFT_DC  17   // IO      , IO17
#define TFT_RST 16   // IO      , IO16
#define TFT_BL  22   // IO      , IO22

#define SCREEN_DIAMETER 240

#define SECOND_SPLIT 5

#define BUFFER_SIZE 150
#define ERROR_VALUE -1

const int clock_center_x = SCREEN_DIAMETER / 2;
const int clock_center_y = SCREEN_DIAMETER / 2;

const float pi = 3.14159267 ;
  
#define CSS "<style>\
  body {\
    background: #fad7a0;\
    color: #154360;\
    padding: 20px;\
    font-size: 3em;\
    text-align: center;\
  }\
  div.container {\
    display: inline-block;\
    width: 90%;\
    min-height: 90%;\
    background: #f8c471;\
    box-shadow: 15px 20px 20px #88888888;\
    border-radius: 20px;\
    padding: 2%;\
    text-align: left;\
  }\
  h1 {\
    margin-top: 0;\
  }\
  input {\
    width: 100%;\
    border: 0;\
    border-bottom: 2px solid grey;\
    background: none;\
    color: #154360;\
    font-size: 1.2em;\
  }\
  input[type=\"range\"] {\
    width: 100%;\
  }\
  input[type=\"submit\"].inline {\
    position: static;\
    width: auto;\
    height: auto;\
    padding: .3em 1em;\
  }\
  input[type=\"submit\"] {\
    background: #154360;\
    color: #fad7a0;\
    border: 0;\
    border-radius: 5px;\
    width: 40%;\
    height: 10%;\
    cursor: pointer;\
    font-size: 1em;\
    position: absolute;\
    left: 30%;\
    bottom: 20%;\
  }\
  div div {\
    position: absolute;\
    right: 2%;\
    bottom: 2%;\
    font-size: .6em;\
  }\
</style>"
