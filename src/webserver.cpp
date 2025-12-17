#include <Arduino.h>
#include <WiFi.h>
#include <AsyncTCP.h>
#include <LittleFS.h>

#ifdef WEBSERVER_H
#undef WEBSERVER_H
#endif
#include <ESPAsyncWebServer.h>

static AsyncWebServer server(80);
static AsyncEventSource events("/events");

void setupWebserver() {
  
  server.on("/", HTTP_GET, [](AsyncWebServerRequest *request){
    request->send(LittleFS, "/index.html", "text/html");
  });

  server.serveStatic("/", LittleFS, "/");

  // CSV
  server.on("/download", HTTP_GET, [](AsyncWebServerRequest *request){
    if (LittleFS.exists("/datalog.csv")) {
        request->send(LittleFS, "/datalog.csv", "text/csv", true);
    } else {
        request->send(404, "text/plain", "Log vazio.");
    }
  });

  server.on("/delete", HTTP_GET, [](AsyncWebServerRequest *request){
    LittleFS.remove("/datalog.csv");
    request->send(200, "text/plain", "Log apagado! Volte.");
  });

  events.onConnect([](AsyncEventSourceClient *client){
    client->send("Ola!", NULL, millis(), 1000);
  });
  server.addHandler(&events);
  server.begin();
}

void atualizarEventosGrafico(float temp, float rpm) {
  String json = "{\"temp\":" + String(temp, 1) + ",\"rpm\":" + String(rpm, 0) + "}";
  events.send(json.c_str(), "message", millis());
}

void gravarCSV(float temp, float rpm) {
  File file = LittleFS.open("/datalog.csv", FILE_APPEND);
  if(file){
    file.printf("%lu,%.2f,%.0f\n", millis(), temp, rpm);
    file.close();
  }
}