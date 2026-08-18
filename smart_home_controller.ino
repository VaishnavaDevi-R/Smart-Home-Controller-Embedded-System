#include <DHT.h>

// ======================================================
// SMART HOME CONTROLLER
// ESP32 + Wokwi Simulation
// ======================================================

// ---------------- SENSOR PINS ----------------
#define PIR_PIN 13
#define DHT_PIN 14
#define LDR_PIN 34

// ---------------- OUTPUT PINS ----------------
#define LIGHT_PIN 26
#define FAN_PIN 25
#define BUZZER_PIN 27
#define RED_LED_PIN 32
#define GREEN_LED_PIN 2

// ---------------- MANUAL SWITCHES ----------------
#define LIGHT_SWITCH 18
#define FAN_SWITCH 19
#define SECURITY_SWITCH 23

// ---------------- DHT CONFIGURATION ----------------
#define DHT_TYPE DHT22

DHT dht(DHT_PIN, DHT_TYPE);

// ---------------- AUTOMATION SETTINGS ----------------

// LDR threshold
// Lower value = darker room
#define DARK_THRESHOLD 1800

// Fan hysteresis
#define FAN_ON_TEMP 30.0
#define FAN_OFF_TEMP 28.0

// Light turns OFF after 10 seconds without motion
#define MOTION_TIMEOUT 10000UL

// ---------------- SYSTEM VARIABLES ----------------

bool motionDetected = false;
bool securityMode = false;

bool lightState = false;
bool fanState = false;
bool alarmState = false;

bool manualLightControl = false;
bool manualFanControl = false;

int lightSensorValue = 0;

float temperature = 0.0;

unsigned long lastMotionTime = 0;

// ======================================================
// SETUP
// ======================================================

void setup()
{
    Serial.begin(115200);

    // Start temperature sensor
    dht.begin();

    // ---------------- INPUTS ----------------

    pinMode(PIR_PIN, INPUT);
    pinMode(LDR_PIN, INPUT);

    pinMode(LIGHT_SWITCH, INPUT_PULLUP);
    pinMode(FAN_SWITCH, INPUT_PULLUP);
    pinMode(SECURITY_SWITCH, INPUT_PULLUP);

    // ---------------- OUTPUTS ----------------

    pinMode(LIGHT_PIN, OUTPUT);
    pinMode(FAN_PIN, OUTPUT);
    pinMode(BUZZER_PIN, OUTPUT);
    pinMode(RED_LED_PIN, OUTPUT);
    pinMode(GREEN_LED_PIN, OUTPUT);

    // ---------------- INITIAL STATES ----------------

    digitalWrite(LIGHT_PIN, LOW);
    digitalWrite(FAN_PIN, LOW);
    digitalWrite(BUZZER_PIN, LOW);
    digitalWrite(RED_LED_PIN, LOW);
    digitalWrite(GREEN_LED_PIN, HIGH);

    Serial.println();
    Serial.println("========================================");
    Serial.println("        SMART HOME CONTROLLER");
    Serial.println("        ESP32 EMBEDDED SYSTEM");
    Serial.println("========================================");

    Serial.println("System Initializing...");
    delay(1000);

    Serial.println("System Ready!");
    Serial.println();

    lastMotionTime = millis();
}

// ======================================================
// MAIN LOOP
// ======================================================

void loop()
{
    // 1. Read all sensors
    readSensors();

    // 2. Check security system
    handleSecurity();

    // 3. Check manual controls
    handleManualControls();

    // 4. Automatic light control
    handleLighting();

    // 5. Automatic fan control
    handleFan();

    // 6. Display system status
    printSystemStatus();

    delay(1000);
}

// ======================================================
// SENSOR READING
// ======================================================

void readSensors()
{
    // ---------------- PIR ----------------

    motionDetected = digitalRead(PIR_PIN);

    if (motionDetected)
    {
        lastMotionTime = millis();
    }

    // ---------------- LDR ----------------

    lightSensorValue = analogRead(LDR_PIN);

    // ---------------- DHT22 ----------------

    float newTemperature = dht.readTemperature();

    if (!isnan(newTemperature))
    {
        temperature = newTemperature;
    }
    else
    {
        Serial.println("WARNING: DHT22 reading failed!");
    }
}

