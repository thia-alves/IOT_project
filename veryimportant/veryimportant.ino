#include <Wire.h>
#include <WiFi.h>
#include <WiFiClient.h>
#include <WebServer.h>
#include <ESPmDNS.h>
#include "homepage.h"
#include "secrets.h"
#include "ThingSpeak.h" 

#define LCD_ADDR 0x3E
#define SDA_PIN  21
#define SCL_PIN  22

#include <DFRobot_DHT11.h>
DFRobot_DHT11 DHT;
#define DHT11_PIN 18
#include <HCSR04.h>
const int LED_PIN = 5;

UltraSonicDistanceSensor distanceSensor(13, 12);

const char* ssid = "Myphone";
const char* password = "password";

WiFiClient client;

unsigned long lastThingSpeakUpdate = 0;

WebServer server(80);
  //<iframe width = "560" height ="315" src="https://172.20.10.11:81/stream" frameborder = "0" alt= "camera video stream" allowfullscreen ></iframe> 
String getTemp() {
  DHT.read(DHT11_PIN); // getting temp obviuosly
  return String(DHT.temperature);
}

String getHumi() {  // getting humidity clearly
  DHT.read(DHT11_PIN);
  return String(DHT.humidity);
}
void handleRoot() {
  String message =   homePagePart1  + getTemp() + homePagePart2 + getHumi() + homePagePart3; // so you can see humidity and temp on the webserver
  server.send(200, "text/html", message);
}

void handleNotFound() {
  String message = "File Not Found\n\n";
  message += "URI: ";
  message += server.uri();
  message += "\nMethod: ";
  message += (server.method() == HTTP_GET) ? "GET" : "POST";
  message += "\nArguments: ";
  message += server.args();
  message += "\n";
  for (uint8_t i = 0; i < server.args(); i++) {
    message += " " + server.argName(i) + ": " + server.arg(i) + "\n";
  }
  server.send(404, "text/plain", message);
}

// Send a command to the LCD
void lcdCommand(uint8_t cmd) { //unsigned 8 bit int    cmd is command
  Wire.beginTransmission(LCD_ADDR); //I2c communication with LCD 
  Wire.write(0x80); //tells LCD nect thing is a command
  Wire.write(cmd); // send actual command
  Wire.endTransmission(); //finishes interaction with i2c
  delay(2); //delay for lcd to process   obv
}

//  one character to the LCD
void lcdData(uint8_t data) {
  Wire.beginTransmission(LCD_ADDR);
  Wire.write(0x40); //tells lcd gonna send character next
  Wire.write(data);
  Wire.endTransmission();
}

//start the LCD
void lcdInit() {
  delay(50); //gives lcd time

  lcdCommand(0x38); //function  set
  lcdCommand(0x39); //extnded instruction 
 
  lcdCommand(0x70); // Contrast setting
  lcdCommand(0x56); //power control


  lcdCommand(0x38); //normal instruction set to use normal commands
  lcdCommand(0x0C); // display ON  cursor OFF
  lcdCommand(0x01); //  clear 
  delay(5); //for clear

  //ai was used to figure out these commands
}
//ROw 0
//0  1  2  3  4  5  6  7  8  9  A  B  C  D  E  F 

//ROW 1
//40 41 42 43 44 45 46 47 48 49 4A 4B 4C 4D 4E 4F



//cursor positions
void lcdSetCursor(uint8_t col, uint8_t row) {
    uint8_t address;

    if (row == 0) {
        address = 0x00; //row 0
    }
    else {
        address = 0x40; //row 1
    }

    address = address + col; //to get both positions

    lcdCommand(0x80 | address); // or operstor thing
}

//printt
void lcdPrint(const char *text) {
  while (*text) { // reads character at current location
    lcdData((uint8_t)*text++); //reads, send to data, advances the ++
  } // basically while there is a character in the position itll move on and when it doesnt
  // itll stop thw ehile
}

void setup() {
  Serial.begin(115200);

   WiFi.mode(WIFI_STA);
  WiFi.begin(ssid, password);
  Serial.println("");

  // Wait for connection
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("");
  Serial.print("Connected to ");
  Serial.println(ssid);
  Serial.print("IP address: ");
  Serial.println(WiFi.localIP());

  ThingSpeak.begin(client);

  if (MDNS.begin("esp32")) {
    Serial.println("MDNS responder started");
  }

  server.on("/", handleRoot);
  server.on("/inline", []() {
    server.send(200, "text/plain", "this works as well");
  });
  server.onNotFound(handleNotFound);

  server.begin();
  Serial.println("HTTP server started");

  Wire.begin(SDA_PIN, SCL_PIN); // starts communication with I2C .
  //SDA_PIN (21) — Serial Data, used to transfer data. 
  //SCL_PIN (22) — Serial Clock, used to synchronise the transfer of data.
  Wire.setClock(100000); // it ets the I2C clock speed to 100,000 Hz/100 kHz

  pinMode(LED_PIN, OUTPUT); // sets as output
  lcdInit(); // calls my function

  Serial.println("LCD initialized"); // just prints this into serail monitor 
}

void loop() {
     DHT.read(DHT11_PIN);
  Serial.print("temp:"); // prints text
  Serial.print(DHT.temperature); // prints temp on serial monitor
  Serial.print("  humi:"); // prtints text
  Serial.println(DHT.humidity); // prints humi on serial monitor
  delay(1000);

// Send temperature to ThingSpeak every 20 seconds

if (millis() - lastThingSpeakUpdate >= 20000) {

    if (WiFi.status() == WL_CONNECTED) {

        ThingSpeak.setField(1, DHT.temperature);

        int response = ThingSpeak.writeFields(3616556, "NMUS53P0FDW5DAGE");

        if (response == 200) {
            Serial.println("Temperature uploaded successfully!");
        }
        else {
            Serial.print("ThingSpeak error: ");
            Serial.println(response);
        }
    }

    lastThingSpeakUpdate = millis();
}
  // Update  the second row every second
   Serial.println(distanceSensor.measureDistanceCm());
    delay(500);
    float distance = distanceSensor.measureDistanceCm();
    if(distance < 30){
      digitalWrite(LED_PIN, HIGH);
      delay(1000);
    }
    else{
      digitalWrite(LED_PIN, LOW);
      delay(1000);
    }

  


   char buffer[17]; // temporarily store the lcd text plus 1 for null character

  snprintf(buffer, sizeof(buffer),"Temp: %d C",DHT.temperature); // text stored, prevent overflow, text plus integer value, goes to %d

  lcdSetCursor(0, 0); // brings cursor to 0,0 start of first row

  lcdPrint(buffer);// prints stored text in buffer to lcd

  
  snprintf(buffer, sizeof(buffer),"Humi: %d %%", DHT.humidity); // overwrites buffer ,text stored, prevent overflow, text plus integer value, goes to %d

  lcdSetCursor(0, 1); // brings cursor to 0,1 start of second row

  lcdPrint(buffer); // prints stored text in buffer to lcd

    server.handleClient();
  delay(2);//allow the cpu to switch to other tasks

    while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("");
  Serial.print("Connected to ");
  Serial.println(ssid);
  Serial.print("IP address: ");
  Serial.println(WiFi.localIP());
    
  
}