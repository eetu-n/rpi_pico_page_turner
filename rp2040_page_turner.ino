
#include <Keyboard.h>                           
#include <KeyboardBLE.h>

#define PIN_LEFT 26
#define PIN_RIGHT 27
const int PIN_BATTERY = A2;

const float V_MAX = 3.0;
const float V_MIN = 2.0;
const float V_REF = 3.333;
const float R_BITS  = 10.0;
const float ADC_STEPS = (1 << int(R_BITS)) - 1;

int batLev = 0;
int batPrev = 0;

int leftPressed = 0;
int rightPressed = 0;

unsigned long lastReportTime = 0;
const unsigned long BAT_DELAY = 60000;

void setup(){
  pinMode(PIN_LEFT, INPUT);
  pinMode(PIN_RIGHT, INPUT);
  pinMode(LED_BUILTIN, OUTPUT);

  KeyboardBLE.begin("rp2040pt");
  digitalWrite(LED_BUILTIN, HIGH);
  delay(3000);
  digitalWrite(LED_BUILTIN, LOW);
}

void report_bat(){
  int raw_value = analogRead(PIN_BATTERY);

  float voltage = (raw_value / ADC_STEPS) * V_REF;

  batLev = (int)((voltage - V_MIN) * 100.0 / (V_MAX - V_MIN));

  // Clamp to 0–100% range
  if (batLev < 0) batLev = 0;
  if (batLev > 100) batLev = 100;

  if ( batLev != batPrev ){
    batPrev = batLev;
    KeyboardBLE.setBattery(batLev);
  }

}

void loop() {
  unsigned long currentMillis = millis();
  if (currentMillis - lastReportTime >= BAT_DELAY) {
    report_bat();
    lastReportTime = currentMillis;
  }

  rightPressed = digitalRead(PIN_RIGHT);
  leftPressed = digitalRead(PIN_LEFT);

  if (rightPressed) {
    digitalWrite(LED_BUILTIN, HIGH);

    KeyboardBLE.write(KEY_RIGHT_ARROW);
    delay(50);
    
    rightPressed = digitalRead(PIN_RIGHT);
    while (rightPressed){
      delay(20);
      rightPressed = digitalRead(PIN_RIGHT);
    }
    digitalWrite(LED_BUILTIN, LOW);
  }

  if (leftPressed) {
    digitalWrite(LED_BUILTIN, HIGH);
    KeyboardBLE.write(KEY_LEFT_ARROW);
    delay(50);
    
    leftPressed = digitalRead(PIN_LEFT);
    while (leftPressed){
      delay(20);
      leftPressed = digitalRead(PIN_LEFT);
    }
    digitalWrite(LED_BUILTIN, LOW);
  }
  
  delay(20);

}
