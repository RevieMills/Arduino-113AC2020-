const int buttonPin = 2;
const int RledPin = 3;
const int GledPin = 4;
const int BledPin = 5;


int buttonState = 0;
int ledcolor = 0;
int ledState=LOW;
bool ButtonPressed = false;
String currentcolor = "led";

void setup() {
  // put your setup code here, to run once:
  pinMode(RledPin, OUTPUT);
  pinMode(GledPin, OUTPUT);
  pinMode(BledPin, OUTPUT);
  pinMode(buttonPin, INPUT);
  Serial.begin(9600);
}

void loop() {
  // put your main code here, to run repeatedly:
  buttonState = digitalRead(buttonPin);
  Serial.print("Current Color:");
  Serial.println(currentcolor);

  if(buttonState == LOW){
  ledcolor =ledcolor+1;
  
  }

  if (buttonState == HIGH && !ButtonPressed) {
    ledcolor = ledcolor + 1;
    ButtonPressed = true;
  }
  if (buttonState == LOW && !ButtonPressed) {
    ButtonPressed = false;
  }

  if (ledcolor == 0) {
    currentcolor = "LED off";
    
    digitalWrite(RledPin, HIGH);
    digitalWrite(GledPin, HIGH);
    digitalWrite(BledPin, HIGH);
  } 
  
  else if (ledcolor == 1) {
    currentcolor = "Red";
  if (ledState==LOW){
    digitalWrite(RledPin, LOW);
    digitalWrite(GledPin, HIGH);
    digitalWrite(BledPin, HIGH);
  }
  else{
    digitalWrite(RledPin, HIGH);
    digitalWrite(GledPin, HIGH);
    digitalWrite(BledPin, HIGH);
    } 
  }

   else if (ledcolor == 2) {
    currentcolor = "Green";
  if (ledState==LOW){
    digitalWrite(RledPin, HIGH);
    digitalWrite(GledPin, LOW);
    digitalWrite(BledPin, HIGH);
  } 
  else{
    digitalWrite(RledPin, HIGH);
    digitalWrite(GledPin, HIGH);
    digitalWrite(BledPin, HIGH);
    }
  }
  
  else if (ledcolor == 3) {
    currentcolor = "Blue";
    if (ledState==LOW){
    digitalWrite(RledPin, HIGH);
    digitalWrite(GledPin, HIGH);
    digitalWrite(BledPin, LOW);
  } 
  else{
    digitalWrite(RledPin, HIGH);
    digitalWrite(GledPin, HIGH);
    digitalWrite(BledPin, HIGH);
    }
  }
  else if (ledcolor == 4) {
    currentcolor = "Yellow";
    if (ledState==LOW){
    digitalWrite(RledPin, LOW);
    digitalWrite(GledPin, LOW);
    digitalWrite(BledPin, HIGH);
  } 
  else{
    digitalWrite(RledPin, HIGH);
    digitalWrite(GledPin, HIGH);
    digitalWrite(BledPin, HIGH);
    }
  }
  
  
  else if (ledcolor == 5) {
    currentcolor = "Purple";
    if (ledState==LOW){
    digitalWrite(RledPin, LOW);
    digitalWrite(GledPin, HIGH);
    digitalWrite(BledPin, LOW);
    }
    else{
    digitalWrite(RledPin, HIGH);
    digitalWrite(GledPin, HIGH);
    digitalWrite(BledPin, HIGH);
    }
  }

  else if (ledcolor == 6) {
    currentcolor = "Cyan";
    if (ledState==LOW){
    digitalWrite(RledPin, HIGH);
    digitalWrite(GledPin, LOW);
    digitalWrite(BledPin, LOW);
    }
    else{
    digitalWrite(RledPin, HIGH);
    digitalWrite(GledPin, HIGH);
    digitalWrite(BledPin, HIGH);
    }
  }


   else if (ledcolor == 7) {
    currentcolor = "Orange";
  if (ledState==LOW){
    digitalWrite(RledPin, LOW);
    digitalWrite(GledPin, LOW);
    digitalWrite(BledPin, LOW);
  }
    else{
    digitalWrite(RledPin, HIGH);
    digitalWrite(GledPin, HIGH);
    digitalWrite(BledPin, HIGH);
    }
  }

   else if (ledcolor == 8) {
    currentcolor = "White";
    if (ledState==LOW){
    analogWrite(RledPin, 200);
    analogWrite(GledPin, 30);
    analogWrite(BledPin, 145);
    }
    else{
    analogWrite(RledPin, HIGH);
    analogWrite(GledPin, HIGH);
    analogWrite(BledPin, HIGH);
    }
  }


  else if (ledcolor == 9) {
    ledcolor = 0;
  }
  }

