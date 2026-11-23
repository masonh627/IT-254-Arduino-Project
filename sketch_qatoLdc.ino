#include <Arduino.h>
#include <LiquidCrystal_I2C.h>

LiquidCrystal_I2C lcd(0x32, 16, 2);

long num;
int currentLevel = 1;
int score = 0;
int numAttempts = 0;
const int NUM_QUESTIONS = 4;

String level1_q[] = {"1011 to decimal", "good luck->yggv dmuc shift num:", "96 in binary", "9AB to decimal", "105 in hexadecimal", "name->lykc shift num:", "threat?A:Scary/B:Potential harm", "DNS port gate num:", "What is a high digital input?", "How many bytes is a word?"};
String level1_a[] = {"9", "18", "0110 0000", "2475", "69", "24", "B", "53", "5", "4"};

String level2_q[] = {"When was the 1st virus made?", "1001 0111 2s complementary", "How many keys in asymmetric?", "What is the common AES length?", "Least days to detect a breach?", "COPPA applies to kids < old", "_% has dealt with identity theft", "Most common password?"};
String level2_a[] = {"1971", "0110 1001", "0010 0110 1111 0011", "26", "2", "128", "200", "13", "7", "123456"};

String level3_q[] = {"Network layer is the _ layer", "x86 CPU is _ bit architecture", "Ethernet cable limit is _ meters", "How many lanes in HDMI 2.2?", "Instr. pipeling execute num:", "If TCP Seq=50 and data=487. Ack?", "Num of possible 8 num password?", "Num ip pack: 900bytes w/110limit", "3^x = 13 mod 17. x?"};
String level3_a[] = {"3", "32", "30", "100", "4", "3", "537", "100000000", "9", "4"};

void checkAnswer(String userAnswer) {
  userAnswer.trim();
  userAnswer.toUpperCase();
  String correctAnswer = level1_a[num];
  correctAnswer.toUpperCase();

  if(userAnswer == correctAnswer){
    Serial.print("Correct!");
  }
  else{
    Serial.print("Wrong!");
  }
}

void pickQuestion(){
  if(currentLevel == 1){
      num = random(10);
      question = level1Questions[num];
      answer = level1Answers[num];
  } else if(currentLevel == 2){
      num = random(10);

      question = level2Questions[num];
      answer = level2Answers[num];
  } else{
      num = random(10);

      question = level3Questions[num];
      answer = level3Answers[numx];
  }
}

void setup() {
// put your setup code here, to run once:
Serial.begin(9600);

lcd.init();
lcd.backlight():
randomSeed(analogRead(0));
Serial.println(level1_q[num]);

delay(500);

}


void loop() {
  // Connection to python for ai hint bot (made limit 10 hints):
  int num = random(NUM_QUESTIONS);

  String question = level1_q[num];
  Serial.println(question);

  while (!Serial.available()) {
  }
    
  String hint = Serial.readStringUntil('\n'); // Read until newline
  Serial.println("Received hint: " + hint);   // Echo Sback to serial monitor
  
  delay(10000);
}
