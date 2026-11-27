#include <Arduino.h>

long num;
String question;
String answer;
int currentLevel = 1;
int score = 0;
int numAttempts = 0;
const int hint_button = 2;
const int maxHints = 10;
int hintsUsed = 0;

String level1_q[] = {"1011 to decimal", "good luck->yggv dmuc shift num:", "96 in binary", "9AB to decimal", "105 in hexadecimal", "name->lykc shift num:", "threat?A:Scary/B:Potential harm", "DNS port gate num:", "What is a high digital input?", "How many bytes is a word?"};
String level1_a[] = {"9", "18", "0110 0000", "2475", "69", "24", "B", "53", "5", "4"};

String level2_q[] = {"When was the 1st virus made?", "1001 0111 2s complementary", "2AF1-3FE in binary", "1111+1011 in decimal", "How many keys in asymmetric?", "What is the common AES length?", "Least days to detect a breach?", "COPPA applies to kids < old", "_% has dealt with identity theft", "Most common password?"};
String level2_a[] = {"1971", "0110 1001", "0010 0110 1111 0011", "26", "2", "128", "200", "13", "7", "123456"};

String level3_q[] = {"Network layer is the _ layer", "x86 CPU is _ bit architecture", "1GB = 2^_ bytes", "Ethernet cable limit is _ meters", "How many lanes in HDMI 2.2?", "Instr. pipeling execute num:", "If TCP Seq=50 and data=487. Ack?", "Num of possible 8 num password?", "Num ip pack: 900bytes w/110limit", "3^x = 13 mod 17. x?"};
String level3_a[] = {"3", "32", "30", "100", "4", "3", "537", "100000000", "9", "4"};

bool checkAnswer(String userAnswer) {
  String correctAnswer = answer;
  userAnswer.trim();
  userAnswer.toUpperCase();
  correctAnswer.trim();
  correctAnswer.toUpperCase();

  return (userAnswer == correctAnswer);
}

bool gameStatus(){
  bool contGame = true;
  if(score < 3){
    currentLevel = 1;
  } else if(score < 6){
    currentLevel = 2;
  } else{
    currentLevel = 3;
  }

  if(score >= 9){
    Serial.println("You Win!");
    contGame = false;
  }else if(currentLevel == 1 && numAttempts >= 3){
    Serial.println("Game Over.");
    contGame = false;
  } else if(currentLevel == 2 && numAttempts >= 6){
    Serial.println("Game Over.");
    contGame = false;
  } else if(currentLevel == 3 && numAttempts >= 9){
    Serial.println("Game Over.");
    contGame = false;
  } else {
    contGame = true;
  }

  return contGame;
}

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

void setup() {
// put your setup code here, to run once:
Serial.begin(9600);
pinMode(hint_button, INPUT_PULLUP);
randomSeed(analogRead(0));
delay(500);
}


void loop() {
  // Connection to python for ai hint bot (made limit 10 hints):
  pickQuestion();
  Serial.println("Question:" + question);
  while(true){
    if(digitalRead(hint_button) == LOW && hintsUsed < maxHints) {

      Serial.println("HINT_REQUEST");

      while(!Serial.available()) {
      } 

      String hint = Serial.readStringUntil('\n');

      Serial.print("Hint: ");
      Serial.println(hint);

      hintsUsed++;

      delay(250);
  }
    if(Serial.available()){
      break;
    }
  }

  String userAnswer = Serial.readStringUntil('\n');
  numAttempts++;
  bool point = checkAnswer(userAnswer);

  if(point){
    score ++;
  }

  if(!gameStatus()){
    while(true){
    }
  } else{
    Serial.print("Score:");
    Serial.println(score);
  }
}
