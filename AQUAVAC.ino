#include <ESP8266WiFi.h>
#include <WiFiClientSecure.h>
#include <UniversalTelegramBot.h>

// ====== WiFi Credentials ======
const char* ssid = "Your_ssid";
const char* password = "Your_password";

// ====== Telegram Bot Details ======
String botToken = "Your_bot_token";
String chatID = "Your_chat_id";

// ====== Telegram Setup ======
WiFiClientSecure client;
UniversalTelegramBot bot(botToken, client);

// ====== MQ2 Setup ======
int mq2Pin = A0;
int threshold = 200;
bool alertSent = false;

// ====== IR + Relay Setup ======
#define IR_SENSOR D2
#define RELAY_FLUSH D1
#define RELAY_SUCTION D6
#define RELAY_UV D5   // NEW PIN (NOT USED BEFORE)

int prevState = HIGH;

bool suctionRunning = false;
bool flushRunning = false;
bool uvRunning = false;

unsigned long suctionStart = 0;
unsigned long flushStart = 0;
unsigned long uvStart = 0;

unsigned long suctionDuration = 3000;
unsigned long flushDuration = 5000;
unsigned long uvDuration = 4000; // UV ON for 4 sec

void setup() {
  Serial.begin(115200);

  // WiFi
  WiFi.begin(ssid, password);
  Serial.print("Connecting to WiFi");

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("\nWiFi Connected!");
  client.setInsecure();

  bot.sendMessage(chatID, "🚀 System Started!", "");

  // Pins
  pinMode(IR_SENSOR, INPUT);
  pinMode(RELAY_FLUSH, OUTPUT);
  pinMode(RELAY_SUCTION, OUTPUT);
  pinMode(RELAY_UV, OUTPUT);   // NEW

  digitalWrite(RELAY_FLUSH, HIGH);
  digitalWrite(RELAY_SUCTION, HIGH);
  digitalWrite(RELAY_UV, HIGH); // UV OFF
}

void loop() {

  // ===== MQ2 =====
  int sensorValue = analogRead(mq2Pin);
  Serial.print("MQ2 Value: ");
  Serial.println(sensorValue);

  if (sensorValue > threshold && !alertSent) {
    Serial.println("⚠️ Gas Detected!");
    bot.sendMessage(chatID, "⚠️ ALERT! Gas leakage detected!", "");
    alertSent = true;
  }

  if (sensorValue < threshold) {
    alertSent = false;
  }

  // ===== IR SYSTEM =====
  int currentState = digitalRead(IR_SENSOR);

  // Step 1: Suction
  if (prevState == HIGH && currentState == LOW && !suctionRunning && !flushRunning && !uvRunning) {
    Serial.println("Suction Pump ON");

    suctionRunning = true;
    suctionStart = millis();

    digitalWrite(RELAY_SUCTION, LOW);
  }

  // Step 2: Suction OFF → Flush ON
  if (suctionRunning && millis() - suctionStart >= suctionDuration) {
    Serial.println("Suction OFF → Flush ON");

    digitalWrite(RELAY_SUCTION, HIGH);
    suctionRunning = false;

    flushRunning = true;
    flushStart = millis();

    digitalWrite(RELAY_FLUSH, LOW);
  }

  // Step 3: Flush OFF → UV ON (NEW)
  if (flushRunning && millis() - flushStart >= flushDuration) {
    Serial.println("Flush OFF → UV ON");

    digitalWrite(RELAY_FLUSH, HIGH);
    flushRunning = false;

    uvRunning = true;
    uvStart = millis();

    digitalWrite(RELAY_UV, LOW); // UV ON
  }

  // Step 4: UV OFF
  if (uvRunning && millis() - uvStart >= uvDuration) {
    Serial.println("UV OFF");

    digitalWrite(RELAY_UV, HIGH);
    uvRunning = false;
  }

  prevState = currentState;

  delay(2000);
}
