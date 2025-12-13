// --- PIN DEFINITIONS ---
const int buttonPin = 2;
const int RLedPin = 9;
const int GLedPin = 10;
const int BLedPin = 11;

// --- BUTTON VARIABLES ---
int buttonState = 0;
int lastButtonState = LOW;
bool buttonPressed = false;
bool longPressDetected = false;

// --- TIMING & DEBOUNCE ---
unsigned long pressingTime = 0;
const int longPressInterval = 2000;
unsigned long lastDebounceTime = 0;
const int debounceDelay = 50;

// --- COLOR DATA (Common Anode: 0=ON, 255=OFF) ---
// {R, G, B}
const int totalColors = 7;
const int COLOR_MAP[totalColors][3] = {
  {0, 0, 0},     // 0: White (R:0, G:0, B:0)
  {0, 255, 255}, // 1: Red (R:0, G:255, B:255)
  {255, 0, 255}, // 2: Green (R:255, G:0, B:255)
  {255, 255, 0}, // 3: Blue (R:255, G:255, B:0)
  {0, 0, 255},   // 4: Yellow (R:0, G:0, B:255)
  {255, 0, 0},   // 5: Cyan (R:255, G:0, B:0)
  {0, 255, 0}    // 6: Magenta (R:0, G:255, B:0)
};
int lightNum = 0;

// --- COLOR VARIABLES ---
int RLightColor = 0; // Target color value
int GLightColor = 0;
int BLightColor = 0;
int RCurrentColor = 0; // Current displayed color value
int GCurrentColor = 0;
int BCurrentColor = 0;

// --- MODE MANAGEMENT ---
// Mode: 0=Constant, 1=Blink, 2=Fade, 3=Breathing
int currentMode = 0;
const int totalModes = 4;

// --- MODE VARIABLES ---
unsigned long blinkTimer = 0;
const int blinkInterval = 500;
bool blinkOn = true;

// Fade/Breathing uses the same core logic (intensity control)
unsigned long animationTimer = 0; // Digunakan untuk Fade dan Breathing
const int animationInterval = 20;
int intensity = 0; // Nilai kecerahan/redup (0=gelap, 255=terang, Common Cathode Style)
int intensityDirection = 1;
const int stepSpeed = 3;

// -----------------------------------------------------------------------
// SETUP & LOOP
// -----------------------------------------------------------------------

void setup() {
  pinMode(buttonPin, INPUT_PULLUP); // **PERBAIKAN: Gunakan INPUT_PULLUP**
  pinMode(RLedPin, OUTPUT);
  pinMode(GLedPin, OUTPUT);
  pinMode(BLedPin, OUTPUT);
  Serial.begin(9600);
  
  // Set initial color and mode
  setColorByNumber(0);
  
  Serial.println("=== RGB LED Controller Started ===");
  Serial.println("Short press: Change color");
  Serial.println("Long press (2s): Change mode");
}

void loop(){
  checkButton();
  updateLEDColor();
  setRGBLEDColor(RCurrentColor, GCurrentColor, BCurrentColor);
}

// -----------------------------------------------------------------------
// BUTTON HANDLERS
// -----------------------------------------------------------------------

void checkButton(){
  // **PERBAIKAN:** Menggunakan INPUT_PULLUP, logika tombol dibalik (LOW=ditekan)
  int reading = digitalRead(buttonPin);

  if (reading != lastButtonState) {
    lastDebounceTime = millis();
  }

  if ((millis() - lastDebounceTime) > debounceDelay) {
    
    if (reading != buttonState) {
      buttonState = reading;
      
      // Tombol DITEKAN (State LOW)
      if (buttonState == LOW) {
        pressingTime = millis();
        buttonPressed = true;
        longPressDetected = false;
        Serial.println("Button pressed (LOW)");
      }
      
      // Tombol DILEPAS (State HIGH)
      else if (buttonState == HIGH && buttonPressed) {
        unsigned long pressDuration = millis() - pressingTime;
        
        Serial.print("Released - Duration: ");
        Serial.print(pressDuration);
        Serial.println(" ms");
        
        if(longPressDetected) {
          Serial.println("Long press already processed");
        }
        else if(pressDuration < longPressInterval) {
          // Short Press: Ganti Warna
          changeLEDColor();
        }
        
        buttonPressed = false;
        longPressDetected = false;
      }
    }
  }
  
  // Deteksi long press saat masih ditekan (State LOW)
  if(buttonPressed && !longPressDetected) {
    unsigned long currentDuration = millis() - pressingTime;
    
    if(currentDuration >= longPressInterval) {
      // Long Press: Ganti Mode
      changeMode();
      longPressDetected = true;
    }
  }
  
  lastButtonState = reading;
}

void changeLEDColor(){
  lightNum = (lightNum + 1) % totalColors; // Cycle through colors
  
  // Update RLightColor/GLightColor/BLightColor dan reset mode
  // **PERBAIKAN:** Memanggil changeMode() agar mode animasi di-reset dengan warna baru
  setColorByNumber(lightNum); 
  
  Serial.print(">>> Color changed to: ");
  printColorName(lightNum);
}

