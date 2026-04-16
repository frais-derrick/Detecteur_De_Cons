#include <Wire.h>
#include "Adafruit_VL53L0X.h"

#define SDA_PIN 8
#define SCL_PIN 5
// Broches supplémentaires
#define XSHUT_PIN 6   // Broche XSHUT du VL53L0X
#define LED_PIN   7   // Broche LED

unsigned long lastBlinkTime = 0;
bool ledState = false;
int blinkInterval = 0; // 0 = LED éteinte

Adafruit_VL53L0X lox = Adafruit_VL53L0X();

void setup() {
  Serial.begin(115200);

  // wait until serial port opens for native USB devices
  /*
  while (! Serial) {
    delay(1);
  }
  */


  // Configuration des broches
  pinMode(XSHUT_PIN, OUTPUT);
  pinMode(LED_PIN, OUTPUT);

  // Éteindre la LED au démarrage
  digitalWrite(LED_PIN, LOW);

  // Séquence reset du VL53L0X via XSHUT
  digitalWrite(XSHUT_PIN, LOW);  // Mettre le capteur en veille
  delay(10);
  digitalWrite(XSHUT_PIN, HIGH); // Réveiller le capteur
  delay(10);


  Wire.setSDA(SDA_PIN);
  Wire.setSCL(SCL_PIN);
  Wire.begin();

  Serial.println("Adafruit VL53L0X test.");
  if (!lox.begin()) {
    Serial.println(F("Failed to boot VL53L0X"));
    while(1);
  }
  // power
  Serial.println(F("VL53L0X API Continuous Ranging example\n\n"));


 
  lox.configSensor(Adafruit_VL53L0X::VL53L0X_SENSE_LONG_RANGE);
  delay(100);

   // start continuous ranging
  lox.startRangeContinuous();

  // start continuous ranging
  ///$$$lox.startRangeContinuous();
}

// Gère le clignotement sans bloquer (pas de delay)
void updateLed() {
  if (blinkInterval == 0) {
    // LED éteinte
    digitalWrite(LED_PIN, LOW);
    ledState = false;
    return;
  }

  unsigned long now = millis();
  if (now - lastBlinkTime >= (unsigned long)blinkInterval) {
    lastBlinkTime = now;
    ledState = !ledState;
    digitalWrite(LED_PIN, ledState ? HIGH : LOW);
  }
}

// Seuils de distance (en mm)
#define DIST_MAX     1700  // Au-delà : LED éteinte
#define DIST_MEDIUM  1000  // En dessous : clignotement rapide

// Périodes de clignotement (en ms)
#define BLINK_SLOW   500   // Entre 2000mm et 1000mm
#define BLINK_FAST   100   // En dessous de 1000mm

void loop(){

 if (lox.isRangeComplete()) {
        
    int distance = lox.readRange();
    Serial.print("Distance in mm: ");
    Serial.println(distance);


    if (distance >= DIST_MAX) {
      // Entre 1m et 2m : clignotement lent
      blinkInterval = 0;

    } else {
      // Moins de 1m : clignotement rapide
      // Interpolation linéaire entre BLINK_FAST (0mm) et BLINK_SLOW (1000mm)
      blinkInterval = map(distance, 0, DIST_MAX, BLINK_FAST, BLINK_SLOW);
      blinkInterval = constrain(blinkInterval, BLINK_FAST, BLINK_SLOW);
    }


  updateLed();

  }
}

void loopex() {
  /*
  if (lox.isRangeComplete()) {
    Serial.print("Distance in mm: ");
    Serial.println(lox.readRange());
  }
  */
   delay(100);
 VL53L0X_RangingMeasurementData_t measure;
  lox.rangingTest(&measure, false);

  if (measure.RangeStatus != 4) {
    int distance = measure.RangeMilliMeter >>2 ;
    Serial.print("Distance (mm) : ");
    Serial.println(distance);

    //if (distance > (DIST_MAX*2)) {
      // Trop loin : LED éteinte
     // blinkInterval = 0;

    //} else if (distance >= DIST_MAX) {
    if (distance >= DIST_MAX) {
      // Entre 1m et 2m : clignotement lent
      blinkInterval = blinkInterval;

    } else {
      // Moins de 1m : clignotement rapide
      // Interpolation linéaire entre BLINK_FAST (0mm) et BLINK_SLOW (1000mm)
      blinkInterval = map(distance, 0, DIST_MAX, BLINK_FAST, BLINK_SLOW);
      blinkInterval = constrain(blinkInterval, BLINK_FAST, BLINK_SLOW);
    }

  } else {
    Serial.println("Hors plage");
    blinkInterval = 0;
  }

  updateLed();

}