#include <Arduino.h>
#include <Scheduler.h>
#include <U8g2lib.h>
#include <Wire.h>
#include <ESP8266WiFi.h>
#include <PubSubClient.h>
#include <NTPClient.h>
#include <WiFiUdp.h>

//Adafruit_MPU6050 mpu;

// U8G2 Oled Driver Select
//U8G2_SSD1306_128X64_NONAME_F_HW_I2C u8g2(U8G2_R0, /* reset=*/ U8X8_PIN_NONE);
U8G2_SSD1306_128X64_NONAME_1_HW_I2C u8g2(U8G2_R0, U8X8_PIN_NONE);

//Wifi and MQTT Declaration
WiFiClient espClient;
PubSubClient client(espClient);

//time
WiFiUDP ntpUDP;
NTPClient timeClient(ntpUDP, "pool.ntp.org"); //ntp server, you can use your local ntp server

//Week Days
String weekDays[7]={"MIN", "SEN", "SEL", "RAB", "KAM", "JUM", "SAB"};

//Month names
String months[12]={"JAN", "FEB", "MAR", "APR", "MAY", "JUN", "JUL", "AUG", "SEP", "OCT", "NOV", "DEC"};

//MACROS
  #define COUNT(x)                    sizeof(x)/sizeof(*x)
  #define TEXT_HOR_ALIGN_CENTER(t)    ((u8g2.getDisplayWidth() - (u8g2.getUTF8Width(t))) / 2)
  #define TEXT_HOR_ALIGN_RIGHT(t)     (u8g2.getDisplayWidth()  -  u8g2.getUTF8Width(t))

//DECLARE DEMO FUNCTIONS
//
void demoLed(byte menuSelec);
void demoBuzzer(byte menuSelec);
void demoOled(byte menuSelec);
void demoButton(byte menuSelec);
void demoPotentiometer(byte menuSelec);
void demoLight(byte menuSelec);
void demoSound(byte menuSelec);
void demoTempHumidify(byte menuSelec);
void demoAirPress(byte menuSelec);
void demoAxis(byte menuSelec);

// Wifi Setting

const char* ssid = "enter your wifi ssid"; //wifi ssid
const char* password = "enter your wifi password";//wifi password
const char* mqtt_server = "enter your mqtt server";//mqtt server

//Menu Item

const char *txtMENU[] = {
    "LED",
   // "BUZZER",
  //  "OLED",
   // "BUTTON",
    //"POTENTIOMETER",
    "LIGHT",
    //"SOUND",
    "TEMP. & HUMIDITY",
    //"AIR PRESSURE",
    //"ACCELEMETER"
};

const char *dscMENU[] = {
      "BLINKING LED",
   // "PLAYING GAME MELODIES",
   // "SHOWING A 3D CUBE EFFECT",
   // "COUNTING BUTTON PRESSES",
   // "MODIFYING CONTRAST LEVEL",
      "TURN ON HOME LIGHT",
   // "",
      "GET HUMID AND TEMP INFO",
   // "",
    //"MOVING A BALL BY YOURSELF"
};

const byte itemsMENU = COUNT(txtMENU);

//Menu Declaration
typedef void (*func_type)(byte menuSelec);
static func_type funcDEMO[itemsMENU] = {
    &demoLed,
    //&demoBuzzer,
    //&demoOled,
    //&demoButton,
    //&demoPotentiometer,
    &demoLight,
    //&demoSound,
    &demoTempHumidify,
    //&demoAirPress,
    //&demoAxis
};

