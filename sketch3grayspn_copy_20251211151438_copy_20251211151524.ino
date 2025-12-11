#include <Adafruit_CircuitPlayground.h>

int DARK_THRESHOLD = 90; //higher number means more darkness is needed to pass the threshold
float HOT_THRESHOLD_C = 30.0; // temperature in celsius

#define EVENT_LIGHT_DARK "DARK"
#define EVENT_LIGHT_NORMAL "NORMAL"
#define EVENT_SHAKE "SHAKE"
#define EVENT_HEAT "HEAT"
#define EVENT_BUTTON_B "NEXT_SCENE"

bool isDark = false;
bool isHot = false;

float shakeThreshold = 20.0; // decrease number to increase sensitivity
bool isShaking = false;

void setup() {
  Serial.begin(9600);
  CircuitPlayground.begin();
  
}

void loop() {
  if (CircuitPlayground.rightButton()) {
    Serial.println(EVENT_BUTTON_B); //Press B button to change scenes setup
    delay(300); // Debounce delay
  }

  // light sensor
  int currentLight = CircuitPlayground.lightSensor();
  if (currentLight < DARK_THRESHOLD && !isDark) {
    isDark = true;
    Serial.println(EVENT_LIGHT_DARK);
  } else if (currentLight >= DARK_THRESHOLD && isDark) {
    isDark = false;
    Serial.println(EVENT_LIGHT_NORMAL);
  }

 //temp reader
  float currentTemp = CircuitPlayground.temperature();
  if (currentTemp > HOT_THRESHOLD_C && !isHot) {
    isHot = true;
    Serial.println(EVENT_HEAT);
  } else if (currentTemp <= HOT_THRESHOLD_C && isHot) {
    isHot = false;
    Serial.println(EVENT_LIGHT_NORMAL); // revert to normal 
  }
  // motion detector vv
  float x = CircuitPlayground.motionX();
  float y = CircuitPlayground.motionY();
  float z = CircuitPlayground.motionZ();
  float accelerationMagnitude = sqrt(x*x + y*y + z*z); // Calculate total acceleration

  if (accelerationMagnitude > shakeThreshold && !isShaking) {
    isShaking = true;
    Serial.println(EVENT_SHAKE);
  } else if (accelerationMagnitude <= shakeThreshold && isShaking) {
    isShaking = false;
    Serial.println(EVENT_LIGHT_NORMAL); // Revert to normal state logic
  }

 
  delay(150);
}
