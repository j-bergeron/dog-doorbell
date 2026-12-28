#include <WiFi.h>
#include <HTTPClient.h>
#include <WiFiClientSecure.h>

// ---- EDIT THESE ----
const char* WIFI_SSID  = "here";
const char* WIFI_PASS  = "here";
const char* NTFY_TOPIC = "unique ntfy code";   // same name as in the app (https://docs.ntfy.sh/)
// --------------------

const int LED_PIN    = 14;
const int BUZZER_PIN = 32;
const int BUTTON_PIN = 4;

const unsigned long DEBOUNCE_MS = 30;
const unsigned long COOLDOWN_MS = 5000;   // max one message every 30 s

const char* MESSAGES[] = {
  "Your dog has requested outdoor access.",
  "This is not a drill. Repeat: NOT a drill.",
  "One (1) good boy waiting at the door.",
  "Squirrel patrol shift starting now.",
  "The door will not open itself. I have tried.",
  "Knock knock. Who is there? Your dog. Please hurry."
};
const int NUM_MESSAGES = sizeof(MESSAGES) / sizeof(MESSAGES[0]);

bool lastStable = HIGH, lastRead = HIGH;
unsigned long lastChange = 0, lastSent = 0;

void beep(int freq, int ms) { tone(BUZZER_PIN, freq); delay(ms); noTone(BUZZER_PIN); }

void connectWiFi() {
  if (WiFi.status() == WL_CONNECTED) return;
  Serial.print("Connecting to Wi-Fi");
  WiFi.begin(WIFI_SSID, WIFI_PASS);
  bool led = false;
  unsigned long start = millis();
  while (WiFi.status() != WL_CONNECTED && millis() - start < 15000) {
    led = !led; digitalWrite(LED_PIN, led);   // blink while connecting
    delay(250); Serial.print(".");
  }
  digitalWrite(LED_PIN, LOW);
  Serial.println(WiFi.status() == WL_CONNECTED ? " connected!" : " FAILED");
}

bool sendNotification(const String& title, const String& msg) {
  connectWiFi();
  if (WiFi.status() != WL_CONNECTED) return false;

  WiFiClientSecure client;
  client.setInsecure();
  HTTPClient http;
  if (!http.begin(client, "https://ntfy.sh/")) return false;
  http.addHeader("Content-Type", "application/json");

  String body = String("{\"topic\":\"") + NTFY_TOPIC +
                "\",\"title\":\"" + title +
                "\",\"priority\":4,\"tags\":[\"dog\",\"door\"]," +
                "\"message\":\"" + msg + "\"}";

  int code = http.POST(body);
  Serial.printf("ntfy response: %d\n", code);
  http.end();
  return code == 200;
}

void setup() {
  Serial.begin(115200);
  delay(500);
  pinMode(LED_PIN, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(BUTTON_PIN, INPUT_PULLUP);
  randomSeed(esp_random());             // different message order each boot
  connectWiFi();
  beep(2500, 100);                      // ready chirp
  Serial.println("Ready - press the button");
}

void loop() {
  bool reading = digitalRead(BUTTON_PIN);   // LOW = pressed
  if (reading != lastRead) { lastChange = millis(); lastRead = reading; }

  if (millis() - lastChange > DEBOUNCE_MS && reading != lastStable) {
    lastStable = reading;
    if (lastStable == LOW) {
      if (lastSent != 0 && millis() - lastSent < COOLDOWN_MS) {
        Serial.println("Cooldown - not sending");
        beep(400, 150);
        return;
      }
      Serial.println("Button pressed - sending...");
      digitalWrite(LED_PIN, HIGH);
      bool ok = sendNotification("Finn", MESSAGES[random(NUM_MESSAGES)]);
      digitalWrite(LED_PIN, LOW);
      if (ok) { lastSent = millis(); beep(2000, 80); delay(80); beep(2000, 80); }  // two chirps = sent
      else    { beep(300, 600); }                                                   // low buzz = failed
    }
  }
}