// ======================================================
// AUTOMATIC LIGHT CONTROL
// ======================================================

void handleLighting()
{
    // Manual control gets priority
    if (manualLightControl)
    {
        digitalWrite(LIGHT_PIN, lightState);
        return;
    }

    // Determine room condition
    bool roomDark = lightSensorValue < DARK_THRESHOLD;

    // ---------------- LIGHT ON ----------------

    if (motionDetected && roomDark)
    {
        lightState = true;

        lastMotionTime = millis();
    }

    // ---------------- LIGHT OFF ----------------

    if (!motionDetected &&
        millis() - lastMotionTime >= MOTION_TIMEOUT)
    {
        lightState = false;
    }

    digitalWrite(LIGHT_PIN, lightState);
}

// ======================================================
// TEMPERATURE-BASED FAN CONTROL
// ======================================================

void handleFan()
{
    // Manual control gets priority
    if (manualFanControl)
    {
        digitalWrite(FAN_PIN, fanState);
        return;
    }

    // ---------------- FAN ON ----------------

    if (temperature >= FAN_ON_TEMP)
    {
        fanState = true;
    }

    // ---------------- FAN OFF ----------------

    else if (temperature <= FAN_OFF_TEMP)
    {
        fanState = false;
    }

    digitalWrite(FAN_PIN, fanState);
}

// ======================================================
// SECURITY SYSTEM
// ======================================================

void handleSecurity()
{
    // Security switch uses INPUT_PULLUP
    securityMode = !digitalRead(SECURITY_SWITCH);

    // Security enabled + motion detected
    if (securityMode && motionDetected)
    {
        alarmState = true;

        digitalWrite(BUZZER_PIN, HIGH);
        digitalWrite(RED_LED_PIN, HIGH);
        digitalWrite(GREEN_LED_PIN, LOW);
    }

    // Security safe
    else
    {
        alarmState = false;

        digitalWrite(BUZZER_PIN, LOW);
        digitalWrite(RED_LED_PIN, LOW);
        digitalWrite(GREEN_LED_PIN, HIGH);
    }
}

// ======================================================
// MANUAL CONTROL
// ======================================================

void handleManualControls()
{
    // ---------------- MANUAL LIGHT ----------------

    if (digitalRead(LIGHT_SWITCH) == LOW)
    {
        manualLightControl = true;

        lightState = !lightState;

        Serial.println("Manual Light Control");

        delay(250);
    }

    // ---------------- MANUAL FAN ----------------

    if (digitalRead(FAN_SWITCH) == LOW)
    {
        manualFanControl = true;

        fanState = !fanState;

        Serial.println("Manual Fan Control");

        delay(250);
    }
}

// ======================================================
// SERIAL MONITOR
// ======================================================

void printSystemStatus()
{
    Serial.println("----------------------------------------");

    // Temperature
    Serial.print("Temperature : ");

    if (isnan(temperature))
    {
        Serial.println("ERROR");
    }
    else
    {
        Serial.print(temperature);
        Serial.println(" C");
    }

    // LDR
    Serial.print("LDR Value   : ");
    Serial.println(lightSensorValue);

    // Room condition
    Serial.print("Room        : ");

    if (lightSensorValue < DARK_THRESHOLD)
    {
        Serial.println("DARK");
    }
    else
    {
        Serial.println("BRIGHT");
    }

    // Motion
    Serial.print("Motion      : ");

    if (motionDetected)
    {
        Serial.println("DETECTED");
    }
    else
    {
        Serial.println("NOT DETECTED");
    }

    // Light
    Serial.print("Light       : ");

    if (lightState)
    {
        Serial.println("ON");
    }
    else
    {
        Serial.println("OFF");
    }

    // Fan
    Serial.print("Fan         : ");

    if (fanState)
    {
        Serial.println("ON");
    }
    else
    {
        Serial.println("OFF");
    }

    // Security
    Serial.print("Security    : ");

    if (securityMode)
    {
        Serial.println("ARMED");
    }
    else
    {
        Serial.println("SAFE");
    }

    // Alarm
    Serial.print("Alarm       : ");

    if (alarmState)
    {
        Serial.println("INTRUDER ALERT");
    }
    else
    {
        Serial.println("OFF");
    }

    Serial.println("----------------------------------------");
}