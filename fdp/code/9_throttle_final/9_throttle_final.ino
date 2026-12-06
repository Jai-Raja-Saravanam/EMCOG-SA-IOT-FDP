
#include <WiFi.h>
#include <HTTPClient.h>

const char* ssid = "jai";
const char* password = "xxxxx";

String firebaseurl = "https://sa-iot-fdb78-default-rtdb.asia-southeast1.firebasedatabase.app/";

String hornurl = firebaseurl + "horn.json";
String indicatorurl = firebaseurl + "indicator.json";
String headlighturl = firebaseurl + "headlight.json";
String throttleurl = firebaseurl + "throttle.json";

#define HORN_LED 2
#define LEFT_LED 18
#define RIGHT_LED 19
#define HEADLIGHT_LED 21

#define ADC_PIN 34

int adc_value;
int throttle;

// Read Firebase integer value
int read_firebase(String url)
{
    HTTPClient http;

    http.begin(url);

    int httpCode = http.GET();

    int value = -1;

    if (httpCode == 200)
    {
        String response = http.getString();
        value = response.toInt();
    }

    http.end();

    return value;
}

// Upload throttle value
void upload_throttle(int value)
{
    HTTPClient http;

    http.begin(throttleurl);

    http.addHeader("Content-Type", "application/json");

    int httpCode = http.PUT(String(value));

    Serial.print("Throttle upload: ");
    Serial.println(httpCode);

    http.end();
}

void setup()
{
    Serial.begin(115200);

    pinMode(HORN_LED, OUTPUT);
    pinMode(LEFT_LED, OUTPUT);
    pinMode(RIGHT_LED, OUTPUT);
    pinMode(HEADLIGHT_LED, OUTPUT);

    pinMode(ADC_PIN, INPUT);

    digitalWrite(HORN_LED, LOW);
    digitalWrite(LEFT_LED, LOW);
    digitalWrite(RIGHT_LED, LOW);
    digitalWrite(HEADLIGHT_LED, LOW);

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
        // 1. HORN

        int horn = read_firebase(hornurl);

        if (horn == 0 || horn == 1)
        {
            digitalWrite(HORN_LED, horn);
        }


        // 2. INDICATOR

        int indicator = read_firebase(indicatorurl);

        if (indicator == 1)
        {
            digitalWrite(LEFT_LED, LOW);
            digitalWrite(RIGHT_LED, LOW);
        }
        else if (indicator == 2)
        {
            digitalWrite(LEFT_LED, LOW);
            digitalWrite(RIGHT_LED, HIGH);
        }
        else if (indicator == 3)
        {
            digitalWrite(LEFT_LED, HIGH);
            digitalWrite(RIGHT_LED, LOW);
        }


        // 3. HEADLIGHT

        int headlight = read_firebase(headlighturl);

        if (headlight == 0 || headlight == 1)
        {
            digitalWrite(HEADLIGHT_LED, headlight);
        }


        // 4. THROTTLE ADC

        adc_value = analogRead(ADC_PIN);

        throttle = (adc_value * 100) / 4095;

        Serial.print("ADC: ");
        Serial.print(adc_value);

        Serial.print("  Throttle: ");
        Serial.println(throttle);


        // 5. UPLOAD THROTTLE

        upload_throttle(throttle);
    }

    delay(1000);
}
