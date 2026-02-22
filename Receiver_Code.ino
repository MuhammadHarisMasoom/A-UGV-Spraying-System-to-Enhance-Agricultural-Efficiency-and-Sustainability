#include <SPI.h>
#include <nRF24L01.h>
#include <RF24.h>
#include <Servo.h>


RF24 radio(48,49);   // nRF24L01 (CE, CSN)
const byte address[6] = "00001";

unsigned long lastReceiveTime = 0;
unsigned long currentTime = 0;

// Servo initialization
Servo s1;
Servo s2;

// Max size of this struct is 32 bytes - NRF24L01 buffer limit
struct Data_Package {
  byte j1PotX;
  byte j1PotY;
  byte j2PotX;
  byte j2PotY;
  byte pot1;
  byte tSwitch1;
  byte button1;
  byte button2;
};

Data_Package data; //Create a variable with the above structure


int frontRightMotorPin = 2;
int frontLeftMotorPin = 3;
int backRightMotorPin = 4;
int backLeftMotorPin = 5;

int frontRightMotorDirPin = 22;
int frontLeftMotorDirPin = 23;
int backRightMotorDirPin = 24;
int backLeftMotorDirPin = 25;

int servo1 = 6;
int servo2 = 7;

//int relay = 26;


void setup() {
  Serial.begin(9600);
  radio.begin();
  radio.openReadingPipe(0, address);
  radio.setAutoAck(false);
  radio.setDataRate(RF24_250KBPS);
  radio.setPALevel(RF24_PA_LOW);
  radio.startListening(); //  Set the module as receiver
  resetData();
  pinMode(frontRightMotorPin, OUTPUT);
  pinMode(frontLeftMotorPin, OUTPUT);
  pinMode(backRightMotorPin, OUTPUT);
  pinMode(backLeftMotorPin, OUTPUT);
  
  pinMode(frontLeftMotorDirPin, OUTPUT);
  pinMode(frontRightMotorDirPin, OUTPUT);
  pinMode(backLeftMotorDirPin, OUTPUT);
  pinMode(backRightMotorDirPin, OUTPUT);
  s1.attach(servo1);
  s2.attach(servo2);
//  pinMode(relay,OUTPUT);
  
}
void loop() {
  // Check whether there is data to be received
  if (radio.available()) {
    radio.read(&data, sizeof(Data_Package)); // Read the whole data and store it into the 'data' structure
    lastReceiveTime = millis(); // At this moment we have received the data
  }
  // Check whether we keep receving data, or we have a connection between the two modules
  currentTime = millis();
  if ( currentTime - lastReceiveTime > 1000 ) { // If current time is more then 1 second since we have recived the last data, that means we have lost connection
    resetData(); // If connection is lost, reset the data. It prevents unwanted behavior, for example if a drone has a throttle up and we lose connection, it can keep flying unless we reset the values
  }
  // Print the data in the Serial Monitor

  // Button 1
  Serial.print("Button 1: ");
  Serial.print(data.button1);

//  // Button 2
//  Serial.print("  Button 2: ");
//  Serial.print(data.button2);

  // Toggle Button
  Serial.print("  Toggle Switch: ");
  Serial.print(data.tSwitch1);

  // Left Joystick (J1)
  Serial.print("  J1 X: ");
  Serial.print(data.j1PotX);


  Serial.print("  J1 Y: ");
  Serial.print(data.j1PotY);


//
//  // Right Joystick (J2)
//  Serial.print("  J2 X: ");
//  Serial.print(data.j2PotX);
//
//
//  Serial.print("  J2 Y: ");
//  Serial.print(data.j2PotY);

  // Potentiometer 1
  Serial.print("  Potentiometer: ");
  Serial.println(data.pot1);

  delay(500);

  // spray system
  s1.write(data.j2PotY);
  s2.write(data.j2PotX);
//  digitalWrite(relay, data.tSwitch1);

  // Joy stick Forward Movement
  if ((data.j1PotY) > 135 & (data.j1PotY) < 255){
    forwardMovement();
  }
  // Joy stick Left Movement
  else if ((data.j1PotX) > 0 & (data.j1PotX) < 115){
    leftMovement();
  }
  // Joy stick Right Movement
  else if ((data.j1PotX) > 135 & (data.j1PotX) < 255){
    rightMovement();
  }
  // Joy stick Reverse Movement
  else if ((data.j1PotY) > 0 & (data.j1PotY) < 115 ){
    reverseMovement();
  }
  // Joy stick stop movement
  else if (((data.j1PotX) > 115 & (data.j1PotX) < 135) & ((data.j1PotY) > 115 & (data.j1PotY) < 135)){
    analogWrite(frontRightMotorPin, 0);
    analogWrite(frontLeftMotorPin, 0);
    analogWrite(backRightMotorPin, 0);
    analogWrite(backLeftMotorPin, 0);
    digitalWrite(frontRightMotorDirPin,HIGH);
    digitalWrite(frontLeftMotorDirPin,LOW);
    digitalWrite(backRightMotorDirPin,HIGH);
    digitalWrite(backLeftMotorDirPin,HIGH);
  }
  
//  delay(500);
}

void resetData() {
  // Reset the values when there is no radio connection - Set initial default values
  data.j1PotX = 127;
  data.j1PotY = 127;
  data.j2PotX = 0;
  data.j2PotY = 0;
  data.pot1 = 0;
  data.tSwitch1 = 1;
  data.button1 = 1;
  data.button2 = 1;
}

void forwardMovement(){
  // Forward movement of Robot
  Serial.println("forward");
  analogWrite(frontRightMotorPin, 70);
  analogWrite(frontLeftMotorPin, 70);
  analogWrite(backRightMotorPin, 70);
  analogWrite(backLeftMotorPin, 70);
}
void leftMovement(){
  // Left movement of Robot
  Serial.println("left");
//  digitalWrite(frontRightMotorDirPin,LOW);
//  digitalWrite(frontLeftMotorDirPin,HIGH);
//  digitalWrite(backRightMotorDirPin,LOW);
//  digitalWrite(backLeftMotorDirPin,LOW);
  analogWrite(frontRightMotorPin, 70);
  analogWrite(frontLeftMotorPin, 70);
  analogWrite(backRightMotorPin, 70);
  analogWrite(backLeftMotorPin, 70);
}

void rightMovement(){
  // Left movement of Robot
  Serial.println("right");
//  digitalWrite(frontRightMotorDirPin,LOW);
//  digitalWrite(frontLeftMotorDirPin,HIGH);
//  digitalWrite(backRightMotorDirPin,LOW);
//  digitalWrite(backLeftMotorDirPin,LOW);
  analogWrite(frontRightMotorPin, 70);
  analogWrite(frontLeftMotorPin, 70);
  analogWrite(backRightMotorPin, 70);
  analogWrite(backLeftMotorPin, 70);
}

void reverseMovement(){
  Serial.println("reverse");
  digitalWrite(frontRightMotorDirPin,LOW);
  digitalWrite(frontLeftMotorDirPin,HIGH);
  digitalWrite(backRightMotorDirPin,LOW);
  digitalWrite(backLeftMotorDirPin,LOW);
  analogWrite(frontRightMotorPin, 70);
  analogWrite(frontLeftMotorPin, 70);
  analogWrite(backRightMotorPin, 70);
  analogWrite(backLeftMotorPin, 70);
}
