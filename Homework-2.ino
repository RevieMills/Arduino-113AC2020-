const int RledPin = 9;   
const int GledPin = 10;
const int BledPin = 11;

const int buttonPin = 2;

int mood = 0;
const int neutralMood = 10;
int buttonState = 0;
bool ButtonPressed = false;
unsigned long touchedTimer = 0;
unsigned long reducedTimer = 0;
const long unTouchInterval = 5000;
const long reducedInterval = 1000;

void setup() {
  pinMode(buttonPin, INPUT);
  pinMode(RledPin, OUTPUT);
  pinMode(GledPin, OUTPUT);
  pinMode(BledPin, OUTPUT);

  mood = neutralMood;  // Start at green (neutral)
  touchedTimer = millis();  // Initialize timer
  reducedTimer = millis();
  
  Serial.begin(9600);
  Serial.println("Mood Toy Started - Green (Neutral)");
}

void loop() {
  // Display current mood
  showLEDState(mood);

  // Check if the button is pressed or not 
  buttonState = digitalRead(buttonPin);

  // If the button is clicked
  if (buttonState == HIGH && !ButtonPressed) {
    // Increase the mood
    mood = mood + 1;
    if (mood > 20) mood = 20;
    
    ButtonPressed = true;
    touchedTimer = millis();  // RESET TIMER saat tombol ditekan!
    
    Serial.print("Button pressed! Mood: ");
    Serial.println(mood);
  }
  
  if (buttonState == LOW && ButtonPressed) {
    ButtonPressed = false; 
  }

  unsigned long currentTimer = millis();
  
  // Auto-decrease mood if not touched for 5 seconds
  if (currentTimer - touchedTimer > unTouchInterval) {
    if (currentTimer - reducedTimer > reducedInterval) {
      mood = mood - 1;
      if (mood < 0) mood = 0;
      reducedTimer = currentTimer;
      
      Serial.print("Mood decreased: ");
      Serial.println(mood);
    }
  }

  delay(10);
}

/**
 * Show LED mood spectrum
 * 0 = Red (sad), 10 = Green (neutral), 20 = Blue (happy)
 * COMMON ANODE: 255 = OFF, 0 = FULL BRIGHTNESS
 */
void showLEDState(int state) {
  float brightnessInterval = 255.0 / 10.0;
  
  if (state >= neutralMood) {
    // Happy side: Green → Blue (10-20 points)
    int greenValue = 255 - brightnessInterval * (state - neutralMood);
    int blueValue = brightnessInterval * (state - neutralMood);
    
    // Common Anode: INVERT all values
    analogWrite(RledPin, 255);              // Red OFF
    analogWrite(GledPin, 255 - greenValue); // Green fade out
    analogWrite(BledPin, 255 - blueValue);  // Blue fade in
  }
  else {
    // Sad side: Red → Green (0-10 points)
    int redValue = brightnessInterval * (neutralMood - state);
    int greenValue = 255 - brightnessInterval * (neutralMood - state);
    
    // Common Anode: INVERT all values
    analogWrite(RledPin, 255 - redValue);   // Red fade out
    analogWrite(GledPin, 255 - greenValue); // Green fade in
    analogWrite(BledPin, 255);              // Blue OFF
  }
}