#define BLYNK_TEMPLATE_ID "TMPL3rI1yNMYn"
#define BLYNK_TEMPLATE_NAME "Smart Home"
#define BLYNK_AUTH_TOKEN "bu7TLVXxoVRob5y7Jt3I5MQPz8iu5cx_"

#define BLYNK_PRINT Serial

#include <WiFi.h>
#include <BlynkSimpleEsp32.h>
#include <DHT.h>
#include <IRremote.h>

// -------- WIFI --------
char ssid[] = "Fam";
char pass[] = "12345678";

// -------- PINS --------
#define LDR_PIN 34
#define DHT_PIN 4
#define PIR_PIN 14
#define TOUCH_PIN 32
#define IR_PIN 15
#define LED_PIN 2

#define RELAY1 23
#define RELAY2 22
#define RELAY3 21
#define RELAY4 19

// -------- DHT --------
#define DHT_TYPE DHT22
DHT dht(DHT_PIN, DHT_TYPE);

// -------- STATES --------
bool lightState = false;
int fanSpeed = 0;
bool autoMode = false;

// -------- OVERRIDE --------
unsigned long lastManualTime = 0;
bool manualOverride = false;
#define OVERRIDE_TIME 10000  // 10 sec

// -------- IR --------
unsigned long AUTO_CODE   = 0xE916FF00;
unsigned long MANUAL_CODE = 0xF20DFF00;
unsigned long LIGHT_CODE  = 0xBA45FF00;
unsigned long UP_CODE     = 0xE718FF00;
unsigned long DOWN_CODE   = 0xAD52FF00;

BlynkTimer timer;

// ---------------- SETUP ----------------
void setup() {
  Serial.begin(115200);

  pinMode(LED_PIN, OUTPUT);
  pinMode(PIR_PIN, INPUT);
  pinMode(TOUCH_PIN, INPUT);

  pinMode(RELAY1, OUTPUT);
  pinMode(RELAY2, OUTPUT);
  pinMode(RELAY3, OUTPUT);
  pinMode(RELAY4, OUTPUT);

  digitalWrite(RELAY1, HIGH);
  digitalWrite(RELAY2, HIGH);
  digitalWrite(RELAY3, HIGH);
  digitalWrite(RELAY4, HIGH);

  dht.begin();
  IrReceiver.begin(IR_PIN, ENABLE_LED_FEEDBACK);

  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass);

  timer.setInterval(1000L, sendData);
}

// ---------------- LOOP ----------------
void loop() {
  Blynk.run();
  timer.run();

  // WiFi LED
  digitalWrite(LED_PIN, Blynk.connected());

  // -------- IR --------
  if (IrReceiver.decode()) {
    unsigned long code = IrReceiver.decodedIRData.decodedRawData;

    if (code == AUTO_CODE) autoMode = true;
    else if (code == MANUAL_CODE) autoMode = false;

    if (code == LIGHT_CODE) {
      toggleLight();
      activateOverride();
    }

    else if (code == UP_CODE && fanSpeed < 4) {
      fanSpeed++;
      setFanSpeed();
      activateOverride();
    }

    else if (code == DOWN_CODE && fanSpeed > 0) {
      fanSpeed--;
      setFanSpeed();
      activateOverride();
    }

    IrReceiver.resume();
  }

  // -------- TOUCH --------
  static int lastTouch = LOW;
  int touch = digitalRead(TOUCH_PIN);

  if (touch == HIGH && lastTouch == LOW) {
    toggleLight();
    activateOverride();
    delay(300);
  }
  lastTouch = touch;

  // -------- OVERRIDE TIMER --------
  if (millis() - lastManualTime > OVERRIDE_TIME) {
    manualOverride = false;
  }

  // -------- AUTO MODE --------
  if (autoMode && !manualOverride) {
    int ldr = analogRead(LDR_PIN);
    int motion = digitalRead(PIR_PIN);
    float temp = dht.readTemperature();

    // Light logic
    if (ldr > 2000 && motion == HIGH) setLight(true);
    else setLight(false);

    // Fan logic
    if (temp < 25) fanSpeed = 0;
    else if (temp < 28) fanSpeed = 1;
    else if (temp < 31) fanSpeed = 2;
    else if (temp < 34) fanSpeed = 3;
    else fanSpeed = 4;

    setFanSpeed();
  }
}

// ---------------- SEND DATA ----------------
void sendData() {
  float temp = dht.readTemperature();
  int ldr = analogRead(LDR_PIN);
  int motion = digitalRead(PIR_PIN);

  Blynk.virtualWrite(V0, temp);
  Blynk.virtualWrite(V1, ldr);
  Blynk.virtualWrite(V2, motion);
  Blynk.virtualWrite(V3, fanSpeed);
  Blynk.virtualWrite(V4, lightState);

  // 🔥 Sync slider
  Blynk.virtualWrite(V9, fanSpeed);
}

// ---------------- BLYNK CONTROL ----------------

// Light
BLYNK_WRITE(V5) {
  toggleLight();
  activateOverride();
}

// Mode
BLYNK_WRITE(V8) {
  autoMode = param.asInt();
}

// 🔥 SLIDER CONTROL (IMPORTANT)
BLYNK_WRITE(V9) {
  fanSpeed = param.asInt();
  setFanSpeed();
  activateOverride();

  Serial.print("Slider Speed: ");
  Serial.println(fanSpeed);
}

// ---------------- FUNCTIONS ----------------
void toggleLight() {
  lightState = !lightState;
  setLight(lightState);
}

void setLight(bool state) {
  digitalWrite(RELAY4, state ? LOW : HIGH);
}

void setFanSpeed() {
  digitalWrite(RELAY1, HIGH);
  digitalWrite(RELAY2, HIGH);
  digitalWrite(RELAY3, HIGH);

  switch (fanSpeed) {
    case 1: digitalWrite(RELAY2, LOW); break;
    case 2: digitalWrite(RELAY3, LOW); break;
    case 3:
      digitalWrite(RELAY2, LOW);
      digitalWrite(RELAY3, LOW);
      break;
    case 4: digitalWrite(RELAY1, LOW); break;
  }
}

void activateOverride() {
  manualOverride = true;
  lastManualTime = millis();
}