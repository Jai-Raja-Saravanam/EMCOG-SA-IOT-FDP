#include <WiFi.h>
#include <HTTPClient.h>
#include <WiFiClientSecure.h>

char ssid[] = "ssid";
char password[] = "password";

int led = 2;

// Firebase location
String firebaseURL =
"https://button-b5bf4-default-rtdb.asia-southeast1.firebasedatabase.app/data/button.json";


void setup()
{
  Serial.begin(9600);
  pinMode(led, OUTPUT);
  WiFi.begin(ssid, password);
  Serial.print("Connecting");
  while (WiFi.status() != WL_CONNECTED)
  {
    delay(500);
    Serial.print(".");
  }
  Serial.println();
  Serial.println("WiFi connected");
}


void loop()
{
  if (WiFi.status() == WL_CONNECTED)
  {
    WiFiClientSecure client;

    client.setInsecure();
    HTTPClient http;
    http.begin(client, firebaseURL);

    int response = http.GET();
    if (response == 200)
    {
      String data = http.getString();

      Serial.print("Firebase value = ");
      Serial.println(data);
      if (data == "1")
      {
        digitalWrite(led, HIGH);
        Serial.println("LED ON");
        delay(500);
        digitalWrite(led, LOW);
        http.PUT("0");
      }
      else
      {
        digitalWrite(led, LOW);
      }
    }
    else
    {
      Serial.print("Firebase error: ");
      Serial.println(response);
    }
    http.end();
  }
  delay(1000);
}