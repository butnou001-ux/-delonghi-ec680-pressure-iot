#include <WiFiS3.h>
#include "page.h"

const char* ssid = "*******";
const char* pass = "*******";
IPAddress ip(192, 168, 8, 26);

// givaren ger 0.5-4.5V, min är 300 psi = ca 20.7 bar
const float maxBar = 20.7;
const float nollVolt = 0.5;  // läs av i serial monitor vid 0 bar
const float spann = 4.0;     // 4.5 - 0.5

// justera mot analoga mätaren: analoga / grafens värde, t.ex. 10/8 = 1.25
float faktor = 1.0;

// medelvärde över 20 samples * 5ms = 100ms, typ 5 pumpslag
float buf[20] = {0};
int idx = 0;
bool full = false;

unsigned long lastSample = 0;
unsigned long lastPrint = 0;
float volt = 0;
float tryck = 0;

WiFiServer server(80);

void lasGivare() {
  // 4 mätningar och medelvärde för att få bort lite brus
  long sum = 0;
  for (int i = 0; i < 4; i++) {
    sum += analogRead(A0);
  }
  volt = (sum / 4.0) * (5.0 / 4095.0);

  float bar = (volt - nollVolt) * (maxBar / spann) * faktor;
  if (bar < 0) bar = 0;

  buf[idx] = bar;
  idx++;
  if (idx == 20) {
    idx = 0;
    full = true;
  }

  int n = full ? 20 : idx;
  float tot = 0;
  for (int i = 0; i < n; i++) tot += buf[i];
  tryck = tot / n;
}

void skickaSidan(WiFiClient &client) {
  // skickar i bitar om 512 bytes, annars tappar wifi-modulen data
  const size_t total = strlen(PAGE);
  client.print("HTTP/1.1 200 OK\r\n");
  client.print("Content-Type: text/html; charset=utf-8\r\n");
  client.print("Content-Length: ");
  client.print(total);
  client.print("\r\nConnection: close\r\n\r\n");

  for (size_t i = 0; i < total; i += 512) {
    size_t n = total - i;
    if (n > 512) n = 512;
    client.write((const uint8_t*)(PAGE + i), n);
  }
}

void setup() {
  Serial.begin(115200);
  analogReadResolution(12);
  WiFi.config(ip);
  WiFi.begin(ssid, pass);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
  }
  Serial.print("oppna http://");
  Serial.println(WiFi.localIP());
  server.begin();
}

void loop() {
  unsigned long nu = millis();

  if (nu - lastSample >= 5) {
    lastSample = nu;
    lasGivare();
  }

  // volt + bar i serial monitor, gör kalibreringen enklare
  if (nu - lastPrint >= 500) {
    lastPrint = nu;
    Serial.print(tryck);
    Serial.print(" bar, ");
    Serial.print(volt, 3);
    Serial.println(" V");
  }

  WiFiClient client = server.available();
  if (!client) return;

  client.setTimeout(250);
  String req = client.readStringUntil('\n');

  // läs bort resten av headern
  unsigned long start = millis();
  while (client.connected() && millis() - start < 300) {
    if (client.available()) {
      if (client.readStringUntil('\n').length() <= 1) break;
    }
  }

  if (req.indexOf("GET /data") != -1) {
    String svar = String(tryck, 2);
    client.print("HTTP/1.1 200 OK\r\nContent-Type: text/plain\r\nContent-Length: ");
    client.print(svar.length());
    client.print("\r\nCache-Control: no-store\r\nConnection: close\r\n\r\n");
    client.print(svar);
  }
  else if (req.indexOf("GET / ") != -1) {
    skickaSidan(client);
  }
  else {
    client.print("HTTP/1.1 404 Not Found\r\nContent-Length: 0\r\nConnection: close\r\n\r\n");
  }

  client.flush();
  delay(1);
  client.stop();
}