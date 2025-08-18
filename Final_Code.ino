/*********
  Rui Santos
  Complete project details at https://RandomNerdTutorials.com [Source of code used to connect to WiFi]
  
  Permission is hereby granted, free of charge, to any person obtaining a copy
  of this software and associated documentation files.
  
  The above copyright notice and this permission notice shall be included in all
  copies or substantial portions of the Software.
*********/

  #include <WiFi.h>
  #include <ESPAsyncWebServer.h>
  #include <SPIFFS.h>
  #include "HX711.h"
  #include "Arduino.h"
  #include <SoftwareSerial.h>
  //#include <ThingSpeak.h>
  
#define calibration_factor 15400 //edit this to fine tune load cell reading
#define DOUT1  15
#define CLK1  2
#define DOUT2  22
#define CLK2  23
#define DOUT3  19
#define CLK3  21

#define RXPin        16  // Serial Receive pin
#define TXPin        17  // Serial Transmit pin
#define SERIAL_COMMUNICATION_CONTROL_PIN 4 // Transmission set pin
#define RS485_TX_PIN_VALUE HIGH
#define RS485_RX_PIN_VALUE LOW

//#define channelID 1365246
//#define writeAPIkey Q0OYJOVOEDWGUQ1E

//WiFiClient;

HX711 scale1;
HX711 scale2;
HX711 scale3;

//SoftwareSerial RS485Serial(RXPin, TXPin); // RX, TX

float LC1, LC2, LC3, Load = 0;
int byteSend;
//String dataReceived = "Hello";
  
// Set your Static IP address
IPAddress local_IP(172, 20, 10, 3);
// Set your Gateway IP address
IPAddress gateway(172, 20, 10, 1);
IPAddress subnet(255, 255, 0, 0);

// Replace with your network credentials
const char* ssid = "Johansson's iPhone";
const char* password = "ArduinoTest";

// Create AsyncWebServer object on port 80
AsyncWebServer server(80);

String readLoads() {
  LC1 = scale1.get_units(); //scale.get_units() returns a float that takes the average of 5 readings
  LC2 = scale2.get_units();
  LC3 = scale3.get_units();

  Load = LC1 + LC2 + LC3;
  Serial.print("Load: ");
  Serial.print(Load, 1);
  Serial.println(" lbs");
  return String(Load);
//thingSpeakWrite(channelID,1,'WriteKey','channel write API key')
  
//  float pi = 3.142;       //sine wave function
//  float t = millis()/1000.00;
//  float randNumber = sin(pi*t);
//  
//  if (isnan(randNumber)) {    
//    Serial.println("Failed to read from load sensor!");
//    return "";
//  }
//  else {
//    Serial.println(randNumber);
//    return String(randNumber);
//  }
}

//String readRS485() {
//  if (RS485Serial.available()>0){
//       dataReceived = RS485Serial.readString();
//       Serial.print("Data received ");
//       Serial.println(dataReceived);
//       delay(111);
//       return dataReceived;
//  }
//  else
//    return dataReceived;
//}
void setup(){
  // Serial port for debugging purposes
  Serial.begin(115200);

  // Initialize SPIFFS
  if(!SPIFFS.begin()){
    Serial.println("An Error has occurred while mounting SPIFFS");
    return;
  }

if(!WiFi.config(local_IP, gateway, subnet)) {
  Serial.println("STA Failed to configure");
}

  // Connect to Wi-Fi
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(1000);
    Serial.println("Connecting to WiFi..");
  }

  // Print ESP32 Local IP Address
  Serial.println(WiFi.localIP());

  // Route for root / web page
  server.on("/", HTTP_GET, [](AsyncWebServerRequest *request){
    request->send(SPIFFS, "/index3.html");
  });

  server.on("/load", HTTP_GET, [](AsyncWebServerRequest *request){
    request->send_P(200, "text/plain", readLoads().c_str());
  });

  //server.on("/RS485", HTTP_GET, [](AsyncWebServerRequest *request){
  //  request->send_P(200, "text/plain", readRS485().c_str());
  //});

  // Start server
  server.begin();

  scale1.begin(DOUT1, CLK1);
  scale1.set_scale(calibration_factor);  //Calibration number
  scale1.tare();  //Resets the scale to 0 w/ whatever load on it
  scale2.begin(DOUT2, CLK2);
  scale2.set_scale(calibration_factor);  //Calibration number
  scale2.tare();  //Resets the scale to 0 w/ whatever load on it
  scale3.begin(DOUT3, CLK3);
  scale3.set_scale(calibration_factor);  //Calibration number
  scale3.tare();  //Resets the scale to 0 w/ whatever load on it
  Serial.println("Readings:");

//  pinMode(SERIAL_COMMUNICATION_CONTROL_PIN, OUTPUT);
//  digitalWrite(SERIAL_COMMUNICATION_CONTROL_PIN, RS485_RX_PIN_VALUE);
//  RS485Serial.begin(230400);   // set the data rate

  //ThingSpeak.begin(client);
}
 
void loop(){
  //ThingSpeak.writeField(CHANNEL_ID, 1, counter, CHANNEL_API_KEY);j
  //delay (15000);
}