const unsigned char xbmMENU[itemsMENU][32] U8X8_PROGMEM = //16x16px
{
    { 0x00, 0x00, 0xe0, 0x01, 0xe0, 0x01, 0x60, 0x3f, 0x7f, 0x7f, 0x7f, 0xc1, 0x60, 0x81, 0x60, 0x8f, 0x60, 0x8f, 0x60, 0x81, 0x7f, 0xc1, 0x7f, 0x7f, 0x60, 0x3f, 0xe0, 0x01, 0xe0, 0x01, 0x00, 0x00 },
    //{ 0x00, 0x00, 0x80, 0x01, 0xc0, 0x01, 0xe0, 0x01, 0xb0, 0x11, 0x9e, 0x21, 0x8e, 0x45, 0x86, 0x49, 0x86, 0x49, 0x8e, 0x45, 0x9e, 0x21, 0xb0, 0x11, 0xe0, 0x01, 0xc0, 0x01, 0x80, 0x01, 0x00, 0x00 },
    //{ 0x00, 0x00, 0x00, 0x00, 0xfe, 0x7f, 0xfe, 0x7f, 0x06, 0x60, 0x06, 0x60, 0x06, 0x60, 0x06, 0x60, 0x06, 0x60, 0xfe, 0x7f, 0xfe, 0x7f, 0x80, 0x01, 0x80, 0x01, 0xf0, 0x0f, 0xf0, 0x0f, 0x00, 0x00 },
    //{ 0x00, 0x00, 0xe0, 0x07, 0xe0, 0x07, 0xe0, 0x07, 0xe0, 0x07, 0xfe, 0x7f, 0xfe, 0x7f, 0x06, 0x60, 0x06, 0x60, 0x36, 0x6c, 0xfe, 0x7f, 0xfe, 0x7f, 0x30, 0x0c, 0x30, 0x0c, 0x30, 0x0c, 0x00, 0x00 },
    //{ 0x80, 0x01, 0xc0, 0x03, 0xc0, 0x03, 0xc0, 0x03, 0xc0, 0x03, 0xc0, 0x03, 0xfe, 0x7f, 0xff, 0xff, 0x03, 0xc0, 0x03, 0xc0, 0x9b, 0xd9, 0xff, 0xff, 0xfe, 0x7f, 0x98, 0x19, 0x98, 0x19, 0x98, 0x19 },
    { 0x00, 0x00, 0x80, 0x01, 0xc0, 0x03, 0xc0, 0x03, 0xc0, 0x03, 0x60, 0x06, 0x30, 0x0c, 0x18, 0x18, 0x18, 0x18, 0x18, 0x18, 0x1a, 0x58, 0x31, 0x8c, 0xe4, 0x27, 0xc2, 0x43, 0x10, 0x08, 0x08, 0x10 },
   // { 0x00, 0x00, 0xc0, 0x03, 0xe0, 0x07, 0x60, 0x06, 0x60, 0x06, 0x60, 0x06, 0x60, 0x06, 0xec, 0x37, 0xcc, 0x33, 0x1c, 0x38, 0xf8, 0x1f, 0xe0, 0x07, 0x80, 0x01, 0x80, 0x01, 0xe0, 0x07, 0xf0, 0x0f },
    { 0xe0, 0x00, 0xf0, 0x01, 0x18, 0x03, 0x58, 0x7b, 0x58, 0x03, 0x58, 0x03, 0x58, 0x7b, 0x58, 0x03, 0x58, 0x03, 0x4c, 0x66, 0xe6, 0x0c, 0xf6, 0x0d, 0xe6, 0x6c, 0x0c, 0x06, 0xf8, 0x03, 0xf0, 0x01 },
   // { 0x00, 0x00, 0x00, 0x06, 0x00, 0x0d, 0x00, 0x0c, 0xfc, 0x0f, 0xfc, 0x07, 0x00, 0x00, 0xfc, 0x0f, 0xfc, 0x3f, 0x00, 0x30, 0xfc, 0x34, 0xfc, 0x1d, 0x80, 0x01, 0x90, 0x01, 0xe0, 0x00, 0x00, 0x00 },
    //{ 0x00, 0x00, 0xfc, 0x3f, 0xfe, 0x7f, 0x06, 0x60, 0xf6, 0x6f, 0xf6, 0x6f, 0x06, 0x67, 0x86, 0x63, 0xc6, 0x61, 0xe6, 0x60, 0xf6, 0x6f, 0xf6, 0x6f, 0x06, 0x60, 0xfe, 0x7f, 0xfc, 0x3f, 0x00, 0x00 }
 };

