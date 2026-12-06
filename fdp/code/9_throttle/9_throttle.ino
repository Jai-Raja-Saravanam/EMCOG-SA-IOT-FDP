
#include <WiFi.h>
#include <HTTPClient.h>

const char* ssid = "jai";
const char* password = "xxxxx";

String firebaseurl = "https://sa-iot-fdb78-default-rtdb.asia-southeast1.firebasedatabase.app/";

String hornurl = firebaseurl + "horn.json";
String throttleurl = firebaseurl + "throttle.json";

#define LED 2
#define ADC_PIN 34

int adc_value;

void setup()
{
    Serial.begin(115200);

    pinMode(LED, OUTPUT);
    pinMode(ADC_PIN, INPUT);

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

        // 1. RECEIVE HORN DATA

        http.begin(hornurl);

        int httpCode = http.GET();

        if (httpCode == 200)
        {
            String response = http.getString();

            Serial.print("Horn: ");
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



        adc_value = analogRead(ADC_PIN);

        int throttle = adc_value/4095*100;

        Serial.print("ADC: ");
        Serial.print(adc_value);

        Serial.print("  Throttle: ");
        Serial.println(throttle);


        // 3. UPLOAD THROTTLE TO FIREBASE

        http.begin(throttleurl);

        http.addHeader("Content-Type", "application/json");

        int uploadCode = http.PUT(String(throttle));

        Serial.print("Upload status: ");
        Serial.println(uploadCode);

        http.end();
    }

    delay(1000);
}
