#include <Servo.h>
#include <LiquidCrystal_I2C.h>
#include <Keypad.h>
#include <Password.h>

#define buzzer 11

// LED PINS
#define greenLED A0
#define redLED A1

Servo servo;
LiquidCrystal_I2C lcd(0x27, 16, 2);

byte a = 5;
bool value = true;

Password password = Password("0123");

byte maxPasswordLength = 6;
byte currentPasswordLength = 0;

// wrong attempt counter
int wrongAttempts = 0;

const byte ROWS = 4;
const byte COLS = 4;

char keys[ROWS][COLS] = {
  {'D', 'C', 'B', 'A'},
  {'#', '9', '6', '3'},
  {'0', '8', '5', '2'},
  {'*', '7', '4', '1'},
};

byte rowPins[ROWS] = {2, 3, 4, 5};
byte colPins[COLS] = {6, 7, 8, 9};

Keypad keypad = Keypad(makeKeymap(keys), rowPins, colPins, ROWS, COLS);

// ---------------------- SETUP --------------------------
void setup() {
  Serial.begin(9600);
  pinMode(buzzer, OUTPUT);
  pinMode(greenLED, OUTPUT);
  pinMode(redLED, OUTPUT);

  servo.attach(10);
  servo.write(50);

  lcd.init();
  lcd.backlight();
  lcd.setCursor(3, 0);
  lcd.print("WELCOME TO");
  lcd.setCursor(0, 1);
  lcd.print("DOOR LOCK SYSTEM");
  delay(3000);
  lcd.clear();
}

// ---------------------- LOOP ---------------------------
void loop() {
  lcd.setCursor(1, 0);
  lcd.print("ENTER PASSWORD");

  char key = keypad.getKey();
  if (key != NO_KEY) {
    delay(60);

    if (key == 'C') {
      resetPassword();
    }
    else if (key == 'D') {
      if (value == true) {
        doorlocked();
        value = false;
      } else {
        dooropen();
        value = true;
      }
    }
    else {
      processNumberKey(key);
    }
  }
}

// ---------------- KEY PROCESSING -------------------
void processNumberKey(char key) {
  lcd.setCursor(a, 1);
  lcd.print("*");
  a++;
  if (a == 11) a = 5;

  password.append(key);
  currentPasswordLength++;

  if (currentPasswordLength == maxPasswordLength) {
    doorlocked();
    dooropen();
  }
}

// ---------------- DOOR OPEN ------------------------
void dooropen() {
  if (password.evaluate()) {

    wrongAttempts = 0;

    digitalWrite(greenLED, HIGH);
    digitalWrite(redLED, LOW);

    digitalWrite(buzzer, HIGH);
    delay(300);
    digitalWrite(buzzer, LOW);

    servo.write(50);
    delay(150);

    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("CORRECT PASSWORD");
    lcd.setCursor(0, 1);
    lcd.print("DOOR OPENED");
    delay(2000);

    digitalWrite(greenLED, LOW);
    a = 5;
  }

  else {
    wrongPasswordAction();
  }
  
  resetPassword();
}

// ---------------- DOOR LOCK ------------------------
void doorlocked() {
  if (password.evaluate()) {

    wrongAttempts = 0;

    digitalWrite(greenLED, HIGH);
    digitalWrite(redLED, LOW);

    digitalWrite(buzzer, HIGH);
    delay(300);
    digitalWrite(buzzer, LOW);

    servo.write(110);
    delay(150);

    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("CORRECT PASSWORD");
    lcd.setCursor(2, 1);
    lcd.print("DOOR LOCKED");
    delay(2000);

    digitalWrite(greenLED, LOW);
    a = 5;
  }

  else {
    wrongPasswordAction();
  }

  resetPassword();
}

// ---------------- WRONG PASSWORD HANDLING ------------
void wrongPasswordAction() {

  wrongAttempts++;  // count wrong attempts

  digitalWrite(redLED, HIGH);
  digitalWrite(greenLED, LOW);

  // Beep 3 times
  for (int i = 0; i < 3; i++) {
    digitalWrite(buzzer, HIGH);
    delay(200);
    digitalWrite(buzzer, LOW);
    delay(200);
  }

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("WRONG PASSWORD!");
  lcd.setCursor(0, 1);
  lcd.print("TRY AGAIN");
  delay(1800);

  digitalWrite(redLED, LOW);
  a = 5;

  if (wrongAttempts >= 3) {
    lockoutSystem();
  }
}

// ---------------- LOCKOUT SYSTEM --------------------
void lockoutSystem() {

  // 5 fast buzzer beeps
  for (int i = 0; i < 5; i++) {
    digitalWrite(buzzer, HIGH);
    delay(120);
    digitalWrite(buzzer, LOW);
    delay(120);
  }

  countdownTimer(15);   // 15 sec countdown
  wrongAttempts = 0;    // reset attempts
  lcd.clear();
}

// ---------------- COUNTDOWN TIMER -------------------
void countdownTimer(int seconds) {

  for (int i = seconds; i > 0; i--) {

    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("LOCKED FOR 15s");
    lcd.setCursor(0, 1);
    lcd.print("WAIT: ");
    lcd.print(i);
    lcd.print(" SEC");

    // buzzer tick each second
    digitalWrite(buzzer, HIGH);
    delay(80);
    digitalWrite(buzzer, LOW);

    delay(920); // total 1 second
  }
}

// ---------------- RESET PASSWORD --------------------
void resetPassword() {
  password.reset();
  currentPasswordLength = 0;
  lcd.clear();
  a = 5;

  digitalWrite(greenLED, LOW);
  digitalWrite(redLED, LOW);
}
