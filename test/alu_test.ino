// Exhaustive test for the simulated 4-bit ALU (V0.4).
// Drives all 1,024 input combinations and prints what the circuit returns.
// The Arduino does not know the correct answers. check_results.py compares
// this log with a separate model.
// Each line: s1,s0,a,b,y,carry,overflow (a, b and y in decimal, 0 to 15)

const byte A_PINS[4] = {10, 11, 12, 13};  // A0..A3, bit 0 first
const byte B_PINS[4] = {6, 7, 8, 9};      // B0..B3
const byte S1_PIN = 5;
const byte S0_PIN = 4;
const byte Y_PINS[4] = {A3, A2, A1, A0};  // Y0..Y3
const byte OVERFLOW_PIN = 3;
const byte CARRY_PIN = 2;
const int SETTLE_MS = 5;

void writeNibble(const byte pins[], byte value) {
  for (byte i = 0; i < 4; i++) digitalWrite(pins[i], bitRead(value, i));
}

byte readNibble(const byte pins[]) {
  byte value = 0;
  for (byte i = 0; i < 4; i++) bitWrite(value, i, digitalRead(pins[i]));
  return value;
}

void setup() {
  for (byte i = 0; i < 4; i++) {
    pinMode(A_PINS[i], OUTPUT);
    pinMode(B_PINS[i], OUTPUT);
    pinMode(Y_PINS[i], INPUT);
  }
  pinMode(S1_PIN, OUTPUT);
  pinMode(S0_PIN, OUTPUT);
  pinMode(CARRY_PIN, INPUT);
  pinMode(OVERFLOW_PIN, INPUT);

  Serial.begin(9600);
  Serial.println("s1,s0,a,b,y,carry,overflow");

  for (byte op = 0; op < 4; op++) {
    digitalWrite(S1_PIN, bitRead(op, 1));
    digitalWrite(S0_PIN, bitRead(op, 0));
    for (byte a = 0; a < 16; a++) {
      writeNibble(A_PINS, a);
      for (byte b = 0; b < 16; b++) {
        writeNibble(B_PINS, b);
        delay(SETTLE_MS);
        Serial.print(bitRead(op, 1));
        Serial.print(',');
        Serial.print(bitRead(op, 0));
        Serial.print(',');
        Serial.print(a);
        Serial.print(',');
        Serial.print(b);
        Serial.print(',');
        Serial.print(readNibble(Y_PINS));
        Serial.print(',');
        Serial.print(digitalRead(CARRY_PIN));
        Serial.print(',');
        Serial.println(digitalRead(OVERFLOW_PIN));
      }
    }
  }
  Serial.println("done");
}

void loop() {}
