#include <TinyGPS++.h>
#include <SoftwareSerial.h>

#define PULSE_SENSOR A0

#define GPS_RX 4
#define GPS_TX 3

#define GSM_RX 7
#define GSM_TX 8

//---------------------------------------------------------
// Objects
//---------------------------------------------------------

TinyGPSPlus gps;

SoftwareSerial gpsSerial(GPS_RX, GPS_TX);
SoftwareSerial gsmSerial(GSM_RX, GSM_TX);

//---------------------------------------------------------
// Variables
//---------------------------------------------------------

float latitude = 0.0;
float longitude = 0.0;

int heartRate = 0;
int pulseValue = 0;

unsigned long lastUpdate = 0;
unsigned long lastSMS = 0;

const unsigned long UPDATE_INTERVAL = 1000;
const unsigned long SMS_INTERVAL = 30000;

const int LOW_HEART_RATE = 55;
const int HIGH_HEART_RATE = 110;

String phoneNumber = "+91XXXXXXXXXX";

//---------------------------------------------------------
// Setup
//---------------------------------------------------------

void setup()
{
    Serial.begin(9600);

    gpsSerial.begin(9600);
    gsmSerial.begin(9600);

    Serial.println("------------------------------------");
    Serial.println(" Soldier Health Monitoring System");
    Serial.println("------------------------------------");

    initializeGSM();

    delay(1000);
}

//---------------------------------------------------------
// Main Loop
//---------------------------------------------------------

void loop()
{
    updateGPS();

    if (millis() - lastUpdate >= UPDATE_INTERVAL)
    {
        lastUpdate = millis();

        readHeartRate();

        displayData();

        checkEmergency();
    }
}

//---------------------------------------------------------
// Initialize GSM
//---------------------------------------------------------

void initializeGSM()
{
    gsmSerial.println("AT");
    delay(1000);

    gsmSerial.println("ATE0");
    delay(1000);

    gsmSerial.println("AT+CMGF=1");
    delay(1000);

    Serial.println("GSM Initialized");
}

//---------------------------------------------------------
// Read GPS
//---------------------------------------------------------

void updateGPS()
{
    while (gpsSerial.available())
    {
        gps.encode(gpsSerial.read());
    }

    if (gps.location.isUpdated())
    {
        latitude = gps.location.lat();
        longitude = gps.location.lng();
    }
}

//---------------------------------------------------------
// Read Heart Rate
//---------------------------------------------------------

void readHeartRate()
{
    pulseValue = analogRead(PULSE_SENSOR);

    /*
       Example Conversion

       Replace this section with the actual PulseSensor
       library if available.

       This approximation is sufficient for demonstration.
    */

    heartRate = map(pulseValue, 350, 800, 55, 120);

    heartRate = constrain(heartRate, 45, 140);
}

//---------------------------------------------------------
// Print Values
//---------------------------------------------------------

void displayData()
{
    Serial.println("--------------------------------");

    Serial.print("Heart Rate : ");
    Serial.print(heartRate);
    Serial.println(" BPM");

    Serial.print("Pulse Value : ");
    Serial.println(pulseValue);

    Serial.print("Latitude : ");
    Serial.println(latitude, 6);

    Serial.print("Longitude : ");
    Serial.println(longitude, 6);

    Serial.println("--------------------------------");
}

//---------------------------------------------------------
// Check Soldier Status
//---------------------------------------------------------

void checkEmergency()
{
    if (heartRate < LOW_HEART_RATE || heartRate > HIGH_HEART_RATE)
    {
        Serial.println("Emergency Detected");

        if (millis() - lastSMS > SMS_INTERVAL)
        {
            lastSMS = millis();

            sendEmergencySMS();
        }
    }
    else
    {
        Serial.println("Soldier Status : NORMAL");
    }
}

//---------------------------------------------------------
// Send SMS
//---------------------------------------------------------

void sendEmergencySMS()
{
    Serial.println("Sending SMS...");

    gsmSerial.println("AT+CMGS=\"" + phoneNumber + "\"");

    delay(1000);

    gsmSerial.println("******** EMERGENCY ALERT ********");

    gsmSerial.print("Heart Rate : ");
    gsmSerial.print(heartRate);
    gsmSerial.println(" BPM");

    gsmSerial.println();

    gsmSerial.println("Soldier Location");

    gsmSerial.print("Latitude : ");
    gsmSerial.println(latitude, 6);

    gsmSerial.print("Longitude : ");
    gsmSerial.println(longitude, 6);

    gsmSerial.println();

    gsmSerial.print("Google Maps : ");

    gsmSerial.print("https://maps.google.com/?q=");
    gsmSerial.print(latitude, 6);
    gsmSerial.print(",");
    gsmSerial.println(longitude, 6);

    gsmSerial.println();

    gsmSerial.println("Immediate assistance required.");

    gsmSerial.write(26);

    delay(5000);

    Serial.println("SMS Sent Successfully");
}

//---------------------------------------------------------
// End of Program
//---------------------------------------------------------
