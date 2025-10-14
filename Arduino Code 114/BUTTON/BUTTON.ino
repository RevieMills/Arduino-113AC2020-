const int pushButton=2;
const int ledPin=3;


int buttonState=0;


void setup() {
  // put your setup code here, to run once:
  Serial.begin(9600);

  pinMode(pushButton, INPUT);
}

void loop() {
  // put your main code here, to run repeatedly:
 buttonState= digitalRead(pushButton);

 if (buttonState==HIGH){
  digitalWrite(ledPin, LOW);
 }
 else{
   digitalWrite(ledPin, HIGH);
 }
}
