// Medication dosing and reminder system (Arduino Due)
// CE 362 Microprocessor Systems and Interfacing, AUM, Fall 2024
// Code as submitted in the project report (docs/report.pdf), section 1.

#include <LiquidCrystal.h>

// buzzer for each patient
int buzzer[5] = {13, 15, 14, 16, 17};
// push button for each patient
int buttonPin[5] = {3, 4, 5, 6, 7};
// push button to remove the patient
int buttonPin6 = 2;
// LED for each patient
int ledPin[5] = {8, 9, 10, 11, 12};
int sensorPin = A1; // potentiometer to read the delay

// LCD
int rs = 17; // register selection 0-> command 1-> information
int en = 20; // enable
int d4 = 21; // data pin
int d5 = 22; // data pin
int d6 = 23; // data pin
int d7 = 24; // data pin
LiquidCrystal lcd(rs, en, d4, d5, d6, d7);

void DosesCount();
void toogel1();

void setup() {
  Serial.begin(9600);
  Serial1.begin(9600); // for serial communication
  lcd.begin(16, 2);    // 16 columns 2 rows
  for (int i = 0; i < 5; i++) { // loop to set up LED + push button + interrupt for push button (for patient) + buzzer
    pinMode(ledPin[i], OUTPUT);
    pinMode(buttonPin[i], INPUT_PULLUP);
    attachInterrupt(digitalPinToInterrupt(buttonPin[i]), DosesCount, FALLING);
    pinMode(buzzer[i], OUTPUT);
    digitalWrite(buzzer[i], LOW);
  }
  pinMode(buttonPin6, INPUT); // push button 6
  attachInterrupt(digitalPinToInterrupt(buttonPin6), toogel1, FALLING); // interrupt for push button remove
}

int patientCount = 0; // to know how many patients
int patientindex = 0; // to know the location for patient

unsigned long dellay[5] = {10000, 10000, 10000, 10000, 10000}; // delay between doses
unsigned long timers[5] = {0, 0, 0, 0, 0};                     // for time
int counter[5] = {0, 0, 0, 0, 0};                              // to know how many doses the patient took
String input[5];                                               // information for patients
bool buzzerState[5] = {false, false, false, false, false};     // buzzer state

void loop() {
  if (Serial1.available()) { // if serial > 0
    if (patientCount < 5) {  // count how many patients
      while (input[patientindex] != "") { // check if we have an empty location
        patientindex = (patientindex + 1) % 5;
      }
      // save information
      input[patientindex] = Serial1.readStringUntil('\n');
      counter[patientindex] = 0;
      timers[patientindex] = millis();               // calculate the time
      dellay[patientindex] = analogRead(A1) * 10;    // read the delay and multiply by 10
      // display the information
      lcd.clear();
      lcd.print("patient : ");
      lcd.print(input[patientindex]);
      lcd.setCursor(0, 1);
      lcd.print(" delay: ");
      lcd.print(dellay[patientindex]);
      delay(3000);
      patientCount++; // add 1 to patient counter
    }
  }

  for (int i = 0; i < 5; i++) { // loop for all patients
    if (counter[i] < 5) {       // check if the patient finished all 5 doses, if not
      if (dellay[i] > 0 && (millis() - timers[i] >= dellay[i])) { // time up
        buzzerState[i] = true;
      }
    }
    // Ring buzzer
    if (buzzerState[i]) {
      digitalWrite(buzzer[i], HIGH);
      lcd.clear();
      lcd.print("Patient: "); // display information
      lcd.print(input[i]);
      lcd.setCursor(0, 1);
      lcd.print("take your medicin!");
    }
    if (counter[i] >= 5 && !buzzerState[i]) { // if patient took dose 5
      for (int fadeValue = 0; fadeValue <= 255; fadeValue += 5) { // LED fade with PWM
        analogWrite(ledPin[i], fadeValue);
        delay(5);
      }
      for (int fadeValue = 255; fadeValue >= 0; fadeValue -= 5) {
        analogWrite(ledPin[i], fadeValue);
        delay(5);
      }
      lcd.clear();
      lcd.print(input[i]);
      lcd.setCursor(0, 1);
      lcd.print("DONE");
      Serial.println(input[i]);
      Serial.println(" : DONE");
      delay(5);
      patientindex = i; // to know the location of patient
    }
  }
}

void DosesCount() { // interrupt
  for (int i = 0; i < 5; i++) { // loop for all patients
    if ((digitalRead(buttonPin[i]) == HIGH) && (buzzerState[i])) { // if push button high and buzzer on
      digitalWrite(buzzer[i], LOW); // turn off the buzzer
      buzzerState[i] = false;       // update the buzzer state
      lcd.clear();
      counter[i]++;                 // add one to counter
      timers[i] = millis();         // save the time
    }
  }
}

void toogel1() { // interrupt for push button 6
  if (patientindex >= 0 && patientindex < 5) { // check the value is within range
    digitalWrite(ledPin[patientindex], LOW);  // turn off the LED
    dellay[patientindex] = 0;                 // remove the information
    counter[patientindex] = 0;
    input[patientindex] = "";
    patientCount--;
  }
}
