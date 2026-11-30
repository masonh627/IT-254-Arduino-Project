#include <Arduino.h>
#include <LiquidCrystal.h>
#include <Keypad.h>

long num;
String question;
String answer;
int currentLevel = 1;
int score = 0;
int numAttempts = 0;
const int hint_button = 47;
const int maxHints = 10;
int hintsUsed = 0;
const int rs = 12, en = 11, d4 = 5, d5 = 4, d6 = 3, d7 = 2;
LiquidCrystal lcd(rs, en, d4, d5, d6, d7);

String level1_q[] = {"1011 to decimal", "good luck->yggv dmuc shift num:", "96 in binary", "9AB to decimal", "105 in hexadecimal", "name->lykc shift num:", "threat?A:Scary/B:Potential harm", "DNS port gate num:", "What is a high digital input?", "How many bytes is a word?"};
String level1_a[] = {"9", "18", "01100000", "2475", "69", "24", "B", "53", "5", "4"};


String level2_q[] = {"When was the 1st virus made?", "1001 0111 2s complementary", "How many keys in asymmetric?", "What is the common AES length?", "Least days to detect a breach?", "COPPA applies to kids < old", "_% has dealt with identity theft", "Most common password?"};
String level2_a[] = {"1971", "01101001", "0010011011110011", "26", "2", "128", "200", "13", "7", "123456"};

String level3_q[] = {"Network layer is the _ layer", "x86 CPU is _ bit architecture", "Ethernet cable limit is _ meters", "How many lanes in HDMI 2.2?", "Instr. pipeling execute num:", "If TCP Seq=50 and data=487. Ack?", "Num of possible 8 num password?", "Num ip pack: 900bytes w/110limit", "3^x = 13 mod 17. x?"};
String level3_a[] = {"3", "32", "30", "100", "4", "3", "537", "100000000", "9", "4"};

const byte ROWS = 4; 
const byte COLS = 4;

char hexaKeys[ROWS][COLS] = {
{'1', '2', '3', 'A'},
{'4', '5', '6', 'B'},
{'7', '8', '9', 'C'},
{'*', '0', '#', 'D'}
};

byte rowPins[ROWS] = {34, 33, 32, 31};
byte colPins[COLS] = {30, 29, 28, 27};

Keypad customKeypad = Keypad(makeKeymap(hexaKeys), rowPins, colPins, ROWS, COLS);

// Setup 
const int LEDPINS[3] = {51,52,53};
const int BUZZERPIN = 49;
int playerHealth = 3;

// Boolean Method to compare level answer to user answer.
bool checkAnswer(String userAnswer) {
  String correctAnswer = answer;
  userAnswer.trim();
  userAnswer.toUpperCase();
  correctAnswer.trim();
  correctAnswer.toUpperCase();

  if (userAnswer == correctAnswer){
    increaseHealth();
  } else {
    decreaseHealth();
  }

  return (userAnswer == correctAnswer);
}

// Boolean Method to move your current level based on score + conditions for winning or losing.
bool gameStatus(){
  bool contGame = true;
  if(score < 3){
    currentLevel = 1;
  } else if(score >= 3 && score < 6){
    currentLevel = 2;
  } else{
    currentLevel = 3;
  }

  if(score >= 9){
    Serial.println("You Win!");
    contGame = false;
  }else if(currentLevel == 1 && (numAttempts >= 3 && score < 2)){
    Serial.println("Game Over.");
    contGame = false;
  } else if(currentLevel == 2 && (numAttempts >= 6 && score < 6)){
    Serial.println("Game Over.");
    contGame = false;
  } else if(currentLevel == 3 && (numAttempts >= 9 && score < 9)){
    Serial.println("Game Over.");
    contGame = false;
  } else {
    contGame = true;
  }

  return contGame;
}

// Method to choose question based on current level
void pickQuestion(){
  if(currentLevel == 1){
      num = random(10);
      question = level1_q[num];
      answer = level1_a[num];
  } else if(currentLevel == 2){
      num = random(10);
      question = level2_q[num];
      answer = level2_a[num];
  } else{
      num = random(10);
      question = level3_q[num];
      answer = level3_a[num];
  }
}

// Plays a static noise on the buzzer
void playBuzzer(int time, int freq){
  tone(BUZZERPIN, freq);
  delay(time);
  noTone(BUZZERPIN);
}

// Function that controls updating LEDS when player health changes
void updateLEDS(){
  // Loop through all LEDS
  for(int i = 0; i < sizeof(LEDPINS); i++){
    if(i <= (playerHealth - 1)){
      digitalWrite(LEDPINS[i], HIGH);
    }
    else{
      digitalWrite(LEDPINS[i], LOW);
    }
  }
}

void increaseHealth(){
  // Check player health is not 3
  if(playerHealth < 3){
    playerHealth++;
    updateLEDS();
    playBuzzer(100, 750);
  }
}

void decreaseHealth(){
  // Check player health is not 0
  if(playerHealth > 0){
    playerHealth--;
    updateLEDS();
    playBuzzer(100, 1000);
  }
}

void printWrapped(String text) {
  lcd.clear();

  // First line
  lcd.setCursor(0, 0);
  lcd.print(text.substring(0, min(16, (int)text.length())));

  // Second line
  if (text.length() > 16) {
    lcd.setCursor(0, 1);
    lcd.print(text.substring(16, min(32, (int)text.length())));
    }
}


void setup() {
  // put your setup code here, to run once:
  updateLEDS();

  pinMode(BUZZERPIN, OUTPUT);
  pinMode(hint_button, INPUT_PULLUP);

  Serial.begin(9600);
  randomSeed(analogRead(0));
  lcd.begin(16, 2);
  delay(500);

 
  lcd.setCursor(3, 0);
  lcd.print("Welcome to") ;
  lcd.setCursor(4, 2);
  lcd.print("the game!");
  delay(1000);
  lcd.clear();

  lcd.setCursor(4,0);
  lcd.print("Round 1");
  lcd.setCursor(2,2);
  lcd.print("Question 1:");
  delay(1000);
}

String keypadAnswer;

void loop() {
  // Connection to python for ai hint bot (made limit 10 hints):
  // Printing Questions to LCD
  lcd.clear();
  delay(1000);
  pickQuestion();
  printWrapped(question);
  Serial.println("Question:" + question);

  for(int i = 0; i < answer.length(); i++){
    char customKey = customKeypad.getKey();

    if (customKey) {
      keypadAnswer += String(customKey);
    } else if (customKey == NULL){
      i--;
      continue;
    }
  }

  Serial.println(keypadAnswer);

  numAttempts++;
  bool point = checkAnswer(keypadAnswer);


  // Connection to python for ai hint bot (made limit 10 hints):
  if(digitalRead(hint_button) == HIGH && hintsUsed < maxHints) {

    Serial.println("HINT_REQUEST");

    while(!Serial.available()) {
    } 

    String hint = Serial.readStringUntil('\n');

    Serial.print("Hint: ");
    Serial.println(hint);

    hintsUsed++;

    delay(250);
  }

  if(point){
    score ++;
  } else {
    pickQuestion();
    printWrapped(question);
    Serial.println(question);
  }

  keypadAnswer = "";

  if(!gameStatus()){
    while(true){
    }
  } else{
    Serial.print("Score:");
    Serial.println(score);
  }
}
