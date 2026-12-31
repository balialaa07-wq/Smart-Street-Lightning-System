
#include <avr/interrupt.h>

// SMART STREET LIGHTING SYSTEM
// 8 LEDs + LDR + Ultrasonic Sensor

const int LDR_PIN = A0;
const int TRIG_PIN = 7;
const int ECHO_PIN = 8;

const int leds[] = {3, 5, 6, 9, 10, 11};
const int numberOfLEDs = 6;

const int lightThreshold = 900;
const int carDistance = 20;
const int mediumLight = 127;

// LEDs 7 & 8 : Software PWM on pins 12 & 13 
volatile byte led7Duty = 0;
volatile byte led8Duty = 0;

ISR(TIMER1_OVF_vect)
{
  static byte phase = 0;
  phase = (phase + 1) & 7;
 
 //PINs 12 & 13 :
  if (phase < led7Duty)
  {
    PORTB |= (1 << PORTB4);
    PORTB |= (1 << PORTB5);
  }
  else 
  {
    PORTB &= ~(1 << PORTB4);
    PORTB &= ~(1 << PORTB5);
  }
}

void setup()
{
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  pinMode(12, OUTPUT);
  pinMode(13, OUTPUT);

  for (int i = 0; i < numberOfLEDs; i++)
  {
    pinMode(leds[i], OUTPUT);
  }

  TIMSK1 |= (1 << TOIE1);

  Serial.begin(9600);
}

void loop()
{
  int lightValue = analogRead(LDR_PIN);

  // Ultrasonic measurement
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  long duration = pulseIn(ECHO_PIN, HIGH, 30000);
  float distance = duration * 0.0343 / 2;

  Serial.print("Light: ");
  Serial.print(lightValue);
  Serial.print(" | Distance: ");
  Serial.println(distance);

  // DAYTIME
  if (lightValue <= lightThreshold)
  {
    for (int i = 0; i < numberOfLEDs; i++)
    {
      digitalWrite(leds[i], LOW);
    }

    led7Duty = 0;
    led8Duty = 0;
  }

  // NIGHTTIME
  else
  {
    // CAR DETECTED
    if ( distance <= carDistance)
    {
      for (int i = 0; i < numberOfLEDs; i++)
      {
        digitalWrite(leds[i], HIGH);
      }

      led7Duty = 8;
      led8Duty = 8;
    }

    // NO CAR DETECTED
    else
    {
      for (int i = 0; i < numberOfLEDs; i++)
      {
        analogWrite(leds[i], mediumLight);
      }

      led7Duty = 4;
      led8Duty = 4;
    }
  }

  delay(250);
}


