#include <EZButton.h>
#include <TM1637.h>
#include <Arduino.h>

#define PULSE_WIDTH 2
#define DEFAULT_n_s1 10
#define DEFAULT_t_s1 500
#define DEFAULT_t_s2 350

#define CLK 5
#define DIO 6
#define PULSE 13

#define B1 0
#define B2 1
#define B3 2
#define B4 3

#define B1_PIN 2
#define B2_PIN 3
#define B3_PIN 4
#define B4_PIN 12

TM1637 tm1637(CLK, DIO);

void ReadButtons(bool *states, int num) {
  //Read all button states however you want
  states[B1] = !digitalRead(B1_PIN);
  states[B2] = !digitalRead(B2_PIN);
  states[B3] = !digitalRead(B3_PIN);
  states[B3] = !digitalRead(B3_PIN);
  states[B4] = !digitalRead(B4_PIN);
}
//config for 3 buttons
//Read button states from the 'ReadButtons' function
//HoldThreshold: 500ms
//HoldInterval: 300ms
//DebounceTime: 15ms
EZButton _ezb(4, ReadButtons, 500, 300, 15);

int n_s1 = DEFAULT_n_s1;
int t_s1 = DEFAULT_t_s1;
int t_s2 = DEFAULT_t_s2;

int mode = 0;
int mode_prev = 0;

int start = false;

void setup() {
  // put your setup code here, to run once:
  Serial.begin(9600);

  tm1637.init();
  tm1637.set(BRIGHT_TYPICAL);

  pinMode(B1_PIN, INPUT_PULLUP);
  pinMode(B2_PIN, INPUT_PULLUP);
  pinMode(B3_PIN, INPUT_PULLUP);
  pinMode(B4_PIN, INPUT_PULLUP);
  pinMode(PULSE, OUTPUT);

  _ezb.Subscribe(B1, b1Pressed, RELEASED);
  _ezb.Subscribe(B1, b1HR, HOLD);
  _ezb.Subscribe(B2, b2Pressed, RELEASED);
  _ezb.Subscribe(B2, b2HR, HOLD);
  _ezb.Subscribe(B3, b3Pressed, RELEASED);
  _ezb.Subscribe(B3, b3HR, HOLD);
  _ezb.Subscribe(B4, b4Pressed, RELEASED);
}

void loop() {
  _ezb.Loop(); 
  switch (mode) {
    case 1:
      if (mode_prev != mode) {
        tm1637.displayStr((char *)"n_s1");
        delay(2000);
        mode_prev = mode;
      }
      tm1637.displayNum(n_s1);
      break;
    case 2:
      if (mode_prev != mode) {
        tm1637.displayStr((char *)"t_s1");
        delay(2000);
        mode_prev = mode;
      }
      tm1637.displayNum(t_s1);
      break;
    case 3:
      if (mode_prev != mode) {
        tm1637.displayStr((char *)"t_s2");
        delay(2000);
        mode_prev = mode;
      }
      tm1637.displayNum(t_s2);
      break;
    default:
      tm1637.displayStr((char *)"rdy");
      break;
  }
  if (start) {
    Serial.println("S1");
    pulse();
    for (int i = 0; i < n_s1 - 1; i++) {
      delay(t_s1);
      pulse();
    }
    delay(t_s2);
    Serial.println("S2");
    pulse();
    start = false;
  }
}

void pulse() {
  Serial.println("Pulse");
  digitalWrite(PULSE, HIGH);
  delay(PULSE_WIDTH);
  digitalWrite(PULSE, LOW);
}

void b1HR() {
  mode = 1;
}

void b2HR() {
  mode = 2;
}

void b3HR() {
  mode = 3;
}

void b1Pressed() {
  switch (mode) {
    case 1:
      if(n_s1 > 1) {
        n_s1--;
      }
      break;

    case 2:
      if(t_s1 < 10) {
        t_s1 = 0;
      } else {
        t_s1 -= 10;
      }
      break;

    case 3:
      if(t_s2 < 10) {
        t_s2 = 0;
      } else {
        t_s2 -= 10;
      }
      break;
    default:
      break;
  }
}

void b2Pressed() {
  switch (mode) {
    case 1:
      n_s1++;
      break;

    case 2:
      t_s1 += 10;
      break;

    case 3:
      t_s2 += 10;
      break;
    default:
      break;
  }
}

void b3Pressed() {
  mode = 0;
}

void b4Pressed() {
  Serial.println("B4");
  if (mode == 0) {
    start = true;
  }
}