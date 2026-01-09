#include "SoftwareSerial.h"
#include "DFRobotDFPlayerMini.h"


DFRobotDFPlayerMini dfplayer;
void printDetail(uint8_t type, int value);
SoftwareSerial mySoftwareSerial(9,10);
#define num_letters 5
#define num_sensors 5

struct LetterData {
  char letter;
  int sensorValues[num_sensors][2];  // Threshold ranges
};

int Audio_order[num_letters] = {1, 2, 3, 4, 5};

LetterData letters[num_letters] = {
  {'A', {{0, 1000}, {1000, 1023}, {1000, 1023}, {1000, 1023}, {1000, 1023}}},
  {'B', {{1000, 1023}, {0, 1000}, {1000, 1023}, {1000, 1023}, {1000, 1023}}},
  {'C', {{1000, 1023}, {1000, 1023}, {0, 1000}, {1000, 1023}, {1000, 1023}}},
  {'D', {{1000, 1023}, {1000, 1023}, {1000, 1023}, {0, 1000}, {1000, 1023}}},
  {'E', {{1000, 1023}, {1000, 1023}, {1000, 1023}, {1000, 1023}, {0, 1000}}}
}; 


void setup() {
  Serial.begin(9600);
  mySoftwareSerial.begin(9600);
  Serial.println();
  Serial.println(F("Initializing DFPlayer..."));

  if (!dfplayer.begin(mySoftwareSerial)) {
    Serial.println(F("Unable to begin:"));
    Serial.println(F("1. Please recheck the connection!"));
    Serial.println(F("2. Please insert the SD card!"));
    while (true);
  }

  Serial.println(F("DFPlayer Mini online."));
  dfplayer.volume(30);
}

void loop() {
  int sensorReadings[num_sensors];

  // Read sensor values from analog pins A0-A4
  for (int i = 0; i < num_sensors; i++) {
    sensorReadings[i] = analogRead(A0 + i);
    Serial.print("Finger ");
    Serial.print(i + 1);
    Serial.print(": ");
    Serial.println(sensorReadings[i]);
  }

  // Flag to indicate any letter match (moved outside the loop)
  bool anyLetterMatched = false;

  // Identify the letter based on sensor readings
  for (int i = 0; i < num_letters; i++) {
    bool allWithinRange = true;
    for (int j = 0; j < num_sensors; j++) {
      if (sensorReadings[j] < letters[i].sensorValues[j][0] || sensorReadings[j] > letters[i].sensorValues[j][1]) {
        allWithinRange = false;
        break;
      }
    }

    if (allWithinRange) {
      Serial.print("Detected letter: ");
      Serial.println(letters[i].letter);
      dfplayer.play(Audio_order[i]);
      anyLetterMatched = true;
      break;  
    }
  }

  // no letter matches (sensor readings not in range)
  if (!anyLetterMatched) {
    Serial.println("No letter detected.");
    dfplayer.play(6);
  }

  delay(2000);
}
