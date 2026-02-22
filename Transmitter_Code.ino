#include <SPI.h>
#include <nRF24L01.h>
#include <RF24.h>
#include <Wire.h>

// define digital buttons
#define b1 2
#define b2 3
#define t1 4

RF24 radio (5,6);
const byte address[6] = "00001"; // Address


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

void setup(){
  Serial.begin(9600);

    // Define the radio communication
  radio.begin();
  radio.openWritingPipe(address);
  radio.setAutoAck(false);
  radio.setDataRate(RF24_250KBPS);
  radio.setPALevel(RF24_PA_LOW);
  
  // Activate the Arduino internal pull-up resistors
  pinMode(t1, INPUT_PULLUP);
  pinMode(b1, INPUT_PULLUP);
  pinMode(b2, INPUT_PULLUP);

  // Set initial default values
  data.j1PotX = 127;
  data.j1PotY = 127;
  data.j2PotX = 127;
  data.j2PotY = 127;
  data.pot1 = 1;
  data.tSwitch1 = 1;
  data.button1 = 1;
  data.button2 = 1;

}

void loop() {
  // Read all analog inputs and map them to one Byte value
  data.j1PotX = map(analogRead(A1), 0, 1023, 0, 255);
  data.j1PotY = map(analogRead(A0), 1023, 0, 0, 255); // changed from 0,1023 to 1023,0 according to circuit
  data.j2PotX = map(analogRead(A2), 0, 1023, 0, 255);
  data.j2PotY = map(analogRead(A3), 1023, 0, 0, 255); // changed from 0,1023 to 1023,0 according to circuit
  data.pot1 = map(analogRead(A7), 0, 1023, 0, 255);
  // Read all digital inputs
  data.tSwitch1 = digitalRead(t1);
  data.button1 = digitalRead(b1);
  data.button2 = digitalRead(b2);
  Serial.println(data.button1);


  // Send the whole data from the structure to the receiver
  radio.write(&data, sizeof(Data_Package));
}
