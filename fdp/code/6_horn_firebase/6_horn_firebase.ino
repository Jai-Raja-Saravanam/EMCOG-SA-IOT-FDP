#include <WiFi.h>
#include <HTTPClient.h>

const char* ssid = "jai";
const char* password = "xxxxx";

String firebaseurl = "https://sa-iot-fdb78-default-rtdb.asia-southeast1.firebasedatabase.app/";
String hornurl = firebaseurl+"horn.json";

#define LED 2

void setup()
{
    Serial.begin(115200);

    pinMode(LED, OUTPUT);

    WiFi.begin(ssid, password);

    Serial.print("Connecting to WiFi");

    while (WiFi.status() != WL_CONNECTED)
    {
        delay(500);
        Serial.print(".");
    }

    Serial.println("\nWiFi Connected");
}

void loop()
{
    if (WiFi.status() == WL_CONNECTED)
    {
        HTTPClient http;

        http.begin(hornurl);

        int httpCode = http.GET();

        if (httpCode == 200)
        {
            String response = http.getString();

            Serial.println(response);

            if (response == "1")
            {
                digitalWrite(LED, HIGH);
            }
            else if (response == "0")
            {
                digitalWrite(LED, LOW);
            }
        }

        http.end();
    }

    delay(1000);
}