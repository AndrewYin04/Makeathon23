#include <Servo.h>

/************************************************/
Servo myservo;//create servo object to control a servo
/************************************************/


//current TODO:
// 1. change so that the door will keep open when a person stands there (probs write a function that finds distance?)
// 2. implement light flashing better 
 
int trigPin1 = 10;    // Trigger
int echoPin1 = 11;    // Echo

int trigPin2 = 12;
int echoPin2 = 13;

int servoPin = 9;

int ledPin = 6;
int buzzerPin = 5;


long duration1, cm1;
long duration2, cm2;

double inches1, inches2;

unsigned long startTime;

int value = 255 / 5 * 2.2;

int turnTimeInterval = 4000;
int closedAngle = 90;
int currentAngle = closedAngle;
int open1 = 30;
int open2 = 150;

// tells the light and buzzer to run
void trigger() {
  for (int i = 0; i < 2; i++) {
      analogWrite(ledPin, value);
      tone(buzzerPin,1200);
      delay(500);
      noTone(buzzerPin);
      analogWrite(ledPin, 0);
      delay(500);
    }
}

// asks the ultrasonic sensor to send a pulse and calculate the return time
// returns: duration of sound travel
int readSensor(int sensor) {
  int echo, trig;
  switch (sensor) {
    case 1: 
      echo = echoPin1;
      trig = trigPin1;
      break;
    case 2: 
      echo = echoPin2;
      trig = trigPin2;
      break;
    default:
      return 0;
  }

  digitalWrite(trig, LOW);
  delayMicroseconds(5);
  digitalWrite(trig, HIGH);
  delayMicroseconds(10);
  digitalWrite(trig, LOW);

  pinMode(echo, INPUT);
  int duration = pulseIn(echo, HIGH);
  return duration;
}

// input 1: the interval that the servo should finish turning to the desired angle
// input 2: the angle that the door should turn to by the end of the execution of the method
void turnServo(int interval, int targetAngle) {
  startTime = millis();
  bool state = true;
  float x = (targetAngle - currentAngle); 
  if (0 > targetAngle - currentAngle) {
    x = -x;
  }
  
  float waitTime = (float) interval/ (float) x;
  int changeAngle;

  if (targetAngle > currentAngle) {
    changeAngle = 1;
  }
  else {
    changeAngle = -1;
  }
  
  for (int i = currentAngle; currentAngle != targetAngle; i = currentAngle + changeAngle) {

    if (millis() - 500 > startTime && state) {
      startTime = millis();
      state = false;
      analogWrite(ledPin, value);
      tone(buzzerPin, 1200);
    } else if (millis() - 500 > startTime && !state) {
      startTime = millis();
      state = true;
      analogWrite(ledPin, 0);
      noTone(buzzerPin);
    }

    currentAngle = currentAngle + changeAngle;
    myservo.write(currentAngle);
    delay(waitTime);
  }
  analogWrite(ledPin, 0);
  noTone(buzzerPin);
}

void setup() {
  //Serial Port begin
  Serial.begin (9600);
  //Define inputs and outputs
  pinMode(trigPin1, OUTPUT);
  pinMode(echoPin1, INPUT);
  pinMode(trigPin2, OUTPUT);
  pinMode(echoPin2, INPUT);
  pinMode(servoPin, OUTPUT);
  pinMode(buzzerPin, OUTPUT);
  pinMode(buzzerPin, OUTPUT);
  myservo.attach(servoPin);//attachs the servo on pin 9 to servo object
  myservo.write(closedAngle);//back to 0 degrees 
  delay(1000);//wait for a second
}

void loop() {
  duration1 = readSensor(1);
  duration2 = readSensor(2);
 
  // Convert the time into a distance
  cm1 = (duration1/2) / 29.1;     // Divide by 29.1 or multiply by 0.0343
  inches1 = (duration1/2) / 74;   // Divide by 74 or multiply by 0.0135
  cm2 = (duration2/2) / 29.1;     // Divide by 29.1 or multiply by 0.0343
  inches2 = (duration2/2) / 74; 
  
  Serial.print(inches1);
  Serial.print("in1, ");
  Serial.print(cm1);
  Serial.print("cm1");
  Serial.println();
  Serial.print(inches2);
  Serial.print("in2, ");
  Serial.print(cm2);
  Serial.print("cm2");
  Serial.println();
  delay(250); 
  
  if(inches1 < 10.44) 
    {
      // turns to the side without the boards
      trigger();
      turnServo(turnTimeInterval, open2);
      delay(3000);
      // delay(250);
      // // for(i = 0, i <= 10, i++) {
      // // }
      // myservo.write(80);
      // delay(250);
      // myservo.write(70);
      // delay(250);
      // myservo.write(60);
      // delay(250);
      // myservo.write(50);
      // delay(250);
      // myservo.write(40);
      // delay(250);
      // myservo.write(30);
      // delay(250);
      // myservo.write(20);
      // delay(250);
      // myservo.write(10);
      // delay(250);
      // myservo.write(0);
      // trigger();
    }
    else {
      //trigger();
      turnServo(turnTimeInterval, closedAngle);
      // myservo.write(90);
    }

  if (inches1 >= 10.44) {
      //trigger();
      turnServo(turnTimeInterval, closedAngle);
      // myservo.write(90);
    }

 if(inches2 < 10.44) 
    {
      // turns to the side with the boards 
      trigger();
      turnServo(turnTimeInterval, open1);
      delay(3000);
      // trigger();
      // delay(100);
      // myservo.write(120);
      // delay(500);
      // myservo.write(150);
      // delay(500);
      // myservo.write(180);
      // trigger();
      
    }
    else {
      //trigger();
      turnServo(turnTimeInterval, closedAngle);
    }
  if (inches2 > 10.44) {
      //trigger();
      turnServo(turnTimeInterval, closedAngle);
    }
}