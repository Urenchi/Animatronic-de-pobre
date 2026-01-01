#include <Servo.h>

Servo mouthServo;

int servoPin = 9;

// Tune these angles for your servo setup
int mouthClosed = 80;
int mouthOpen   = 140;
int mouthWide   = 155; // for "au" shape; tweak as needed

// Smoothness / noise tuning
int stepSize = 2;     
int stepDelay = 8;   

void setup() {
  mouthServo.attach(servoPin);
  mouthServo.write(mouthClosed);
  delay(200);
  mouthServo.detach();
  randomSeed(analogRead(A0));
}

void loop() {
  int pattern = random(7);  // UPDATED for 7 patterns

  switch (pattern) {
    case 0: pattern_singleA();   break;
    case 1: pattern_stutterA();  break;
    case 2: pattern_longA();     break;
    case 3: pattern_spreadA();   break;
    case 4: pattern_arararara(); break;
    case 5: pattern_auauauau();  break;
    case 6: pattern_aDashA();    break;
  }

  delay(random(400, 1000));
}

/************  Existing Patterns  ****************/

void pattern_singleA() {
  mouthOpenOnce(120, 250);
  delay(random(250, 600));
  mouthOpenOnce(120, 250);
}

void pattern_stutterA() {
  int repeats = random(2, 4);
  for (int i = 0; i < repeats; i++) {
    mouthOpenOnce(100, 200);
    delay(random(120, 250));
  }
}

void pattern_longA() {
  smoothOpen();
  delay(random(350, 800));
  smoothClose();
  delay(random(120, 220));
}

void pattern_spreadA() {
  delay(random(350, 700));
  mouthOpenOnce(110, 220);
  delay(random(350, 700));
}

/************  New Patterns  ****************/

// "arararara" (fast alternating open/close)
void pattern_arararara() {
  int repeats = random(4, 7);
  for (int i = 0; i < repeats; i++) {
    smoothOpen();
    delay(random(60, 120));
    smoothClose();
    delay(random(60, 120));
  }
}

// "auauauau" (alternating open → wide → open)
void pattern_auauauau() {
  int repeats = random(3, 6);
  for (int i = 0; i < repeats; i++) {
    smoothOpen();
    delay(random(80, 130));
    smoothToWide();       // wide "U" shape
    delay(random(80, 130));
    smoothClose();
    delay(random(80, 130));
  }
}

// "a-a...a-a...a-a" (syllables with pauses)
void pattern_aDashA() {
  int repeats = random(2, 4);
  for (int i = 0; i < repeats; i++) {
    smoothOpen();
    delay(random(100, 200));
    smoothClose();
    delay(random(200, 400)); // longer dotted pause
  }
}

/************  Smooth & Silent Functions  *********/

// Smooth open
void smoothOpen() {
  mouthServo.attach(servoPin);
  for (int pos = mouthClosed; pos <= mouthOpen; pos += stepSize) {
    mouthServo.write(pos);
    delay(stepDelay);
  }
  mouthServo.detach();
}

// Smooth close
void smoothClose() {
  mouthServo.attach(servoPin);
  for (int pos = mouthOpen; pos >= mouthClosed; pos -= stepSize) {
    mouthServo.write(pos);
    delay(stepDelay);
  }
  mouthServo.detach();
}

// Move from open to wide (quiet)
void smoothToWide() {
  mouthServo.attach(servoPin);
  for (int pos = mouthOpen; pos <= mouthWide; pos += stepSize) {
    mouthServo.write(pos);
    delay(stepDelay);
  }
  for (int pos = mouthWide; pos >= mouthOpen; pos -= stepSize) {
    mouthServo.write(pos);
    delay(stepDelay);
  }
  mouthServo.detach();
}

// Standard open-hold-close
void mouthOpenOnce(int minOpen, int maxOpen) {
  smoothOpen();
  delay(random(minOpen, maxOpen));
  smoothClose();
  delay(random(90, 180));
}
