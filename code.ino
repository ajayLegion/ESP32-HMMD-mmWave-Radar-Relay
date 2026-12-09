#include <Arduino.h>

// HMMD mmWave Radar Pins
#define RADAR_RX 22
#define RADAR_TX 21
#define RADAR_OUT 23

// Relay Pin
#define RELAY_PIN 18

// Detection Settings
#define MAX_RANGE_CM 300
#define MIN_CHANGE_CM 15
#define ABSENT_TIMEOUT 5000

HardwareSerial radar(2);

bool presence = false;

int distanceCm = -1;
int lastReported = -1;

unsigned long lastValidMs = 0;

String line = "";

// Handle Radar Data
void handleLine(const String &s)
{

    if (s == "OFF")
    {

        if (presence)
        {
            Serial.println("No presence detected");
        }

        presence = false;

        distanceCm = -1;
        lastReported = -1;

        digitalWrite(RELAY_PIN, LOW);

        Serial.println("Relay: OFF");
    }

    else if (s == "ON")
    {

        // Wait for valid Range data
    }

    else if (s.startsWith("Range"))
    {

        int d = s.substring(6).toInt();

        // Distance validation
        if (d <= 0 || d > MAX_RANGE_CM)
        {
            return;
        }

        lastValidMs = millis();

        presence = true;
        distanceCm = d;

        // Turn ON relay
        digitalWrite(RELAY_PIN, HIGH);

        if (lastReported < 0 ||
            abs(d - lastReported) >= MIN_CHANGE_CM)
        {

            lastReported = d;

            Serial.printf(
                "Presence: YES | Distance: %d cm | Relay: ON\n",
                d);
        }
    }
}

void setup()
{

    Serial.begin(115200);

    // Radar UART Communication
    radar.begin(
        115200,
        SERIAL_8N1,
        RADAR_RX,
        RADAR_TX);

    // Radar OUT Pin
    pinMode(RADAR_OUT, INPUT);

    // Relay Configuration
    pinMode(RELAY_PIN, OUTPUT);
    digitalWrite(RELAY_PIN, LOW);

    Serial.println("==============================");
    Serial.println("ESP32 HMMD mmWave Radar System");
    Serial.println("==============================");

    Serial.println("Radar Started");
    Serial.println("Relay Control Enabled");
    Serial.println("Waiting for Presence...");
}

void loop()
{

    // Read Radar Serial Data
    while (radar.available())
    {

        char c = radar.read();

        if (c == '\n')
        {

            line.trim();

            if (line.length() > 0)
            {
                handleLine(line);
            }

            line = "";
        }

        else if (c != '\r')
        {

            line += c;

            if (line.length() > 40)
            {
                line = "";
            }
        }
    }

    // Check Presence Timeout
    if (presence &&
        millis() - lastValidMs > ABSENT_TIMEOUT)
    {

        presence = false;

        distanceCm = -1;
        lastReported = -1;

        // Turn OFF relay
        digitalWrite(RELAY_PIN, LOW);

        Serial.println("No presence (Timeout)");
        Serial.println("Relay: OFF");
    }
}