const unsigned char xMenuUp[]     U8X8_PROGMEM = { /*16x16px*/ 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xc0, 0x00, 0xe0, 0x01, 0xf0, 0x03, 0x38, 0x07, 0x1c, 0x0e, 0x0e, 0x1c, 0x07, 0x38, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 };
const unsigned char xMenuDown[]   U8X8_PROGMEM = { /*16x16px*/ 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x07, 0x38, 0x0e, 0x1c, 0x1c, 0x0e, 0x38, 0x07, 0xf0, 0x03, 0xe0, 0x01, 0xc0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 };
const unsigned char xMenuLeft[]   U8X8_PROGMEM = { /*10x10px*/ 0xe0, 0x00, 0x70, 0x00, 0x38, 0x00, 0x1c, 0x00, 0x0e, 0x00, 0x0e, 0x00, 0x1c, 0x00, 0x38, 0x00, 0x70, 0x00, 0xe0, 0x00 };
const unsigned char xMenuRight[]  U8X8_PROGMEM = { /*10x10px*/ 0x1c, 0x00, 0x38, 0x00, 0x70, 0x00, 0xe0, 0x00, 0xc0, 0x01, 0xc0, 0x01, 0xe0, 0x00, 0x70, 0x00, 0x38, 0x00, 0x1c, 0x00 };

// Navigation Button
const int buttonUp = D6;
const int buttonDown = D4;
const int buttonSelect = D7;
const int buttonBack = D5;

//MQTT TOPICS
String input1 ="/bedroom/lamp";
String input2 ="/temp";
String input3 ="/humid";

//LOCAL VARIABLES
String formattedTime;
String currentDate;
int menuSelec = 0;
byte screen_index = 0;
byte lampState;
int signal_info;
float temp;
int humid;

void setup_wifi() {

  delay(10);
  // We start by connecting to a WiFi network
  Serial.println();
  Serial.print("Connecting to ");
  Serial.println(ssid);

  WiFi.mode(WIFI_STA);
  WiFi.begin(ssid, password);

  u8g2.firstPage();
        do{
            u8g2.setFont(u8g2_font_nokiafc22_tu);
            u8g2.setCursor(14, 30);
            u8g2.print("CONNECTING TO ...");
            u8g2.setCursor( TEXT_HOR_ALIGN_CENTER(String(ssid).c_str()), 40 );
            u8g2.print(ssid);
        }
        while( u8g2.nextPage() );
  
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  randomSeed(micros());

  Serial.println("");
  Serial.println("WiFi connected");
  Serial.println("IP address: ");
  Serial.println(WiFi.localIP());

  // Initialize a NTPClient to get time
  timeClient.begin();
  // Set offset time in seconds to adjust for your timezone, for example:
  // GMT +1 = 3600
  // GMT +8 = 28800
  // GMT -1 = -3600
  // GMT 0 = 0
  timeClient.setTimeOffset(25200);
  
}

class MqttTask : public Task {
protected:
    void setup(){
      delay(500);
      setup_wifi();
      client.setServer(mqtt_server, 1883);
      client.setCallback(callback);
      timeClient.update();
    }
    void loop() {
      
        unsigned long epochTime = timeClient.getEpochTime();
        int currentHour = timeClient.getHours();
        int currentMinute = timeClient.getMinutes();
        formattedTime = timeClient.getFormattedTime();
        String weekDay = weekDays[timeClient.getDay()];
        //Get a time structure
        struct tm *ptm = gmtime ((time_t *)&epochTime); 
        int monthDay = ptm->tm_mday;
        int currentMonth = ptm->tm_mon+1;
        String currentMonthName = months[currentMonth-1];
        int currentYear = ptm->tm_year+1900;
        //Print complete date:
        currentDate = weekDay + String(monthDay)+ "-" + String(currentMonth) + "-" + String(currentYear);
  
         if (!client.connected()) {
          reconnect();
          }
          client.loop();
          
          signal_info=(2*(WiFi.RSSI()+100));
          if(signal_info >100){signal_info=100;}
          if(signal_info <0){signal_info=0;}
          delay(500);
    }

private:
    uint8_t state;
} mqtt_task;

class UiTask : public Task {
protected:
    
    void loop() {
         int8_t event;
          switch (screen_index) {
        case 0:    // Home Menu
            drawHome();
          break;
        case 1:    // Menu Selection
          event = u8g2.getMenuEvent();
           if ( event == U8X8_MSG_GPIO_MENU_UP )
           menuSelec +=1;
           if ( event == U8X8_MSG_GPIO_MENU_DOWN )
           menuSelec -=1;
           if (menuSelec >(itemsMENU-1) || menuSelec <0){
            menuSelec = 0;
            }
            if ( event == U8X8_MSG_GPIO_MENU_SELECT ){
              screen_index = 2;
            }
            if ( event == U8X8_MSG_GPIO_MENU_HOME ){
              screen_index = 0;
            }
            printMenu(menuSelec);
          break;
        case 2:    // Menu Child
            funcDEMO[menuSelec](menuSelec);
          break;
      }
         
    }

private:
    uint8_t state;
} ui_task;


