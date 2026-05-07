//matthew lau a04

unsigned char redPin = 12;
unsigned char yellowPin = 11;
unsigned char greenPin = 10;
unsigned char buttonPin = 13;

unsigned char segPins[] = {7,6,5,4,3,2,8};


void setup()
{
  pinMode(redPin, OUTPUT);
  pinMode(yellowPin, OUTPUT);
  pinMode(greenPin, OUTPUT);
  pinMode(buttonPin, INPUT);
  
  for (unsigned char i = 0; i < 7; i++) {
    pinMode(segPins[i], OUTPUT);
  }
}

void displayDigit(unsigned char digit){
  unsigned char patterns[10][7] = {
    {1,1,1,1,1,1,0}, //0
    {0,1,1,0,0,0,0}, //1
    {1,1,0,1,1,0,1}, //2
    {1,1,1,1,0,0,1}, // 3
    {0,1,1,0,0,1,1}, // 4
    {1,0,1,1,0,1,1}, // 5
    {1,0,1,1,1,1,1}, // 6
    {1,1,1,0,0,0,0}, // 7
    {1,1,1,1,1,1,1}, // 8
    {1,1,1,1,0,1,1}  // 9
  };
  
  for (unsigned char i = 0; i < 7; i++) {
    digitalWrite(segPins[i], patterns[digit][i]);
  }
}

void clearDisplay() {
  for (unsigned char i = 0; i < 7; i++) {
    digitalWrite(segPins[i], LOW);
  }
}

void loop(){
 digitalWrite(greenPin, HIGH);
 digitalWrite(redPin, LOW);
 digitalWrite(yellowPin, LOW);
  
  unsigned char greenTime = 30; // 30 half-second intervals = 15s
  unsigned char buttonFlag = 0;

  for (unsigned char i = 0; i < greenTime; i++) {
    delay(500); // Check every 0.5s 
    
    if (buttonFlag == 0 && digitalRead(buttonPin) == HIGH) {
      // If pressed, remaining time = (remaining / 2)
      unsigned char remaining = greenTime - i;
      greenTime = i + ((remaining + 1) / 2); 
      buttonFlag = 1; 
    }
  }
  digitalWrite(greenPin, LOW);
  unsigned char countdown = 9; 
  
  for (unsigned char i = 0; i < 10; i++) { // 10 toggles * 0.5s = 5s
    displayDigit(countdown);
    
    // Toggle Yellow LED 
    if (i % 2 == 0) digitalWrite(yellowPin, HIGH);
    else digitalWrite(yellowPin, LOW);
    
    delay(500);
    if (countdown > 0) countdown--; // Countdown for 7-seg 
  }

  // Toggle Red LED
  digitalWrite(yellowPin, LOW);
  digitalWrite(redPin, HIGH);
  clearDisplay();
  delay(15000); // Wait 15s 
}



















