/************************************************************
  IoT Based Hydroponics System
  Board       : ESP8266 NodeMCU
  Sensors     : DHT11, LDR Digital Output (DO)
  Display     : 16x2 I2C LCD
  IoT Platform: Blynk
  Relays      : Grow Light, Cooling Fan, Water Pump

  IMPORTANT:
  - Assumes active-LOW relay modules.
  - Assumes LDR digital output: LOW = Bright.
  - LCD uses default-safe I2C pins: SDA=D2, SCL=D1.
  - Verify relay wiring and boot behaviour before connecting
    mains-powered loads.
************************************************************/

#define BLYNK_TEMPLATE_ID   "TMPLxxxxxxxx"
#define BLYNK_TEMPLATE_NAME "IoT Hydroponic Project"
#define BLYNK_AUTH_TOKEN    "Your_Auth_Token"

#define BLYNK_PRINT Serial

#include <ESP8266WiFi.h>
#include <BlynkSimpleEsp8266.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <DHT.h>

// ---------------- Wi-Fi credentials ----------------

char ssid[] = "Your_SSID";
char pass[] = "Your_PASSWORD";

// ---------------- Hardware configuration ----------------

#define LCD_ADDRESS 0x27
#define LCD_COLUMNS 16
#define LCD_ROWS    2

// ESP8266 I2C defaults
#define LCD_SDA_PIN D2
#define LCD_SCL_PIN D1

// Sensors
#define LDR_PIN  D5       // Connect LDR module DO here
#define DHT_PIN  D6
#define DHT_TYPE DHT11

// Relay inputs (active-LOW relay board assumed)
#define LED_RELAY_PIN  D7
#define FAN_RELAY_PIN  D8
#define PUMP_RELAY_PIN D3

#define RELAY_ON  LOW
#define RELAY_OFF HIGH

// Original project logic: LOW from LDR DO means bright.
// Change to HIGH if your module has the opposite output logic.
#define LDR_BRIGHT_STATE LOW

// ---------------- Blynk virtual pins ----------------

#define V_LIGHT_STATUS V0
#define V_TEMPERATURE  V1
#define V_HUMIDITY     V2
#define V_LED_CONTROL  V3
#define V_FAN_CONTROL  V4
#define V_PUMP_CONTROL V5

// ---------------- Objects and state ----------------

LiquidCrystal_I2C lcd(LCD_ADDRESS, LCD_COLUMNS, LCD_ROWS);
DHT dht(DHT_PIN, DHT_TYPE);
BlynkTimer timer;

bool ledState = false;
bool fanState = false;
bool pumpState = false;
bool isBright = false;

float temperatureC = NAN;
float humidityPct = NAN;

enum DisplayState {
  DISPLAY_TEMP_HUM,
  DISPLAY_LIGHT,
  DISPLAY_LED,
  DISPLAY_FAN,
  DISPLAY_PUMP
};

DisplayState displayState = DISPLAY_TEMP_HUM;

// ---------------- Relay helpers ----------------

void writeRelay(uint8_t pin, bool on) {
  digitalWrite(pin, on ? RELAY_ON : RELAY_OFF);
}

void applyRelayStates() {
  writeRelay(LED_RELAY_PIN, ledState);
  writeRelay(FAN_RELAY_PIN, fanState);
  writeRelay(PUMP_RELAY_PIN, pumpState);
}

// ---------------- Blynk controls ----------------

BLYNK_WRITE(V_LED_CONTROL) {
  ledState = (param.asInt() != 0);
  writeRelay(LED_RELAY_PIN, ledState);
  Serial.printf("Grow light: %s\n", ledState ? "ON" : "OFF");
}

BLYNK_WRITE(V_FAN_CONTROL) {
  fanState = (param.asInt() != 0);
  writeRelay(FAN_RELAY_PIN, fanState);
  Serial.printf("Cooling fan: %s\n", fanState ? "ON" : "OFF");
}

BLYNK_WRITE(V_PUMP_CONTROL) {
  pumpState = (param.asInt() != 0);
  writeRelay(PUMP_RELAY_PIN, pumpState);
  Serial.printf("Water pump: %s\n", pumpState ? "ON" : "OFF");
}

BLYNK_CONNECTED() {
  Serial.println("Blynk connected; synchronizing controls");
  Blynk.syncVirtual(V_LED_CONTROL, V_FAN_CONTROL, V_PUMP_CONTROL);
}

// ---------------- Sensor acquisition ----------------

