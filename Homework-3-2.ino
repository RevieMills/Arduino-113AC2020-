const int buttonPin = 2; // Button IN ke D2
const int ledPin = 3;    // LED Red ke D3

int mode = 0; 
int lastButtonState = HIGH;
unsigned long lastDebounceTime = 0;
unsigned long debounceDelay = 50;

void setup() {
  pinMode(buttonPin, INPUT); // Gunakan INPUT karena tombol sudah punya VCC/GND sendiri
  pinMode(ledPin, OUTPUT);
  
  // Karena LED VCC ke 5V (Common Anode), 
  // maka untuk MENYALA (Steady) harus di-set LOW.
  digitalWrite(ledPin, LOW); 
}

void loop() {
  int reading = digitalRead(buttonPin);

  // Logika Debounce
  if (reading != lastButtonState) {
    lastDebounceTime = millis();
  }

  if ((millis() - lastDebounceTime) > debounceDelay) {
    // Anggap tombol aktif HIGH (saat ditekan mengirim sinyal 5V/HIGH)
    if (reading == HIGH && mode == 0) { 
        // Logika sederhana untuk pindah mode
    }
    
    // Logika pindah mode (0=Steady, 1=Slow, 2=Med, 3=Fast)
    static int lastValidRead = LOW;
    if (reading != lastValidRead) {
      if (reading == HIGH) { // Tombol ditekan
        mode = (mode + 1) % 4;
      }
      lastValidRead = reading;
    }
  }
  lastButtonState = reading;

  // Eksekusi Mode sesuai Section Five
  if (mode == 0) {
    digitalWrite(ledPin, LOW);  // Steady Light (On terus)
  } else if (mode == 1) {
    blinkLED(600);              // Slow Blink
  } else if (mode == 2) {
    blinkLED(300);              // Medium Blink
  } else if (mode == 3) {
    blinkLED(100);              // Fast Blink
  }
}

void blinkLED(int interval) {
  static unsigned long lastBlink = 0;
  static bool ledStatus = LOW;
  if (millis() - lastBlink >= interval) {
    lastBlink = millis();
    ledStatus = !ledStatus;
    digitalWrite(ledPin, ledStatus);
  }
}