void changeMode(){
  currentMode = (currentMode + 1) % totalModes; // Cycle through modes
  
  // **PERBAIKAN:** Reset mode animasi di sini
  if(currentMode == 1){ // Blink
    blinkTimer = millis();
    blinkOn = true;
  }
  else if(currentMode == 2 || currentMode == 3){ // Fade / Breathing
    animationTimer = millis();
    intensity = 0; // Mulai dari Gelap (0)
    intensityDirection = 1; // Mulai Naik (terang)
  }
  
  // Update RCurrentColor agar langsung merefleksikan mode baru
  // Jika mode Constant, set RCurrentColor = RLightColor
  // Jika mode Blink, set RCurrentColor = RLightColor (sampai waktu OFF)
  // Untuk Fade/Breathing, akan dihitung di updateLEDColor
  if(currentMode == 0 || currentMode == 1){
    RCurrentColor = RLightColor;
    GCurrentColor = GLightColor;
    BCurrentColor = BLightColor;
  }
  
  Serial.print(">>> MODE changed to: ");
  printModeName(currentMode);
}

// -----------------------------------------------------------------------
// COLOR & MODE SETTERS/HELPERS
// -----------------------------------------------------------------------

void setColorByNumber(int colorNum){
  RLightColor = COLOR_MAP[colorNum][0];
  GLightColor = COLOR_MAP[colorNum][1];
  BLightColor = COLOR_MAP[colorNum][2];
  
  // Set RCurrentColor agar sesuai dengan RLightColor saat mode Constant/Blink
  if(currentMode == 0 || currentMode == 1){
    RCurrentColor = RLightColor;
    GCurrentColor = GLightColor;
    BCurrentColor = BLightColor;
  }
  // Saat ganti warna pada mode animasi, reset animasi
  else if(currentMode == 2 || currentMode == 3){
    animationTimer = millis();
    intensity = 0;
    intensityDirection = 1;
  }
}

void printColorName(int colorNum){
  switch(colorNum){
    case 0: Serial.println("White"); break;
    case 1: Serial.println("Red"); break;
    case 2: Serial.println("Green"); break;
    case 3: Serial.println("Blue"); break;
    case 4: Serial.println("Yellow"); break;
    case 5: Serial.println("Cyan"); break;
    case 6: Serial.println("Magenta"); break;
  }
}

void printModeName(int mode){
  switch(mode){
    case 0: Serial.println("CONSTANT"); break;
    case 1: Serial.println("BLINK"); break;
    case 2: Serial.println("FADE"); break;
    case 3: Serial.println("BREATHING"); break;
  }
}

void setRGBLEDColor(int r, int g, int b){
  analogWrite(RLedPin, r);
  analogWrite(GLedPin, g);
  analogWrite(BLedPin, b);
}

// -----------------------------------------------------------------------
// LED ANIMATION LOGIC
// -----------------------------------------------------------------------

void updateLEDColor(){
  
  if (currentMode == 0) {
    // MODE 0: CONSTANT LIGHT
    RCurrentColor = RLightColor;
    GCurrentColor = GLightColor;
    BCurrentColor = BLightColor;
  }

  else if(currentMode == 1) {
    // MODE 1: BLINK
    unsigned long currentTime = millis();
    if (currentTime - blinkTimer >= blinkInterval) {
      blinkOn = !blinkOn;
      blinkTimer = currentTime;
    }

    if(blinkOn) {
      RCurrentColor = RLightColor;
      GCurrentColor = GLightColor;
      BCurrentColor = BLightColor;
    }
    else{
      // LED OFF (Common Anode: 255)
      RCurrentColor = 255; 
      GCurrentColor = 255;
      BCurrentColor = 255;
    }
  }

  else if (currentMode == 2 || currentMode == 3) {
    // MODE 2/3: FADE & BREATHING (Menggunakan logika kecerahan terpusat)
    unsigned long currentTime = millis();
    
    if(currentTime - animationTimer >= animationInterval) {
      animationTimer = currentTime;
      
      // Update intensity (0 = gelap/OFF, 255 = terang/ON - Common Cathode logic)
      intensity += intensityDirection * stepSpeed;
      
      // Reverse direction at limits
      if(intensity >= 255){
        intensity = 255;
        intensityDirection = -1;
      }
      else if(intensity <= 0){
        intensity = 0;
        intensityDirection = 1;
      }

      // Konversi intensity (0-255) ke nilai Common Anode (255-0)
      int anodeIntensity = 255 - intensity; 
      
      // Apply intensity hanya pada channel yang aktif (RLightColor == 0 adalah ON)
      if(RLightColor == 0){
        RCurrentColor = anodeIntensity;
      } else {
        RCurrentColor = 255; // Channel OFF
      }
      
      if(GLightColor == 0){
        GCurrentColor = anodeIntensity;
      } else {
        GCurrentColor = 255;
      }
      
      if(BLightColor == 0){
        BCurrentColor = anodeIntensity;
      } else {
        BCurrentColor = 255;
      }
    }
  }
}