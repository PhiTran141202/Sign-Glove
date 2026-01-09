#include "Wire.h"
#include "SoftwareSerial.h"
#include "DFRobotDFPlayerMini.h"

static const uint8_t PIN_MP3_TX = 9;
static const uint8_t PIN_MP3_RX = 10;
SoftwareSerial softwareSerial(PIN_MP3_RX, PIN_MP3_TX);
DFRobotDFPlayerMini player;

#define num_letters 5
#define num_sensors 5
struct LetterData {
  char letter;
  int sensorValues[num_sensors][2];  // Threshold ranges
};

int Audio_order[num_letters] = {1, 2, 3, 4, 5};

LetterData letters[num_letters] = {
  {'A', {{0, 100}, {100, 1023}, {100, 1023}, {100, 1023}, {100, 1023}}},
  {'B', {{100, 1023}, {0, 100}, {100, 1023}, {100, 1023}, {100, 1023}}},
  {'C', {{100, 1023}, {100, 1023}, {0, 100}, {100, 1023}, {100, 1023}}},
  {'D', {{100, 1023}, {100, 1023}, {100, 1023}, {0, 100}, {100, 1023}}},
  {'E', {{100, 1023}, {100, 1023}, {100, 1023}, {100, 1023}, {0, 100}}}
  };

void setup() {
  // put your setup code here, to run once:
  
Serial.begin(9600);
softwareSerial.begin(9600);
if (player.begin(softwareSerial)){
  Serial.println("OK");
  player.volume(30);
  player.play(1);
} else {
Serial.println("Connecting to DFplayer Mini failed");
  }

}

void loop() {
  // put your main code here, to run repeatedly:


int sensorReadings[num_sensors];
int sensorReadings5;

  // Read sensor values from analog pins A0-A3
  for (int i = 0; i < 4; i++) {
    sensorReadings[i] = analogRead(A0 + i);
    sensorReadings5 = analogRead(A7);
    
    Serial.print("Finger ");
    Serial.print(i + 1);
    Serial.print(": ");
    Serial.println(sensorReadings[i]);
  }
    Serial.print("Finger 5");
    Serial.print(": ");
    Serial.println(sensorReadings5);
  

  // Flag to indicate any letter match (moved outside the loop)
  bool anyLetterMatched = false;

  // Identify the letter based on sensor readings
  for (int i = 0; i < num_letters; i++) {
    bool allWithinRange = true;
    for (int j = 0; j < 4; j++) {
      if (sensorReadings[j] < letters[i].sensorValues[j][0] || sensorReadings[j] > letters[i].sensorValues[j][1]
       && sensorReadings5 < letters[5].sensorValues[5][0] || sensorReadings5 > letters[5].sensorValues[5][1]) {
        allWithinRange = false;
        break;
      }
    }

    if (allWithinRange) {
      Serial.print("Detected letter: ");
      Serial.println(letters[i].letter);
      player.play(Audio_order[i]);
      anyLetterMatched = true;
      break;  
    }
 // no letter matches (sensor readings not in range)
  if (!anyLetterMatched) {
    Serial.println("No letter detected.");
    player.play(6);
  }

  delay(2000);
  

  }
}
  
