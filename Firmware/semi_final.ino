const int LDR_PIN = A0;

// Ultrasonic sensor
const int TRIG_PIN = 7;
const int ECHO_PIN = 8;

// Six LEDs
const int leds[] = {3, 5, 6, 9, 10, 11};

const int numberOfLEDs = 6;

// Thresholds
const int lightThreshold = 900;
const int carDistance = 35;

// Medium Brightness
const int mediumLight = 127;

void setup() 
{

  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);

  for (int i = 0; i < numberOfLEDs; i++) {
    pinMode(leds[i], OUTPUT);
  }

  Serial.begin(9600);
}

void loop() {

  // Read LDR
  int lightValue = analogRead(LDR_PIN);

  // Trigger ultrasonic sensor
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);

  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);

  digitalWrite(TRIG_PIN, LOW);

  // Measure echo
  long duration = pulseIn(ECHO_PIN, HIGH,30000);

  // Calculate distance
  float distance = duration * 0.0343 / 2;

  // Display readings
  Serial.print("Light: ");
  Serial.print(lightValue);
  Serial.print(" | Distance: ");
  Serial.println(distance);

  // DAYTIME
  if (lightValue <= lightThreshold) 
  {

    for (int i = 0; i < numberOfLEDs; i++) {
      digitalWrite(leds[i], LOW);
    }

  }

  // NIGHTTIME
  else 
  {

    // Car detected
    if ( distance <= carDistance) 
    {

      for (int i = 0; i <  numberOfLEDs; i++) {
        digitalWrite(leds[i], 1);
      }

      
    }

    // No car detected
    else {

      for (int i = 0; i < numberOfLEDs; i++) {
        analogWrite(leds[i], mediumLight);
      }

  
    }
  }

  delay(250);
}