void setup(void) {

 u8g2.begin(/*Select=*/ buttonSelect, /*Right/Next=*/ U8X8_PIN_NONE, /*Left/Prev=*/ U8X8_PIN_NONE, /*Up=*/ buttonUp, /*Down=*/ buttonDown, /*Home/Cancel=*/ buttonBack); // Arduboy DevKit

 pinMode(buttonUp, INPUT_PULLUP);
 pinMode(buttonDown, INPUT_PULLUP);
 pinMode(buttonSelect, INPUT_PULLUP);
 pinMode(buttonBack, INPUT_PULLUP);
 Serial.begin(115200);

 
 
 Scheduler.start(&mqtt_task);
 Scheduler.start(&ui_task);
 Scheduler.begin();
 
  
}


void loop() {}


void drawHome(){
    int8_t event;
    event = u8g2.getMenuEvent();
    if (event == U8X8_MSG_GPIO_MENU_SELECT){
      screen_index = 1;
    }
    u8g2.firstPage();
        do{
            u8g2.drawHLine(2, 1, 124);
            u8g2.drawHLine(1, 2, 126);
            u8g2.drawHLine(0, 3, 128);
            u8g2.drawBox(0, 4, 128, 12);
        
            u8g2.setColorIndex(0);
            u8g2.setFont(u8g2_font_siji_t_6x10);
            u8g2.drawGlyph(112, 12, 0xe252);
            if (signal_info > 50){u8g2.drawGlyph(96, 12, 0xE048);}
            else{u8g2.drawGlyph(96, 12, 0xE047);}

            u8g2.setFont(u8g2_font_nokiafc22_tu);
            u8g2.drawStr(4, 12, String(ssid).c_str());

            u8g2.setColorIndex(1);
            //----------------------------------------------------------------------
            u8g2.setFont(u8g2_font_freedoomr10_mu);
            u8g2.setCursor( TEXT_HOR_ALIGN_CENTER(String(formattedTime).c_str()),35);
            u8g2.print(formattedTime);
            u8g2.setCursor( TEXT_HOR_ALIGN_CENTER(String(currentDate).c_str()),50);
            u8g2.print(currentDate);
            u8g2.setFont(u8g2_font_nokiafc22_tu);
            u8g2.setCursor( TEXT_HOR_ALIGN_RIGHT("MENU")-5, 62 );
            u8g2.print("MENU");
        }
        while( u8g2.nextPage() );
}

void demoLed(byte menuSelec){
    int8_t event;
    event = u8g2.getMenuEvent();
    if (event == U8X8_MSG_GPIO_MENU_HOME){
      screen_index = 1;
    }
    u8g2.firstPage();
        do{
            drawFrame();
            drawHeader(menuSelec);
            
            //Code -- Here --
        }
        while( u8g2.nextPage() );
}

//void demoBuzzer(byte menuSelec){
//  int8_t event;
//    event = u8g2.getMenuEvent();
//    if (event == U8X8_MSG_GPIO_MENU_HOME){
//      screen_index = 1;
//    }
//    u8g2.firstPage();
//        do{
//            drawFrame();
//            drawHeader(menuSelec);
//            
//            //Code -- Here --
//        }
//        while( u8g2.nextPage() );
//}

//void demoOled(byte menuSelec){
//  int8_t event;
//    event = u8g2.getMenuEvent();
//    if (event == U8X8_MSG_GPIO_MENU_HOME){
//      screen_index = 1;
//    }
//    u8g2.firstPage();
//        do{
//            drawFrame();
//            drawHeader(menuSelec);
//            
//            //Code -- Here --
//        }
//        while( u8g2.nextPage() );
//}

