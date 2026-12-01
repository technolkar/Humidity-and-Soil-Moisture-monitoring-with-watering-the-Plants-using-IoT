// =====================================================================
// IoT Smart Plant Monitor (NodeMCU ESP8266 + Blynk)
// ---------------------------------------------------------------------
// Board:    NodeMCU ESP8266
// Sensors:  DHT11 (temperature + humidity) on GPIO2 / D4,
//           analog soil-moisture sensor on A0
// Serial:   115200 baud (prints humidity, temperature, moisture)
//
// Blynk virtual pins (sent every loop):
//   V10  humidity [%]
//   V11  temperature [deg C]
//   V12  soil-moisture raw value; widget turns green when <= 1000
//        (wet) and red when > 1000 (dry)
//
// Notes: the OLED (SSD1306) libraries and screen settings are included
// but the display is not used in this sketch. The water-pump relay is
// switched from the Blynk app; there is no pump code here.
//
// Before uploading: set your own BLYNK_TEMPLATE_ID / NAME,
// YOUR_AUTH_TOKEN, YOUR_WIFI_SSID and YOUR_WIFI_PASSWORD below.
//
// Author: Technolokar (Ajay Arjun Mannolkar)
// =====================================================================

#define BLYNK_TEMPLATE_ID "TMPLZAjilV08"
#define BLYNK_TEMPLATE_NAME "AMRAT"
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include "DHT.h"

#include <BlynkSimpleEsp8266.h>
#define DHTPIN 2 //d4
#define DHTTYPE DHT11
#define SCREEN_WIDTH 128 // OLED display width, in pixels
#define SCREEN_HEIGHT 64 // OLED display height, in pixels

#define SCREEN_ADDRESS 0x3C
#define mlevelIN 0

boolean state = false;

DHT dht(DHTPIN, DHTTYPE);

char auth[] = "YOUR_AUTH_TOKEN";

// Your WiFi credentials.
// Set password to "" for open networks.
char ssid[] = "YOUR_WIFI_SSID";
char pass[] = "YOUR_WIFI_PASSWORD";


void setup() {
  // put your setup code here, to run once:
  Serial.begin(115200);
  Blynk.begin(auth, ssid, pass);
  pinMode(mlevelIN,INPUT);
  dht.begin();
}

void loop() {
  Blynk.run();
  
  float h = dht.readHumidity();
  float t = dht.readTemperature();
  float f = dht.readTemperature(true);
  int m = analogRead(mlevelIN);
  
  Serial.print("Humidity: ");
  Serial.println(h);
  Serial.print("Temperature:");
  Serial.println(t);
  Serial.print("Moisture Level: ");
  Serial.println(m);
  Blynk.virtualWrite(V10,h);
  Blynk.virtualWrite(V11,t);
  Blynk.virtualWrite(V12,m);
  if(m<=1000)
    Blynk.setProperty(V12,"color","#00FF00");
  else
    Blynk.setProperty(V12,"color","#FF0000");  

}
