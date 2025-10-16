#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <ESP32Servo.h>

Servo myServo;
Servo myServo1;
const int trigPin = 5;
const int echoPin = 18;
const int trigPin2 = 25;
const int echoPin2 = 26;
long cntint=0;
long cnties=0;
//define sound speed in cm/uS
#define SOUND_SPEED 0.034

float counter = 3; 
long duration;
float distance;
long duration2;
float distance2;

// Set the LCD address to 0x27 for a 16 chars and 2 line display
LiquidCrystal_I2C lcd(0x27, 16, 2);

void setup() {
  int ServoP=19;
  int ServoP1=17;
  myServo.attach(ServoP);
  myServo1.attach(ServoP1);
  myServo.write(170);
  myServo1.write(10);
  Serial.begin(115200); // Starts the serial communication
  pinMode(trigPin, OUTPUT); // Sets the trigPin as an Output
  pinMode(echoPin, INPUT);
  pinMode(trigPin2, OUTPUT); // Sets the trigPin as an Output
  pinMode(echoPin2, INPUT); // Sets the echoPin as an Input
  
  // Initialize the LCD
  lcd.init();
  // Turn on the backlight
  lcd.backlight();
  
  lcd.setCursor(0, 0);

}

void loop() {
  // Clears the trigPin
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  // Sets the trigPin on HIGH state for 10 micro seconds
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);
  duration = pulseIn(echoPin, HIGH);

  digitalWrite(trigPin2, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin2, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin2, LOW);
  duration2 = pulseIn(echoPin2, HIGH);

  // Calculate the distance
  distance = duration * SOUND_SPEED/2;
  distance2 = duration2 * SOUND_SPEED/2;
  
  // Print the distance in the Serial Monitor
  Serial.print("Distance (cm): ");
  Serial.println(distance);
  Serial.println(distance2);
//intrare
  if(distance<=10 && distance2>10) {
    
     if(counter != 0) {
      myServo.write(90); 
      delay(5000);
      if(cntint == 0) {
        counter--;
        cntint = 1;
      }
    }
    
  }
  
  if(distance>10 && distance2>10) {
    if(cntint == 1) cntint = 0;
    if(cnties == 1) cnties = 0;
    myServo.write(170);
    myServo1.write(10);
  }

  if(distance2<=10 && distance>10) {
    if(counter < 3) {
      myServo1.write(100);
      delay(5000);
      if(cnties == 0) {
        counter++;
        cnties = 1;
      }
    }
  }
  
  // Print the counter value on LCD
  
  if(counter==0)  
  {lcd.init();
    lcd.setCursor(0, 0);

  lcd.print("Niciun loc ramas");}
  else {
    lcd.init();
    lcd.setCursor(0,0);
    lcd.print("Locuri ramase:");
  lcd.print(counter);}
  
  Serial.println(counter);
  delay(3000);
}
