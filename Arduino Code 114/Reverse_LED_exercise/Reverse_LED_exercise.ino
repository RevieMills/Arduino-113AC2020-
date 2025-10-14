const int buttonPin=2;
const int RledPin=3;
const int GledPin=4;
const int BledPin=5;

int ledcolor=0;
int buttonState=0;
bool ButtonPressed= false;
unsigned long previousMillis=0;
const long interval=1000;
bool ledColorOrder=true;


void setup() {
  // put your setup code here, to run once:
  pinMode(buttonPin, INPUT);
  //initialize LED digittal pin as output
  pinMode(RledPin, OUTPUT);
  pinMode(GledPin, OUTPUT);
  pinMode(BledPin, OUTPUT);
    
}

void loop() {
  // put your main code here, to run repeatedly:
  buttonState= digitalRead(buttonPin);
  if(buttonState ==HIGH && !ButtonPressed){
    ledColorOrder = !ledColorOrder;
    ButtonPressed =true;
  }
  if(buttonState ==HIGH && !ButtonPressed){
    ledColorOrder = !ledColorOrder;
    ButtonPressed =false;
  }

  unsigned long currentMillis= millis();
  if(currentMillis - previousMillis >=interval){
    previousMillis = currentMillis;
  }
}
