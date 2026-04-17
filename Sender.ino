// ============================================
// LiFi SENDER - Arduino #1 [FINAL]
// Laser Pin: 7
// ============================================
#define LASER_PIN 7

#define DOT_DURATION   500    // Increased for LDR response time
#define DASH_DURATION  1500   // 3x dot
#define SYMBOL_GAP     500    // Gap between dots/dashes in same letter
#define LETTER_GAP     1500   // Gap between letters
#define WORD_GAP       3500   // Gap between words
#define END_PULSE      4000   // End marker — very long, impossible to confuse

const char* morseTable[] = {
  ".-",   "-...", "-.-.", "-..",  ".",
  "..-.", "--.",  "....", "..",   ".---",
  "-.-",  ".-..", "--",   "-.",   "---",
  ".--.", "--.-", ".-.",  "...",  "-",
  "..-",  "...-", ".--",  "-..-", "-.--",
  "--.."
};

void setup() {
  pinMode(LASER_PIN, OUTPUT);
  digitalWrite(LASER_PIN, LOW);
  Serial.begin(9600);
  Serial.println("==============================");
  Serial.println("  LiFi Sender FINAL");
  Serial.println("==============================");
  warmUpLaser();
  Serial.println("Type message + press Enter:");
}

void loop() {
  if (Serial.available() > 0) {
    String message = Serial.readStringUntil('\n');
    message.trim();
    if (message.length() == 0) return;

    Serial.print("Sending: ");
    Serial.println(message);

    // Wait 3 seconds so receiver is ready
    Serial.println("Starting in 3 seconds...");
    delay(3000);

    sendMorseMessage(message);
    Serial.println("Transmission complete!");
    Serial.println("Type next message:");
  }
}

void sendMorseMessage(String msg) {
  msg.toUpperCase();

  for (int i = 0; i < msg.length(); i++) {
    char c = msg[i];

    if (c == ' ') {
      Serial.println("  [SPACE]");
      delay(WORD_GAP);

    } else if (c >= 'A' && c <= 'Z') {
      const char* code = morseTable[c - 'A'];
      Serial.print("  "); Serial.print(c);
      Serial.print(" → "); Serial.println(code);
      sendMorseLetter(code);
      delay(LETTER_GAP);
    }
  }

  Serial.println("  [SENDING END MARKER]");
  sendEndMarker();
  Serial.println("  [END MARKER DONE]");
}

void sendMorseLetter(const char* code) {
  for (int i = 0; code[i] != '\0'; i++) {
    if      (code[i] == '.') fireLaser(DOT_DURATION);
    else if (code[i] == '-') fireLaser(DASH_DURATION);
    // Gap between symbols (not after last one)
    if (code[i + 1] != '\0') delay(SYMBOL_GAP);
  }
}

void fireLaser(int duration) {
  digitalWrite(LASER_PIN, HIGH);
  delay(duration);
  digitalWrite(LASER_PIN, LOW);
}

void warmUpLaser() {
  for (int i = 0; i < 3; i++) {
    digitalWrite(LASER_PIN, HIGH); delay(200);
    digitalWrite(LASER_PIN, LOW);  delay(300);
  }
  Serial.println("Laser ready!");
}

// Single 4000ms pulse — impossible to confuse with dash(1500ms)
void sendEndMarker() {
  digitalWrite(LASER_PIN, HIGH);
  delay(4000);
  digitalWrite(LASER_PIN, LOW);
  delay(500);
}