//void demoButton(byte menuSelec){
//  int8_t event;
//    event = u8g2.getMenuEvent();
//    if (event == U8X8_MSG_GPIO_MENU_HOME){
//      screen_index = 1;
//    }
//    u8g2.firstPage();
//        do{
//            drawFrame();
//            drawHeader(menuSelec);
//            
//            //Code -- Here --
//        }
//        while( u8g2.nextPage() );
//}

//void demoPotentiometer(byte menuSelec){
//  int8_t event;
//    event = u8g2.getMenuEvent();
//    if (event == U8X8_MSG_GPIO_MENU_HOME){
//      screen_index = 1;
//    }
//    u8g2.firstPage();
//        do{
//            drawFrame();
//            drawHeader(menuSelec);
//            
//            //Code -- Here --
//        }
//        while( u8g2.nextPage() );
//}

void demoLight(byte menuSelec){
    int8_t event;
    event = u8g2.getMenuEvent();
    if (event == U8X8_MSG_GPIO_MENU_HOME){
      screen_index = 1;
    }
    if (event == U8X8_MSG_GPIO_MENU_SELECT){
      if (lampState == 0){
        client.publish("/set/bedroom/lamp", "true");
      }
      else{
        client.publish("/set/bedroom/lamp", "false");
      }
      
    }
    u8g2.firstPage();
        do{
            drawFrame();
            drawHeader(menuSelec);
            u8g2.setFont(u8g2_font_nokiafc22_tu);
            u8g2.drawXBMP(51, 23, 16, 16, xbmMENU[menuSelec]);
            u8g2.setCursor(14, 51);
            u8g2.print("LAMPU UTAMA: ");
            u8g2.setCursor( TEXT_HOR_ALIGN_RIGHT(String(lampState).c_str())-14, 51 );
            u8g2.print(lampState);
        }
        while( u8g2.nextPage() );
}

//void demoSound(byte menuSelec){
//  int8_t event;
//    event = u8g2.getMenuEvent();
//    if (event == U8X8_MSG_GPIO_MENU_HOME){
//      screen_index = 1;
//    }
//    u8g2.firstPage();
//        do{
//            drawFrame();
//            drawHeader(menuSelec);
//            
//            //Code -- Here --
//        }
//        while( u8g2.nextPage() );
//}

void demoTempHumidify(byte menuSelec){
  int8_t event;
    event = u8g2.getMenuEvent();
    if (event == U8X8_MSG_GPIO_MENU_HOME){
      screen_index = 1;
    }
    u8g2.firstPage();
        do{
            drawFrame();
            drawHeader(menuSelec);
            
            u8g2.setCursor(14, 31);
            u8g2.print(F("HUMIDITY:"));
            u8g2.setCursor( TEXT_HOR_ALIGN_RIGHT(String(humid).c_str())-22, 31 );
            u8g2.print(humid);
            u8g2.setCursor(109, 31);
            u8g2.print(F("%"));

            u8g2.setCursor(14, 44);
            u8g2.print(F("TEMP:"));
            u8g2.setCursor( TEXT_HOR_ALIGN_RIGHT(String(temp).c_str())-22, 44 );
            u8g2.print(temp);
            u8g2.setCursor(109, 44);
            u8g2.print(F("C"));
        }
        while( u8g2.nextPage() );
}

//void demoAirPress(byte menuSelec){
//  int8_t event;
//    event = u8g2.getMenuEvent();
//    if (event == U8X8_MSG_GPIO_MENU_HOME){
//      screen_index = 1;
//    }
//    u8g2.firstPage();
//        do{
//            drawFrame();
//            drawHeader(menuSelec);
//            
//            //Code -- Here --
//        }
//        while( u8g2.nextPage() );
//}

