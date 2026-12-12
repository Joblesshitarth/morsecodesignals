#include <Arduino.h>
#include <WiFi.h>
#include <WebServer.h>

const char* ssid = "YOUR_SSID";
const char* password = "YOUR_PASSWORD";

const int led = 4;
WebServer server(80);

void dot() {
  digitalWrite(led, HIGH);
  delay(200);
  digitalWrite(led, LOW);
  delay(200);
}

void dash() {
  digitalWrite(led, HIGH);
  delay(600);
  digitalWrite(led, LOW);
  delay(200);
}

void lettergap() {
  delay(400);
}

void handlesos() {
  server.sendHeader("Location", "/");
  server.send(303);
  dot();
  dot();
  dot();
  lettergap();
  dash();
  dash();
  dash();
  lettergap();
  dot();
  dot();
  dot();
}

void handleyes() {
  server.sendHeader("Location", "/");
  server.send(303);
  dash();
  dot();
  dash();
  dash();
  lettergap();
  dot();
  lettergap();
  dot();
  dot();
  dot();
}

void handleno() {
  server.sendHeader("Location", "/");
  server.send(303);
  dash();
  dot();
  lettergap();
  dash();
  dash();
  dash();
}

const char index_html[] PROGMEM = R"rawliteral(
<!DOCTYPE HTML><html>
<head>
  <meta name="viewport" content="width=device-width, initial-scale=1">
  <link rel="icon" href="data:,">
  <style>
    html { font-family: Arial; display: inline-block; text-align: center;}
    h1 { font-size: 2.0rem; color: #0F3376; }
    .button { display: inline-block; background-color: #e7bd3b; border: none; 
              border-radius: 4px; color: white; padding: 16px 40px;
              text-decoration: none; font-size: 30px; margin: 2px; cursor: pointer;}
    .button2 {background-color: #4286f4;}
    .button3 {background-color: #f44141;}
  </style>
</head>
<body>
  <h1>ESP32 Web Server</h1>
  <p><a href="/sos"><button class="button">SOS</button></a></p>
  <p><a href="/yes"><button class="button button2">YES</button></a></p>
  <p><a href="/no"><button class="button button3">NO</button></a></p>
</body>
</html>
)rawliteral";

void setup() {
  Serial.begin(115200);
  pinMode(led, OUTPUT);
  digitalWrite(led, LOW);

  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(1000);
    Serial.println("Connecting to WiFi...");
  }
  Serial.println("Connected to WiFi");
  Serial.print("IP Address: ");
  Serial.println(WiFi.localIP());

  server.on("/", []() {
    server.send_P(200, "text/html", index_html);
  });
  server.on("/sos", handlesos);
  server.on("/yes", handleyes);
  server.on("/no", handleno);
  server.begin();
}

void loop() {
  server.handleClient();
}
