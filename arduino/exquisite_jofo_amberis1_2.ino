

// toewijzing pins
const int trigPin = 9;
const int echoPin = 10;
const int piezoPin = A0;

const int greenLED = 7;
const int redLED = 8;

// ultrasonic sensor
long duration;
float distance;

// gsm detectie
bool phonePresent = false;
bool sensorArmed = true;

unsigned long quietStart = 0;

const int triggerThreshold = 25;
const int resetThreshold = 10;

const unsigned long quietTime = 150;

// houding timing
unsigned long postureStartTime = 0;
unsigned long lastDisplayTime = 0;

const unsigned long postureDelay = 3000;

String posture;

void setup() {
  Serial.begin(9600);

  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);

  pinMode(greenLED, OUTPUT);
  pinMode(redLED, OUTPUT);

  Serial.println("distance,posture,phone,focused,warning");
}

void loop() {

  unsigned long currentTime = millis();

  // 1. piezoelectrische disk sensor lezen

  int piezoValue = analogRead(piezoPin);

  if (sensorArmed && piezoValue > triggerThreshold) {

    phonePresent = !phonePresent;
    sensorArmed = false;

    Serial.print("PIEZO EVENT: ");
    Serial.println(piezoValue);

    Serial.print("gsm: ");
    Serial.println(phonePresent ? "aanwezig" : "afwezig");

    quietStart = millis();
  }

  if (!sensorArmed) {

    if (piezoValue < resetThreshold) {

      if (millis() - quietStart >= quietTime) {
        sensorArmed = true;
        Serial.println("SENSOR READY");
      }

    } else {
      quietStart = millis();
    }
  }

  // 2. ultrasone sensor lezen

  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);

  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);

  digitalWrite(trigPin, LOW);

  duration = pulseIn(echoPin, HIGH, 30000);

  // afstand buite range detecteren
  if (duration == 0) {

    posture = "OUT OF RANGE";

    digitalWrite(greenLED, LOW);
    digitalWrite(redLED, LOW);

    postureStartTime = 0;

    delay(50);
    return;
  }

  distance = duration * 0.0343 / 2;


  // 3. houding classifisiëren
 

  bool poorPosture = distance < 35;

  if (distance >= 35 && distance <= 45) {

    posture = "GOOD";

    digitalWrite(greenLED, HIGH);
    digitalWrite(redLED, LOW);

  }

  else if (distance >= 25 && distance < 35) {

    posture = "WARNING";

    digitalWrite(greenLED, LOW);
    digitalWrite(redLED, HIGH);

  }

  else if (distance < 25) {

    posture = "BAD";

    digitalWrite(greenLED, LOW);
    digitalWrite(redLED, HIGH);

  }

  else {

    posture = "zet u goed";

    digitalWrite(greenLED, LOW);
    digitalWrite(redLED, LOW);
  }


  // 4. houding timer


  if (poorPosture) {

    if (postureStartTime == 0) {
      postureStartTime = millis();
    }

    if (millis() - postureStartTime >= postureDelay) {
      // slechte houding duurt langer dan 3 seconden
      // rode LED
    }

  } else {

    postureStartTime = 0;
  }

  // 5. serial monitor

  // =====================================
// STRUCTURED SERIAL OUTPUT FOR NODE-RED
// =====================================

if (millis() - lastDisplayTime >= 500) {

  lastDisplayTime = millis();

  bool focused = (posture == "GOOD" && phonePresent);

  bool warningActive = (
    distance < 35 &&
    postureStartTime != 0 &&
    millis() - postureStartTime >= postureDelay
  );

  Serial.print(distance, 1);
  Serial.print(",");

  Serial.print(posture);
  Serial.print(",");

  Serial.print(phonePresent ? "aanwezig" : "afwezig");
  Serial.print(",");

  Serial.print(focused ? 1 : 0);
  Serial.print(",");

  Serial.println(warningActive ? 1 : 0);
  }

  delay(10);
}