//void demoAxis(byte menuSelec){
//  int8_t event;
//  
//    static const byte sfx    = 50;  //Start Frame X
//    static const byte sfy    = 17;  //Start Frame Y
//    static const byte width  = 77;
//    static const byte height = 46;
//   // static const byte szBall = 2;   //Size Ball
//
//    //Don't modify these:
//    static const byte efx    = sfx + width;
//    static const byte efy    = sfy + height;
//    static const byte sbfx   = sfx + 6;
//    static const byte sbfy   = sfy + 6;
//    static const byte ebfx   = efx - 6;
//    static const byte ebfy   = efy - 6;
//    static       byte x      = sfx + width  / 2;
//    static       byte y      = sfy + height / 2;
//    float        ax, ay, az;
//  
//    event = u8g2.getMenuEvent();
//    if (event == U8X8_MSG_GPIO_MENU_HOME){
//      screen_index = 1;
//    }
//        
//        sensors_event_t a, g, temp;
//        mpu.getEvent(&a, &g, &temp);
//  
//        ax         = a.acceleration.y; //Check commentary.
//        ay         = a.acceleration.x;        //Check commentary.
//        az         = a.acceleration.z;
//
//        if( x >= sbfx )
//        {
//            if( ax < -0.2 && ax > -0.5 && x-1 >= sbfx ){
//                x -= 1;
//            }
//            else if( ax <= -0.5 && ax > -0.8 && x-2 >= sbfx ){
//                x -= 2;
//            }
//            else if( ax <= -0.8 && x-3 >= sbfx ){
//                x -= 3;
//            }
//        }
//
//        if( x <= ebfx )
//        {
//            if( ax > 0.2 && ax < 0.5 && x+1 <= ebfx ){
//                x += 1;
//            }
//            else if( ax >= 0.5 && ax < 0.8 && x+2 <= ebfx ){
//                x += 2;
//            }
//            else if( ax >= 0.8 && x+3 <= ebfx ){
//                x += 3;
//            }
//        }
//
//
//        if( y >= sbfy )
//        {
//            if( ay > 0.2 && ay < 0.5 && y-1 >= sbfy ){
//                y -= 1;
//            }
//            else if( ay >= 0.5 && ay < 0.8 && y-2 >= sbfy ){
//                y -= 2;
//            }
//            else if( ay >= 0.8 && y-3 >= sbfy ){
//                y -= 3;
//            }
//        }
//
//        if( y <= ebfy )
//        {
//            if( ay < -0.2 && ay > -0.5 && y+1 <= ebfy ){
//                y += 1;
//            }
//            else if( ay <= -0.5 && ay > -0.8 && y+2 <= ebfy ){
//                y += 2;
//            }
//            else if( ay <= -0.8 && y+3 <= ebfy ){
//                y += 3;
//            }
//        }
//    
//    u8g2.firstPage();
//        do{
//            drawFrame();
//            drawHeader(menuSelec);
//
//
//            u8g2.setFont(u8g2_font_nokiafc22_tu);
//
//            u8g2.setCursor(4, 31);
//            u8g2.print(F("X:"));
//            u8g2.setCursor(20, 31);
//            u8g2.print(ax);
//
//            u8g2.setCursor(4, 44);
//            u8g2.print(F("Y:"));
//            u8g2.setCursor(20, 44);
//            u8g2.print(ay);
//
//            u8g2.setCursor(4, 57);
//            u8g2.print(F("Z:"));
//            u8g2.setCursor(20, 57);
//            u8g2.print(az);
//
//          //u8g2.drawLine(sfx, sfy, efx, sfy);
//          //u8g2.drawLine(efx, sfy, efx, efy);
//          //u8g2.drawLine(efx, efy, sfx, efy);
//            u8g2.drawLine(sfx, sfy, sfx, efy);
//            u8g2.setFont(u8g2_font_siji_t_6x10);
//            u8g2.drawGlyph(x, y, 0xE19A);
//            
//            //Code -- Here --
//        }
//        while( u8g2.nextPage() );
//}


void printMenu( byte menuSelec )
{
    u8g2.firstPage();
    do{
      
        u8g2.setFont(u8g2_font_siji_t_6x10);
        if (signal_info > 50){u8g2.drawGlyph(112, 12, 0xE048);}
        else{u8g2.drawGlyph(110, 12, 0xE047);}
        
        //ROW 1:
        if( menuSelec > 0 )
        {
            u8g2.drawXBMP(4, 2,  14, 14, xMenuUp);
            u8g2.setFont(u8g2_font_haxrcorp4089_tr);
            u8g2.setCursor(22, 13);
            u8g2.print(txtMENU[menuSelec-1]);
        }


        //ROW 2:
        u8g2.setFont(u8g2_font_nokiafc22_tu);
        u8g2.drawBox(0, 18, 128, 27);
        u8g2.setColorIndex(0);
        u8g2.drawXBMP(3, 24, 16, 16, xbmMENU[menuSelec]);

        if( strlen(dscMENU[menuSelec]) == 0 ){
            u8g2.drawStr(22, 35, txtMENU[menuSelec]);
        }else{
            u8g2.drawStr(22, 30, txtMENU[menuSelec]);
            u8g2.setFont(u8g2_font_micro_mr);
            u8g2.drawStr(22, 40, dscMENU[menuSelec]);
        }
        u8g2.setColorIndex(1);


        //ROW 3:
        if( menuSelec < itemsMENU-1 )
        {
            u8g2.drawXBMP(4, 48, 14, 14, xMenuDown);
            u8g2.setFont(u8g2_font_haxrcorp4089_tr);
            u8g2.setCursor(22, 58);
            u8g2.print(txtMENU[menuSelec+1]);
        }


        drawFrame();
    }
    while( u8g2.nextPage() );
}


