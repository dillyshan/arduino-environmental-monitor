
/*
 * SMART ENVIRONMENTAL MONITORING SYSTEM
 *
 * Features:
 * - DHT11 temperature and humidity monitoring
 * - LCD1602 I2C display
 * - Celsius/Fahrenheit toggle button
 * - Warning LED when temperature >= 26 C
 * - Continuous buzzer alarm when temperature >= 26 C
 * - CSV serial logging for Python
 *
 * Connections:
 * DHT11 Signal -> D2
 * Button       -> D4 and GND
 * Warning LED  -> D8 through 220 ohm resistor
 * Buzzer       -> D9 through 1k resistor to transistor base
 *
 * Transistor circuit:
 * 2N2222A Base      -> 1k resistor -> D9
 * 2N2222A Collector -> Buzzer (-)
 * 2N2222A Emitter   -> GND
 * Buzzer (+)        -> Rated positive supply
 *
 * LCD SDA -> A4
 * LCD SCL -> A5
 * LCD VCC -> 5V
 * LCD GND -> GND
 *
 * Buzzer control assumes an active buzzer.
 */

#include <Wire.h>
#include <DHT.h>
#include <hd44780.h>
#include <hd44780ioClass/hd44780_I2Cexp.h>

// --------------------------------
// PIN DEFINITIONS
// --------------------------------

#define DHTPIN 2
#define DHTTYPE DHT11

#define BUTTON_PIN 4
#define LED_PIN 8
#define BUZZER_PIN 9

// --------------------------------
// OBJECTS
// --------------------------------

DHT dht(DHTPIN, DHTTYPE);
hd44780_I2Cexp lcd;

// --------------------------------
// SETTINGS
// --------------------------------

// Warning threshold in Celsius
const float temperatureLimit = 26.0;

// Read sensor every 2 seconds
const unsigned long interval = 2000;
unsigned long previousMillis = 0;

// --------------------------------
// TEMPERATURE DISPLAY MODE
// --------------------------------

// false = Celsius
// true = Fahrenheit
bool displayFahrenheit = false;

// --------------------------------
// BUTTON DEBOUNCING
// --------------------------------

int lastButtonReading = HIGH;
int stableButtonState = HIGH;

unsigned long lastDebounceTime = 0;
const unsigned long debounceDelay = 50;

// --------------------------------
// SENSOR DATA
// --------------------------------

float lastTemperature = 0;
float lastHumidity = 0;

bool readingAvailable = false;
bool sensorError = false;
bool lcdReady = false;


// --------------------------------
// LCD DISPLAY FUNCTION
// --------------------------------

void updateLCD() {

  if (!lcdReady) {
    return;
  }

  // Clear both LCD rows
  lcd.setCursor(0, 0);
  lcd.print("                ");

  lcd.setCursor(0, 1);
  lcd.print("                ");

  // Display sensor error if DHT11 fails
  if (sensorError) {

    lcd.setCursor(0, 0);
    lcd.print("SENSOR ERROR");

    lcd.setCursor(0, 1);
    lcd.print("Check DHT11");

    return;
  }

  // No valid readings available yet
  if (!readingAvailable) {
    return;
  }

  // Convert temperature for display only
  float displayTemperature = lastTemperature;

  if (displayFahrenheit) {
    displayTemperature =
      lastTemperature * 9.0 / 5.0 + 32.0;
  }

  // --------------------------------
  // LCD FIRST ROW
  // --------------------------------

  lcd.setCursor(0, 0);

  lcd.print("T:");
  lcd.print(displayTemperature, 1);

  if (displayFahrenheit) {
    lcd.print("F");
  } else {
    lcd.print("C");
  }

  lcd.print(" H:");
  lcd.print(lastHumidity, 0);
  lcd.print("%");

  // --------------------------------
  // LCD SECOND ROW
  // --------------------------------

  lcd.setCursor(0, 1);

  // Warning always uses Celsius
  if (lastTemperature >= temperatureLimit) {
    lcd.print("Status: WARNING");
  } else {
    lcd.print("Status: NORMAL");
  }
}


