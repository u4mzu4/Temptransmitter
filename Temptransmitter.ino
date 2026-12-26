// Hőmérő Sonoff S26-ban (ESP8266EX, 1 MB): 2 db DS18B20 az IO2-n.
// http://temptransmitter.local -> a két szenzor közül a kisebb érték, sima szövegként.
// Frissítés WiFi-n: ArduinoOTA.
#include <ESP8266WiFi.h>
#include <ESP8266WiFiMulti.h>
#include <ESP8266WebServer.h>
#include <ArduinoOTA.h>
#include <OneWire.h>
#include <DallasTemperature.h>
#include "secrets.h"

#define HOSTNAME "temptransmitter"
#define ONE_WIRE_BUS 2
#define RELAYPIN 12         // a dugó reléje, mindig kikapcsolva
#define LEDPIN 13           // LOW = világít
#define REFRESHTIME 50000
#define LEDON 500
// A termosztát 8.0 fokot levon ebből az értékből (transmOffset[0]), a dugó viszont csak kb. 2.1 fokkal
// melegszik a szoba fölé -> 8.0 - 2.1 (2026-12-26, összeszerelve, 3 órán át Shelly BLU H&T mellett mérve).
#define CORRECTION 5.9

OneWire oneWire(ONE_WIRE_BUS);
DallasTemperature sensor(&oneWire);
ESP8266WebServer server(80);
ESP8266WiFiMulti wifiMulti;

String tempStr = "85.0";    // hibaérték: a DS18B20 alapértelmezett regiszterértéke
unsigned long lastRefresh;
unsigned long ledStart;

void readTemp()
{
  float minTemp = 85.0;     // ez marad, ha nincs érvényes mérés (hibaérték)
  sensor.begin();           // újra megkeresi a szenzorokat
  sensor.setResolution(11);
  sensor.requestTemperatures();
  for (int i = 0; i < sensor.getDeviceCount(); i++)
  {
    float t = sensor.getTempCByIndex(i);
    if (t > -55.0 && t < minTemp) minTemp = t;
  }
  if (minTemp < 85.0) minTemp += CORRECTION;   // a 85.0 hibaérték változatlan marad
  tempStr = String(minTemp, 1);
  lastRefresh = millis();
}

void handleRoot()
{
  server.sendHeader("Access-Control-Allow-Origin", "*");
  server.send(200, "text/plain", tempStr);
  digitalWrite(LEDPIN, LOW);
  ledStart = millis();
}

void setup()
{
  digitalWrite(RELAYPIN, LOW);
  pinMode(RELAYPIN, OUTPUT);
  digitalWrite(LEDPIN, HIGH);
  pinMode(LEDPIN, OUTPUT);

  WiFi.persistent(false);
  WiFi.mode(WIFI_STA);
  WiFi.hostname(HOSTNAME);
  wifiMulti.addAP(ssid, password);     // otthon
  wifiMulti.addAP(ssid2, password2);   // szülők
  wifiMulti.run(10000);

  ArduinoOTA.setHostname(HOSTNAME);
  ArduinoOTA.setPassword(otaPassword);
  ArduinoOTA.begin();

  server.on("/", handleRoot);
  server.begin();
  readTemp();
}

void loop()
{
  wifiMulti.run(10000);     // ha nincs kapcsolat, az elérhető hálózatra csatlakozik
  ArduinoOTA.handle();
  server.handleClient();
  if (millis() - ledStart > LEDON) digitalWrite(LEDPIN, HIGH);
  if (millis() - lastRefresh > REFRESHTIME) readTemp();
}
