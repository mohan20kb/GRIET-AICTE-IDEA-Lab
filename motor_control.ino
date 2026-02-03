#include <WiFi.h>
#include "FirebaseESP32.h"

/* ------------ USER CONFIGURATION ------------ */
#define WIFI_SSID       "YOUR_WIFI_NAME"
#define WIFI_PASSWORD   "YOUR_WIFI_PASSWORD"

#define FIREBASE_HOST   "your-project-default-rtdb.firebaseio.com"  // remove https://
#define FIREBASE_AUTH   "your_firebase_database_secret"
/* ------------------------------------------- */

FirebaseData firebaseData;

#define DEVICE_PIN 13     // Relay / Motor / LED pin
#define STATUS_LED 2      // Onboard LED

void setup() {
  pinMode(DEVICE_PIN, OUTPUT);
  pinMode(STATUS_LED, OUTPUT);

  Serial.begin(115200);

  /* -------- WiFi Connection -------- */
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  Serial.print("Connecting to WiFi");

  while (WiFi.status() != WL_CONNECTED) {
    digitalWrite(STATUS_LED, !digitalRead(STATUS_LED));
    delay(300);
    Serial.print(".");
  }

  Serial.println("\nWiFi Connected");
  Serial.print("IP Address: ");
  Serial.println(WiFi.localIP());

  /* -------- Firebase Connection -------- */
  Firebase.begin(FIREBASE_HOST, FIREBASE_AUTH);
  Firebase.reconnectWiFi(true);

  Serial.println("Firebase Connected");
}

void loop() {

  /* -------- READ STRING FROM FIREBASE -------- */
  if (Firebase.getString(firebaseData, "IOTLAB/My_App/Motor_Cmd")) {

    String cmdStr = firebaseData.stringData();
    cmdStr.trim();                // Remove spaces/newlines
    int cmd = cmdStr.toInt();     // "1" → 1, "0" → 0

    Serial.print("Raw Firebase Data: ");
    Serial.println(cmdStr);
    Serial.print("Converted Value: ");
    Serial.println(cmd);

    if (cmd == 1) {
      digitalWrite(DEVICE_PIN, HIGH);
      digitalWrite(STATUS_LED, HIGH);
      Serial.println("DEVICE ON");
    } 
    else {
      digitalWrite(DEVICE_PIN, LOW);
      digitalWrite(STATUS_LED, LOW);
      Serial.println("DEVICE OFF");
    }

  } 
  else {
    Serial.print("Firebase Read Failed: ");
    Serial.println(firebaseData.errorReason());
  }

  delay(1000);   // Read every 1 second
}