// --------------------------------
// BUTTON FUNCTION
// --------------------------------

void checkButton() {

  int reading = digitalRead(BUTTON_PIN);

  // Detect a change in button input
  if (reading != lastButtonReading) {
    lastDebounceTime = millis();
  }

  // Debounce the button
  if (millis() - lastDebounceTime > debounceDelay) {

    if (reading != stableButtonState) {

      stableButtonState = reading;

      // INPUT_PULLUP: LOW means pressed
      if (stableButtonState == LOW) {

        // Toggle Celsius/Fahrenheit
        displayFahrenheit = !displayFahrenheit;

        // Refresh display immediately
        updateLCD();
      }
    }
  }

  lastButtonReading = reading;
}


// --------------------------------
// ARDUINO SETUP
// --------------------------------

void setup() {

  // Serial communication for Python CSV logger
  Serial.begin(9600);

  // Set LED and buzzer as outputs
  pinMode(LED_PIN, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);

  // Start both alarms OFF
  digitalWrite(LED_PIN, LOW);
  digitalWrite(BUZZER_PIN, LOW);

  // Enable internal pull-up resistor for button
  pinMode(BUTTON_PIN, INPUT_PULLUP);

  // Initialize DHT11
  dht.begin();

  // Initialize LCD1602
  int lcdStatus = lcd.begin(16, 2);

  if (lcdStatus == 0) {

    lcdReady = true;

    lcd.clear();

    lcd.setCursor(0, 0);
    lcd.print("Environmental");

    lcd.setCursor(0, 1);
    lcd.print("Monitor Ready!");
  }

  // CSV header for Python logger
  Serial.println(
    "time_ms,temperature_c,humidity_pct,status"
  );
}


// --------------------------------
// MAIN LOOP
// --------------------------------

void loop() {

  // Check button continuously
  checkButton();

  unsigned long currentMillis = millis();

  // Read DHT11 every 2 seconds
  if (currentMillis - previousMillis >= interval) {

    previousMillis = currentMillis;

    // Read temperature and humidity
    float temperature = dht.readTemperature();
    float humidity = dht.readHumidity();

    // --------------------------------
    // SENSOR ERROR CHECK
    // --------------------------------

    if (isnan(temperature) || isnan(humidity)) {

      sensorError = true;
      readingAvailable = false;

      // LED ON to indicate a sensor fault
      digitalWrite(LED_PIN, HIGH);

      // Buzzer OFF during sensor errors
      digitalWrite(BUZZER_PIN, LOW);

      // Maintain compatible CSV output
      Serial.print(currentMillis);
      Serial.println(",NaN,NaN,SENSOR_ERROR");

      updateLCD();

      return;
    }

    // --------------------------------
    // SAVE SENSOR READINGS
    // --------------------------------

    lastTemperature = temperature;
    lastHumidity = humidity;

    readingAvailable = true;
    sensorError = false;

    // --------------------------------
    // TEMPERATURE WARNING
    // --------------------------------

    bool warning = temperature >= temperatureLimit;

    if (warning) {

      // Temperature >= 26 C

      // Turn warning LED ON
      digitalWrite(LED_PIN, HIGH);

      // Turn buzzer ON continuously
      digitalWrite(BUZZER_PIN, HIGH);

    } else {

      // Temperature below 26 C

      // Turn warning LED OFF
      digitalWrite(LED_PIN, LOW);

      // Turn buzzer OFF
      digitalWrite(BUZZER_PIN, LOW);
    }

    // --------------------------------
    // CSV SERIAL OUTPUT
    // --------------------------------

    Serial.print(currentMillis);
    Serial.print(",");

    // Always log temperature in Celsius
    Serial.print(temperature, 1);
    Serial.print(",");

    Serial.print(humidity, 1);
    Serial.print(",");

    if (warning) {
      Serial.println("WARNING");
    } else {
      Serial.println("NORMAL");
    }

    // --------------------------------
    // UPDATE LCD
    // --------------------------------

    updateLCD();
  }
}