void drawFrame()
{
    u8g2.drawRFrame(0, 0, 128, 64, 5);
}

void drawHeader( byte menuSelec )
{
    u8g2.drawHLine(2, 1, 124);
    u8g2.drawHLine(1, 2, 126);
    u8g2.drawHLine(0, 3, 128);
    u8g2.drawBox(0, 4, 128, 14);

    u8g2.setColorIndex(0);
    u8g2.setFont(u8g2_font_siji_t_6x10);
    if (signal_info > 50){u8g2.drawGlyph(112, 12, 0xE048);}
    else{u8g2.drawGlyph(110, 12, 0xE047);}
    u8g2.drawXBMP(4, 1,  16, 14, xbmMENU[menuSelec]);
    u8g2.setFont(u8g2_font_nokiafc22_tu);
    u8g2.drawStr(22, 12, txtMENU[menuSelec]);
    //u8g2.setCursor( TEXT_HOR_ALIGN_RIGHT(String(signal_info).c_str())-5, 12 );
    //u8g2.print(signal_info);
    u8g2.setColorIndex(1);
}


void callback(char* topic, byte* payload, unsigned int length) {
  Serial.print("Message arrived [");
  Serial.print(topic);
  Serial.print("] ");
  String payload1;
  String payload2;
  String payload3;
  
  if (input1 == topic){
    payload1="";
    for (int i = 0; i < length; i++) {
      payload1 +=((char)payload[i]);
    }
    if (payload1 == "true") {
    lampState = 1;   // Turn the LED on (Note that LOW is the voltage level
    } else {
    lampState = 0;  // Turn the LED off by making the voltage HIGH
    }
    Serial.print(payload1);
    Serial.println();
  }

  if (input2 == topic){
    payload2="";
    for (int i = 0; i < length; i++) {
      payload2 +=((char)payload[i]);
    }
    temp = payload2.toFloat();
    Serial.print(payload2);
    Serial.println();
  }

  if (input3 == topic){
    payload3="";
    for (int i = 0; i < length; i++) {
      payload3 +=((char)payload[i]);
    }
    humid = payload3.toInt();
    Serial.print(payload3);
    Serial.println();
  }
  

}

void reconnect() {
  String info;
  // Loop until we're reconnected
  while (!client.connected()) {
    Serial.print("Attempting MQTT connection...");
    // Create a random client ID
    String clientId = "ESP8266Client-";
    clientId += String(random(0xffff), HEX);
    // Attempt to connect
    if (client.connect(clientId.c_str())) {
      Serial.println("connected");
      info = ("connected");
      
      // ... and resubscribe
      client.subscribe("/bedroom/lamp");
      client.subscribe("/temp");
      client.subscribe("/humid");

      // Once connected, publish an announcement...
      client.publish("outTopic", "hello world");
      
    } else {
      Serial.print("failed, rc=");
      Serial.print(client.state());
      info = client.state();
      Serial.println(" try again in 5 seconds");
      // Wait 5 seconds before retrying
      delay(5000);
    }
    
    u8g2.firstPage();
        do{
            u8g2.setFont(u8g2_font_nokiafc22_tu);
            u8g2.setCursor(2, 30);
            u8g2.print("CONNECTING TO MQTT...");
            u8g2.setCursor( TEXT_HOR_ALIGN_CENTER(String(info).c_str()),40);
            u8g2.print(info);
        }
        while( u8g2.nextPage() );
    
  }
}
