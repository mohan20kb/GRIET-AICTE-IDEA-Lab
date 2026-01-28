#include <WiFi.h>
#include "FirebaseESP32.h"

/* -------- USER INPUT AREA -------- */
#define FIREBASE_HOST "XXXXXXXXX" //Do not include https:// in FIREBASE_HOST
#define FIREBASE_AUTH "XXXXXX"

#define WIFI_SSID "XXXXXXXX"
#define WIFI_PASSWORD "XXXXXXXXXX"
/* -------------------------------- */

FirebaseData firebaseData;

#define LED1 2      // Onboard LED
#define LED2 13     // External LED / Relay / Motor Driver

int delayTime = 2000;

void setup() {
  pinMode(LED1, OUTPUT);
  pinMode(LED2, OUTPUT);

  Serial.begin(115200);

  /* -------- Wi-Fi Connection -------- */
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  Serial.print("Connecting to Wi-Fi");

  while (WiFi.status() != WL_CONNECTED) {
    digitalWrite(LED1, !digitalRead(LED1));
    Serial.print(".");
    delay(300);
  }

  Serial.println("\nWi-Fi Connected");
  Serial.print("IP Address: ");
  Serial.println(WiFi.localIP());

  /* -------- Firebase Connection -------- */
  Firebase.begin(FIREBASE_HOST, FIREBASE_AUTH);
  Firebase.reconnectWiFi(true);

  Serial.println("Firebase Connected");
}

void loop() {

  /* -------- Read Integer Command from Firebase -------- */
  if (Firebase.getInt(firebaseData, "IOTLAB/My_App/Motor_Cmd")) {

    int cmd = firebaseData.intData();
    Serial.print("Command Received: ");
    Serial.println(cmd);

    if (cmd == 1) {
      digitalWrite(LED1, HIGH);
      digitalWrite(LED2, LOW);
      Serial.println("Motor / Light ON");
    } 
    else {
      digitalWrite(LED1, LOW);
      digitalWrite(LED2, HIGH);
      Serial.println("Motor / Light OFF");
    }

  } 
  else {
    Serial.print("Firebase Read Failed: ");
    Serial.println(firebaseData.errorReason());
  }

  delay(delayTime);
}
