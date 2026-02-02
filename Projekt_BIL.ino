
#include <Servo.h>

const int trigPin = 13;
const int echoPin = 12;

const int leftMotorForward = 6;

const int rightMotorForward = 3;


Servo myservo;



const int STOP_DISTANCE = 50;  // Om hindret är mindre än 50 cm bak stannar bilen


void stopMotors() {  // Bilen stannar
  digitalWrite(leftMotorForward, LOW);
  digitalWrite(rightMotorForward, LOW);
}

void goForward() {  // Bilen åker rakt
  digitalWrite(leftMotorForward, HIGH);
  digitalWrite(rightMotorForward, HIGH);
}

void pivotLeft() {  //  Bilen svänger vänster
  Serial.println("Vänster");


  digitalWrite(leftMotorForward, LOW);
  digitalWrite(rightMotorForward, HIGH);
  delay(2000);
  stopMotors();
  delay(150);


  digitalWrite(rightMotorForward, HIGH);
  delay(500);
  stopMotors();
  delay(150);


  digitalWrite(rightMotorForward, HIGH);
  delay(500);
  stopMotors();
  delay(150);
}

void pivotRight() {    // Bilen svänger höger
  Serial.println("Höger");


  digitalWrite(rightMotorForward, LOW);
  digitalWrite(leftMotorForward, HIGH);
  delay(2000);
  stopMotors();
  delay(150);


  digitalWrite(leftMotorForward, HIGH);
  delay(500);
  stopMotors();
  delay(150);


  digitalWrite(leftMotorForward, HIGH);
  delay(500);
  stopMotors();
  delay(150);
}

int getDistance() {  // Funktion för att mäta avstånd med ultrasonic sensor
  digitalWrite(trigPin, LOW);
  delayMicroseconds(3);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(11);
  digitalWrite(trigPin, LOW);

  long d = pulseIn(echoPin, HIGH, 30000);
  if (d == 0) return 400;
  return d * 0.0343 / 2;  // tid till centimeter
}


void setup() {
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);

  Serial.begin(9600);

  pinMode(leftMotorForward, OUTPUT);
  pinMode(rightMotorForward, OUTPUT);
  
  // Startar servot
  myservo.write(105);
  myservo.attach(9);
  // Bilen stannar 1 sek vid start
  stopMotors();
  delay(1000);

  Serial.println("start");
}

void loop() {
  int front = getDistance();  // Mät avstånd

  if (front > STOP_DISTANCE) {  //Om vägen är fri kör bilen rakt
    goForward();
    Serial.println("framåt");
    return;   // Börjar om loopen
  }

  stopMotors();  // Stannar om hinder har upptäckts
  Serial.println("stanna");
  delay(1000);
  // Kolla vänster
  myservo.write(180);
  delay(600);
  int left = getDistance();
  // Kolla höger
  myservo.write(20);
  delay(600);
  int right = getDistance();
  // Tittar framåt
  myservo.write(105);
  delay(500);

  // Vart ska den svänga?

  // Om vänster har mer utrymme + 10cm i marginal = Svänger vänster
  if (left > right + 10) {
    pivotLeft();
    Serial.println("vänster");
    delay(800);
    goForward();
    Serial.println("rakt");
  } else if (right > left + 10) {  // Om inte svänger den höger + 10cm i marginal
    pivotRight();
    Serial.println("höger");
    delay(800);
    goForward();
    Serial.println("rakt");

  } else {   // Om det är lika svänger den höger ändå
    pivotRight();
    Serial.println("höger");
    delay(800);
    goForward();
    Serial.println("rakt");
  }
