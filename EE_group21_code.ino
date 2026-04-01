#include <LiquidCrystal.h>

// Pinouts
int push_button = 12;
int led = 13;

// LCD Pins
LiquidCrystal lcd(3, 4, 5, 6, 7, 8);

// Tester States
const int STATE_WAITING = 0;
const int STATE_REACTING = 1;
const int STATE_SHOWING_RESULT = 2;

// Variables
int testerState = STATE_WAITING;
unsigned long startTime = 0;
unsigned long reactionTime = 0;
unsigned long resultDisplayTime = 0;


void setup() {
  pinMode(push_button, INPUT_PULLUP);
  pinMode(led, OUTPUT);
  
  lcd.begin(16, 2);
  displayStartMessage();
}

void loop() {
  bool currentButtonState = digitalRead(push_button);
  
  // Check for button press (LOW because of INPUT_PULLUP)
  if (testerState == STATE_WAITING && currentButtonState == LOW) {
    startTester();
  }
  
  // Handle result display timeout
  if (testerState == STATE_SHOWING_RESULT && (millis() - resultDisplayTime >= 5000)) {
    displayStartMessage();
    testerState = STATE_WAITING;
  }
  
  // Update display if waiting for reaction
  if (testerState == STATE_REACTING) {
    displayLiveTimer();
  }
  
  // Small delay to prevent button debounce issues
  delay(10);
}

void displayStartMessage() {
  lcd.clear();
  lcd.setCursor(2, 0);
  lcd.print("Press Button");
  lcd.setCursor(4, 1);
  lcd.print("To Start");
}

void startTester() {
  // Clear screen and show started message
  lcd.clear();
  lcd.print("Started");
  lcd.setCursor(0, 1);
  lcd.print("Get Ready...");
  
  // Random delay before LED turns on (1-5 seconds)
  unsigned long delayTime = random(1000, 5000);
  delay(delayTime);
  
  // Turn on LED and start timing
  digitalWrite(led, HIGH);
  startTime = millis();  // Record when LED turned on
  testerState = STATE_REACTING;
}

void displayLiveTimer() {
  // Check if button was pressed during reaction phase
  if (digitalRead(push_button) == LOW) {
    endTester();
  }
    // Show live timer
    //lcd.clear();
    lcd.print("Go...");
    lcd.setCursor(0, 1);
    lcd.print("Time: ");
    lcd.print(millis() - startTime);
    lcd.print(" ms   ");
  
}

void endTester() {
  // Turn off LED
  digitalWrite(led, LOW);
  
  // Calculate reaction time (current time - when LED turned on)
  reactionTime = millis() - startTime;
  
  // Display result
  lcd.clear();
  lcd.print("Your Time:");
  lcd.setCursor(0, 1);
  lcd.print(reactionTime);
  lcd.print(" ms");
  
  // Start counting the results display time and change state
  resultDisplayTime = millis();
  testerState = STATE_SHOWING_RESULT;
}

