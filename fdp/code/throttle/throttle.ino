#include <WiFi.h>
#include <HTTPClient.h>
#include <WiFiClientSecure.h>

char ssid[] = "Jai";
char password[] = "Jairaja1";

int led = 2;

// Firebase location
String firebaseURL =
"https://button-b5bf4-default-rtdb.asia-southeast1.firebasedatabase.app/data/throttle.json";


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
    int raw_value = analogRead(32);
    uint8_t throttle_percentage =raw_value/4095.0*100;
    String throttle_string = String(throttle_percentage);
    Serial.println(throttle_string);

    WiFiClientSecure client;

    client.setInsecure();
    HTTPClient http;
    http.begin(client, firebaseURL);

    http.PUT(throttle_string);
    
  delay(1000);
}
}