void readSensors() {
  const int ldrRaw = digitalRead(LDR_PIN);
  isBright = (ldrRaw == LDR_BRIGHT_STATE);

  const float newTemperature = dht.readTemperature();
  const float newHumidity = dht.readHumidity();

  if (!isnan(newTemperature) && !isnan(newHumidity)) {
    temperatureC = newTemperature;
    humidityPct = newHumidity;
  } else {
    Serial.println(F("DHT11 read failed; retaining last valid reading"));
  }

  Serial.println(F("------------------------------"));
  Serial.printf("Light: %s (DO=%d)\n", isBright ? "Bright" : "Dark", ldrRaw);

  if (!isnan(temperatureC)) {
    Serial.printf("Temperature: %.1f C\n", temperatureC);
  } else {
    Serial.println(F("Temperature: unavailable"));
  }

  if (!isnan(humidityPct)) {
    Serial.printf("Humidity: %.1f %%\n", humidityPct);
  } else {
    Serial.println(F("Humidity: unavailable"));
  }

  if (Blynk.connected()) {
    Blynk.virtualWrite(V_LIGHT_STATUS, isBright ? 1 : 0);

    if (!isnan(temperatureC)) {
      Blynk.virtualWrite(V_TEMPERATURE, temperatureC);
    }

    if (!isnan(humidityPct)) {
      Blynk.virtualWrite(V_HUMIDITY, humidityPct);
    }
  }
}

void publishRelayStates() {
  if (!Blynk.connected()) {
    return;
  }

  Blynk.virtualWrite(V_LED_CONTROL, ledState ? 1 : 0);
  Blynk.virtualWrite(V_FAN_CONTROL, fanState ? 1 : 0);
  Blynk.virtualWrite(V_PUMP_CONTROL, pumpState ? 1 : 0);
}

// ---------------- LCD display ----------------

void updateDisplay() {
  lcd.clear();

  switch (displayState) {
    case DISPLAY_TEMP_HUM:
      lcd.setCursor(0, 0);
      lcd.print(F("Temp:"));
      if (!isnan(temperatureC)) {
        lcd.print(temperatureC, 1);
        lcd.write((uint8_t)223);
        lcd.print(F("C"));
      } else {
        lcd.print(F("N/A"));
      }

      lcd.setCursor(0, 1);
      lcd.print(F("Humidity:"));
      if (!isnan(humidityPct)) {
        lcd.print(humidityPct, 0);
        lcd.print(F("%"));
      } else {
        lcd.print(F("N/A"));
      }
      break;

    case DISPLAY_LIGHT:
      lcd.setCursor(0, 0);
      lcd.print(F("Light Status:"));
      lcd.setCursor(0, 1);
      lcd.print(isBright ? F("Bright") : F("Dark"));
      break;

    case DISPLAY_LED:
      lcd.setCursor(0, 0);
      lcd.print(F("Grow Light:"));
      lcd.setCursor(0, 1);
      lcd.print(ledState ? F("ON") : F("OFF"));
      break;

    case DISPLAY_FAN:
      lcd.setCursor(0, 0);
      lcd.print(F("Cooling Fan:"));
      lcd.setCursor(0, 1);
      lcd.print(fanState ? F("ON") : F("OFF"));
      break;

    case DISPLAY_PUMP:
      lcd.setCursor(0, 0);
      lcd.print(F("Water Pump:"));
      lcd.setCursor(0, 1);
      lcd.print(pumpState ? F("ON") : F("OFF"));
      break;
  }

  displayState = (DisplayState)((displayState + 1) % 5);
}

// ---------------- Connection maintenance ----------------

void maintainConnections() {
  if (WiFi.status() != WL_CONNECTED) {
    Serial.println(F("Wi-Fi disconnected; requesting reconnect"));
    WiFi.reconnect();
    return;
  }

  if (!Blynk.connected()) {
    Serial.println(F("Attempting Blynk connection"));
    Blynk.connect(1000);
  }
}

// ---------------- Setup ----------------

void setup() {
  Serial.begin(9600);
  delay(50);

  // Set relay outputs OFF as early as possible.
  // GPIO0 (D3) and GPIO15 (D8) are ESP8266 boot-strapping pins;
  // external relay circuitry must not force invalid boot levels.
  pinMode(LED_RELAY_PIN, OUTPUT);
  pinMode(FAN_RELAY_PIN, OUTPUT);
  pinMode(PUMP_RELAY_PIN, OUTPUT);

  ledState = false;
  fanState = false;
  pumpState = false;
  applyRelayStates();

  pinMode(LDR_PIN, INPUT);
  dht.begin();

  Wire.begin(LCD_SDA_PIN, LCD_SCL_PIN);
  lcd.init();
  lcd.backlight();

  lcd.setCursor(0, 0);
  lcd.print(F("Hydroponics IoT"));
  lcd.setCursor(0, 1);
  lcd.print(F("Starting..."));

  WiFi.mode(WIFI_STA);
  WiFi.setAutoReconnect(true);
  WiFi.begin(ssid, pass);

  // Non-blocking Blynk configuration; connection is retried by timer.
  Blynk.config(BLYNK_AUTH_TOKEN);

  timer.setInterval(2500L, readSensors);
  timer.setInterval(3000L, updateDisplay);
  timer.setInterval(10000L, publishRelayStates);
  timer.setInterval(5000L, maintainConnections);

  // Take initial readings and show the initial screen.
  readSensors();
  updateDisplay();

  Serial.println(F("Hydroponics system initialized"));
}

// ---------------- Main loop ----------------

void loop() {
  if (Blynk.connected()) {
    Blynk.run();
  }

  timer.run();
}
