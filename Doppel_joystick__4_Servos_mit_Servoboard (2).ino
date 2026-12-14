#include <Wire.h>
#include <Adafruit_PWMServoDriver.h>
#include <Servo.h> 

 int posX1 = 325; //325 Natürliche Position X der 1. beiden Servos
 int posY1 = 325; //325 Natürliche Position Y der 1. beiden Servos
 
 int posX2 = 325; //325 Natürliche Position X der 2. beiden Servos
 int posY2 = 325; //325 Natürliche Position Y der 2. beiden Servos
 
 int VRx1 = A0; // X-Achse1
 int VRy1 = A1; // Y-Achse1
 int VRx2 = A2; // X-Achse2
 int VRy2 = A3; // Y-Achse2

 int richtungsServoPin = 0;
 int vorneHintenServoPin= 4;
 int hochRunterServoPin = 9;
 int greiferServoPin = 12;
 
 int servoPWMMax = 550;//550 normal; 480 für Richtungsservo
int servoPWMMin = 100;//100 normal; 150 für richtungsservo

int servoPWMMaxServo1 = 550;//480
int servoPWMMinServo1 = 100;//150

int servoPWMMaxServo2 = 480;
int servoPWMMinServo2 = 215;//350 bei 90 Grad

int servoPWMMaxServo3 = 490;
int servoPWMMinServo3 = 200;//bei 90 Grad

int servoPWMMaxServo4 = 510;
int servoPWMMinServo4 = 370;

int servoBufferMin = 200;
int servoBufferMax = 450;

int aenderungsratePWM = 10;
int aenderungsratePWMGreifer = 5;
Adafruit_PWMServoDriver servoboard = Adafruit_PWMServoDriver();

void setup() {
  Serial.begin(9600);
  
  servoboard.begin();
  servoboard.setPWMFreq(50); 

}

void loop() {
//put your main code here, to run repeatedly:
//1. beiden Servos
  int ValX1 = analogRead(VRx1); //1-1023 AUslesen vom X Wert des Joystick
  int ValY1 = analogRead(VRy1);
  
  int DrehungX1 = map(ValX1, 0, 1023, servoPWMMin, servoPWMMax);
  int DrehungY1 = map(ValY1, 0, 1023, servoPWMMin, servoPWMMax);
  /*Serial.println(DrehungY1);
  Serial.println(DrehungX1);*/

//2. beiden Servos
  int ValX2 = analogRead(VRx2); //1-1023 AUslesen vom X Wert des Joystick
  int ValY2 = analogRead(VRy2);
  
  int DrehungX2 = map(ValX2, 0, 1023, servoPWMMin, servoPWMMax);
  int DrehungY2 = map(ValY2, 0, 1023, servoPWMMin, servoPWMMax);
  //Serial.println(DrehungY2);
  //Serial.println(DrehungX2);

//Serial.println(posX1);
delay(20);  
  //1. beiden Servos-----------------------------------------------------
  //Servo1
if(/*DrehungX1 <= servoPWMMaxServo1 and*/ DrehungX1 >= servoBufferMax){ //X-Achse des 1. Joysticks
  posX1 = posX1+aenderungsratePWM;//Änderungsrate1+
  posX1 = constrain(posX1, servoPWMMinServo1, servoPWMMaxServo1);
  
  servoboard.setPWM(richtungsServoPin,0,posX1);
  
    delay(70);
    //Serial.println(posX1);
  //Serial.println("DrehungX" + pos);
}
else if(/*DrehungX1 >= servoPWMMinServo1 and */DrehungX1 <= servoBufferMin){
  posX1 = posX1-aenderungsratePWM;//Änderungsrate1-
  posX1 = constrain(posX1, servoPWMMinServo1, servoPWMMaxServo1);

  servoboard.setPWM(richtungsServoPin,0,posX1);
  
  delay(70);
  //Serial.println(posY1);
  //Serial.println("DrehungX" + pos);
}
//Servo2
if(/*DrehungY1 <= servoPWMMaxServo2 and */DrehungY1 >= servoBufferMax){//Y-Achse des 1. Joysticks
  posY1 = posY1+aenderungsratePWM;//Änderungsrate2+
  posY1 = constrain(posY1, servoPWMMinServo2, servoPWMMaxServo2);

  servoboard.setPWM(vorneHintenServoPin,0,posY1);//wenn posY1>... dann Servo3 auch bewegen
delay(70);
    Serial.print("Servo2: ");
  Serial.println(posY1);
  
}
    
else if(/*DrehungY1 >= servoPWMMin and */DrehungY1 <= servoBufferMin){
  posY1 = posY1-aenderungsratePWM;//Änderungsrate2-
  posY1 = constrain(posY1, servoPWMMinServo2, servoPWMMaxServo2);

  servoboard.setPWM(vorneHintenServoPin,0,posY1);//wenn posY1 =>... dann muss Servo3 mindestens ... sein
  Serial.print("Servo2: ");
  Serial.println(posY1);
  
    delay(70);
}
Serial.println(posY1);
//2. beiden Servos-------------------------------------------------------
//Servo3
if(/*DrehungX2 <= servoPWMMax and */DrehungX2 >= servoBufferMax){//X-Achse des 2. Joysticks
  posX2 = posX2+aenderungsratePWM;//Änderungsrate3+
  posX2 = constrain(posX2, servoPWMMinServo3, servoPWMMaxServo3);

  servoboard.setPWM(hochRunterServoPin,0,posX2);//Servo2 muss ... mehr haben, als Servo3
  
 Serial.print("Servo3: ");
  Serial.println(posX2);
   
 
    delay(70);
    
}
else if(/*DrehungX2 >= servoPWMMin and */DrehungX2 <= servoBufferMin ){
  posX2 = posX2-aenderungsratePWM;//Änderungsrate3-
  posX2 = constrain(posX2, servoPWMMinServo3, servoPWMMaxServo3);

  servoboard.setPWM(hochRunterServoPin,0,posX2);//wenn Servo2 > dann Servo2 auch bewegen(zurück)
 Serial.print("Servo3: ");
  Serial.println(posX2);
    delay(70);
}
//Servo4
if(/*DrehungY2 <= servoPWMMax and */DrehungY2 >= servoBufferMax){//Y-Achse des 2. Joysticks
  posY2 = posY2+aenderungsratePWMGreifer;//Änderungsrate4+
  posY2 = constrain(posY2, servoPWMMinServo4, servoPWMMaxServo4);
  
  servoboard.setPWM(greiferServoPin,0,posY2);
  
    delay(90);
  //Serial.println(posY2);
}
else if(/*DrehungY2 >= servoPWMMin adn */DrehungY2 <= servoBufferMin){
  posY2 = posY2-aenderungsratePWMGreifer;//Änderungsrate4-
  posY2 = constrain(posY2, servoPWMMinServo4, servoPWMMaxServo4);

  servoboard.setPWM(greiferServoPin,0,posY2);
  
    delay(90);
    //Serial.println(posY2);
}
}
