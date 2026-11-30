
#include <ESP8266WiFi.h>
#include <KiwisIoT.h>
#include <DHT.h>

// WiFi Credentials
const char* ssid = "wifi name";
const char* pass = "wifi password";

// KiwisIoT Topic ID
const char* topic = "dash_Topic id";

// KiwisIoT
KiwisIoT kiwisiot(ssid, pass, topic);

// DHT11
#define DHT_PIN D5
#define DHT_TYPE DHT11
DHT dht(DHT_PIN, DHT_TYPE);

// Sensor Pins
#define IR_ENTRY D1
#define IR_EXIT D2
#define TRIG_PIN D6
#define ECHO_PIN D7
#define LDR_PIN D0

// Output Pins
#define GREEN_LED D3
#define RED_LED D4
#define BUZZER D8

// Settings
const int MAX_PASSENGERS = 20;
const unsigned long debounceTime = 400;
const unsigned long sendInterval = 3000;

// Variables
int passengerCount = 0;

int lastEntryState = HIGH;
int lastExitState = HIGH;

unsigned long lastEntryTime = 0;
unsigned long lastExitTime = 0;
unsigned long lastSendTime = 0;

// Ultrasonic Function
float readDistance() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);

  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);

  digitalWrite(TRIG_PIN, LOW);

  long duration = pulseIn(ECHO_PIN, HIGH, 30000);

  if (duration == 0) {
    return -1;
  }

  return duration * 0.0343 / 2.0;
}

void setup() {
  Serial.begin(115200);

  pinMode(IR_ENTRY, INPUT);
  pinMode(IR_EXIT, INPUT);

  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);

  pinMode(LDR_PIN, INPUT);

  pinMode(GREEN_LED, OUTPUT);
  pinMode(RED_LED, OUTPUT);
  pinMode(BUZZER, OUTPUT);

  digitalWrite(TRIG_PIN, LOW);
  digitalWrite(GREEN_LED, LOW);
  digitalWrite(RED_LED, LOW);
  digitalWrite(BUZZER, LOW);

  dht.begin();

  kiwisiot.begin();

  Serial.println();
  Serial.println("Smart Bus Stop Monitoring Started");
}

void loop() {
  kiwisiot.run();

  // IR Entry Detection
  int entryState = digitalRead(IR_ENTRY);

  if (entryState == LOW &&
      lastEntryState == HIGH &&
      millis() - lastEntryTime > debounceTime) {

    passengerCount++;
    lastEntryTime = millis();

    Serial.println("Passenger Entered");
  }

  lastEntryState = entryState;

  // IR Exit Detection
  int exitState = digitalRead(IR_EXIT);

  if (exitState == LOW &&
      lastExitState == HIGH &&
      millis() - lastExitTime > debounceTime) {

    if (passengerCount > 0) {
      passengerCount--;
    }

    lastExitTime = millis();

    Serial.println("Passenger Exited");
  }

  lastExitState = exitState;

  // DHT11
  float temperature = dht.readTemperature();
  float humidity = dht.readHumidity();

  // LDR
  int lightStatus = digitalRead(LDR_PIN);

  // Ultrasonic
  float distance = readDistance();

  // Crowd Detection
  bool crowded = passengerCount >= MAX_PASSENGERS;

  // LED and Buzzer
  if (crowded) {
    digitalWrite(RED_LED, HIGH);
    digitalWrite(GREEN_LED, LOW);
    digitalWrite(BUZZER, HIGH);
  }
  else {
    digitalWrite(RED_LED, LOW);
    digitalWrite(GREEN_LED, HIGH);
    digitalWrite(BUZZER, LOW);
  }

  // Serial Monitor
  Serial.println("--------------------------");

  Serial.print("Passenger Count: ");
  Serial.println(passengerCount);

  Serial.print("Temperature: ");
  if (!isnan(temperature)) {
    Serial.print(temperature);
    Serial.println(" C");
  } else {
    Serial.println("DHT Error");
  }

  Serial.print("Humidity: ");
  if (!isnan(humidity)) {
    Serial.print(humidity);
    Serial.println(" %");
  } else {
    Serial.println("DHT Error");
  }

  Serial.print("Light Status: ");
  Serial.println(lightStatus);

  Serial.print("Distance: ");
  Serial.println(distance);

  Serial.print("Crowded Alert: ");
  Serial.println(crowded ? "YES" : "NO");

  // KiwisIoT Data Transmission
  if (millis() - lastSendTime >= sendInterval) {

    kiwisiot.send("PassengerCount", passengerCount);

    if (!isnan(temperature)) {
      kiwisiot.send("Temperature", temperature);
    }

    if (!isnan(humidity)) {
      kiwisiot.send("Humidity", humidity);
    }

    kiwisiot.send("LightStatus", lightStatus);

    if (distance >= 0) {
      kiwisiot.send("Distance", distance);
    }

    kiwisiot.send("CrowdedAlert", crowded ? 1 : 0);

    lastSendTime = millis();

    Serial.println("KiwisIoT Data Sent");
  }

  delay(50);
}
