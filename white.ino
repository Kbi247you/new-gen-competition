#include <ArduinoJson.h>
#include <ArduinoJson.hpp>

#include <ESP8266WiFi.h>
#include <WiFiClientSecure.h>
#include <UniversalTelegramBot.h>

const char* ssid = "Putter___"; 
const char* password = "12345678";

#define BOTtoken "8623942874:AAFE5YyDOUhrZ9CXsNnZmQ3MfAjd0PORtzY"
#define CHAT_ID "8563938957"

X509List cert(TELEGRAM_CERTIFICATE_ROOT);

WiFiClientSecure client;
UniversalTelegramBot bot(BOTtoken, client);
// Checks for new messages every 1 second.
int botRequestDelay = 1000;
unsigned long lastTimeBotRan;
int firstmessagezone1 = 0;
int firstmessagezone2 = 0;
int firstmessagezone3 = 0;

//
const int smokepin1 = A0;
const int smokepin2 = D5;
const int smokepin3 = D3;
//
const int flamepin1 = D4;
const int flamepin2 = D6;
const int flamepin3 = D2;
//
const int ledpin = D0;
const int buzzerpin = D7;

void handleNewMessages(int numNewMessages) {
  Serial.println("handleNewMessages");
  Serial.println(String(numNewMessages));

  for (int i=0; i<numNewMessages; i++) {
    // Chat id of the requester
    String chat_id = String(bot.messages[i].chat_id);
    if (chat_id != CHAT_ID) {
      bot.sendMessage(chat_id, "Unauthorized user", "");
      continue;
    }
    
    // Print the received message
    String text = bot.messages[i].text;
    Serial.println(text);

    String from_name = bot.messages[i].from_name;

    //zone1
    if (text == "/FireDetectedZoneA") {
      firstmessagezone1 = 0;
      String alarm = "ระบบตรวจพบไฟไหม้ที่โซน A \n";
      alarm += "โปรดตรวจสอบเหตุการเกิดเหตุไฟไหม้ \n\n";
      alarm += "/TrueAlarm \n";
      alarm += "/FalseAlarm \n";
      bot.sendMessage(chat_id, alarm, "");
    }
    //zone2
    if (text == "/FireDetectedZoneB") {
      firstmessagezone2 = 0;
      String alarm = "ระบบตรวจพบไฟไหม้ที่โซน B \n";
      alarm += "โปรดตรวจสอบเหตุการเกิดเหตุไฟไหม้ \n\n";
      alarm += "/TrueAlarm \n";
      alarm += "/FalseAlarm \n";
      bot.sendMessage(chat_id, alarm, "");
    }
    //zone3
    if (text == "/FireDetectedZoneC") {
      firstmessagezone3 = 0;
      String alarm = "ระบบตรวจพบไฟไหม้ที่โซน C \n";
      alarm += "โปรดตรวจสอบเหตุการเกิดเหตุไฟไหม้ \n\n";
      alarm += "/TrueAlarm \n";
      alarm += "/FalseAlarm \n";
      bot.sendMessage(chat_id, alarm, "");
    }

    if (text == "/TrueAlarm") {
      firstmessagezone1 = 0;
      firstmessagezone2 = 0;
      firstmessagezone3 = 0;
      bot.sendMessage(chat_id, "ระบบกำลังทำการแจ้งเตือนคนในหมู่บ้าน", "");
      Serial.println("start alarming");
      digitalWrite(ledpin, HIGH);
      digitalWrite(buzzerpin, HIGH);
    }
    
    if (text == "/FalseAlarm") {
      firstmessagezone1 = 3;
      firstmessagezone2 = 3;
      firstmessagezone3 = 3;
      bot.sendMessage(chat_id, "แจ้งผู้ดูแลระบบเรียบร้อยแล้ว", "");
      Serial.println("false alarm");
      digitalWrite(ledpin, LOW);
      digitalWrite(buzzerpin, LOW);
    }
  }
}

void setup() {
  Serial.begin(115200);

  pinMode(ledpin, OUTPUT);
  pinMode(buzzerpin, OUTPUT);
  
  configTime(0, 0, "pool.ntp.org");      // get UTC time via NTP
  client.setTrustAnchors(&cert); // Add root certificate for api.telegram.org
  
  // Connect to Wi-Fi
  WiFi.mode(WIFI_STA);
  WiFi.begin(ssid, password);
  #ifdef ESP32
    client.setCACert(TELEGRAM_CERTIFICATE_ROOT); // Add root certificate for api.telegram.org
  #endif
  while (WiFi.status() != WL_CONNECTED) {
    delay(1000);
    Serial.println("Connecting to WiFi..");
  }
  // Print ESP32 Local IP Address
  Serial.println(WiFi.localIP());
}

void loop() {
  int smoke1 = analogRead(smokepin1);
  int flame1 = digitalRead(flamepin1);
  int smoke2 = digitalRead(smokepin2);
  int flame2 = digitalRead(flamepin2);
  int smoke3 = digitalRead(smokepin3);
  int flame3 = digitalRead(flamepin3);
  //
  if (smoke1 > 800 || flame1 == 0) {
    firstmessagezone1 = 1;
  }
  if (smoke2 == 0 || flame2 == 0) {
    firstmessagezone2 = 1;
  } 
  if (smoke3 == 0 || flame3 == 0) {
    firstmessagezone3 = 1;
  }
  //
  if (smoke1 == 1 && flame1 == 1) {
    firstmessagezone1 = 0;
  }
  if (smoke2 == 1 && flame2 == 1) {
    firstmessagezone2 = 0;
  }
  if (smoke3 == 1 && flame3 == 1) {
    firstmessagezone3 = 0;
  }
  //
  if (firstmessagezone1 == 1) {
    bot.sendMessage(CHAT_ID, "/FireDetectedZoneA");
    delay(3000);
  }
  if (firstmessagezone2 == 1) {
    bot.sendMessage(CHAT_ID, "/FireDetectedZoneB");
    delay(3000);
  }
  if (firstmessagezone3 == 1) {
    bot.sendMessage(CHAT_ID, "/FireDetectedZoneC");
    delay(3000);
  }
  //
  if (firstmessagezone1 == 0) {
    bot.sendMessage(CHAT_ID, "");
    Serial.println("zone A not detected");
    digitalWrite(ledpin, LOW);
    digitalWrite(buzzerpin, LOW);
  }
  if (firstmessagezone2 == 0) {
    bot.sendMessage(CHAT_ID, "");
    Serial.println("zone B not detected");
    digitalWrite(ledpin, LOW);
    digitalWrite(buzzerpin, LOW);
  }
  if (firstmessagezone3 == 0) {
    bot.sendMessage(CHAT_ID, "");
    Serial.println("zone C not detected");
    digitalWrite(ledpin, LOW);
    digitalWrite(buzzerpin, LOW);
  }

  //telegram
  if (millis() > lastTimeBotRan + botRequestDelay)  {
    int numNewMessages = bot.getUpdates(bot.last_message_received + 1);

    while(numNewMessages) {
      Serial.println("got response");
      handleNewMessages(numNewMessages);
      numNewMessages = bot.getUpdates(bot.last_message_received + 1);
    }
    lastTimeBotRan = millis();
  }

}
