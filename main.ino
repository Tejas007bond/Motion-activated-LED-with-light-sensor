#define LDR_PIN A0
#define PIR_PIN 2
#define LED_PIN 5
#define LDR_THRESHOLD 200
#define DIM_LIGHT 80
#define FULL_LIGHT 255
#define NO_LIGHT 0

#define MOTION_HOLD_TIME 5000

bool pirCalibrated = false;
unsigned long startTime = 0;
#define PIR_WARMUP_MS 60000
unsigned long lastMotionTime = 0;

void setup() {
  pinMode(PIR_PIN, INPUT);      
  pinMode(LED_PIN, OUTPUT);
  Serial.begin(9600); 

  Serial.println("Waiting for PIR to calibrate...");
  startTime = millis();
  while (millis() - startTime < PIR_WARMUP_MS) {
    digitalWrite(LED_PIN, HIGH);
    delay(500);
    digitalWrite(LED_PIN, LOW);
    delay(500);
    Serial.print("PIR during warmup: ");
    Serial.println(digitalRead(PIR_PIN));
  }
  Serial.println("PIR ready!");           
}

void loop() {
  int ldrValue = analogRead(LDR_PIN);
  int pirState = digitalRead(PIR_PIN);

  Serial.print("LDR: "); Serial.print(ldrValue);
  Serial.print(" | PIR: "); Serial.println(pirState);

  if (ldrValue > LDR_THRESHOLD) {
    analogWrite(LED_PIN, NO_LIGHT);
  } else {
    if (pirState == HIGH) {
      lastMotionTime = millis();  
      analogWrite(LED_PIN, FULL_LIGHT);
    } 
    else if (millis() - lastMotionTime < MOTION_HOLD_TIME) {
      analogWrite(LED_PIN, FULL_LIGHT);
    }
    else {
      analogWrite(LED_PIN, DIM_LIGHT);
    }
  }

  delay(100); 
}