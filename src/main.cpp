#define DEBUG         0

#define FPS          25
#define MASTER_INPUT 26

#include <Arduino.h>
#include "SparkFunDMX.h"

SparkFunDMX dmx;

void writeDMX(uint8_t value){
  for (int i=1; i<=512; i++){ dmx.write(i, 0); }
  dmx.write(1, value);
  dmx.write(2, 14);
}

void readMasterInput(){
  static bool lastState;
  bool currentState = digitalRead(MASTER_INPUT);
  if (currentState != lastState){
    if (currentState == LOW){
      if (DEBUG) { Serial.println("Master input LOW"); }
      writeDMX(255);
    } else {
      if (DEBUG) { Serial.println("Master input HIGH"); }
      writeDMX(0);
    }
    lastState = currentState;
  }
  
}

void dmxUpdate(){
  static unsigned long lastMillis;
  if (millis() - lastMillis > FPS){
    dmx.update();
    lastMillis = millis();
  }
}

void readSerial(){
  while(Serial.available()){
    char inChar = (char)Serial.read();
    if (DEBUG) { Serial.println("incoming: " + String(inChar)); }
    if (inChar == 'a'){
      writeDMX(255);
      if (DEBUG) { Serial.println("Set channel 1 to 255 and channel 2 to 14"); }
    } else if (inChar == 'b'){
      writeDMX(0);
      if (DEBUG) { Serial.println("Set channel 1 to 0 and channel 2 to 14"); }
    } 
  }
}

void setup() {
  Serial.begin(115200);
  pinMode(MASTER_INPUT, INPUT_PULLUP);
  dmx.initWrite(512); // Initialize DMX with 512 channel
}

void loop() {
  readSerial();
  readMasterInput();
  dmxUpdate();
}

