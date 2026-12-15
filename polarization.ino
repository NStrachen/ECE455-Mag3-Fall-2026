
const int POLARIZATION_PIN = 7;
const int SENSING_SHUNT_PIN = 8;
const int STATUS_LED = LED_BUILTIN;

const unsigned long POLARIZATION_TIME = 3000;
const unsigned long WAIT_AFTER_POLARIZATION = 10;
const unsigned long MEASUREMENT_TIME = 5000;

void setup() {
  pinMode(POLARIZATION_PIN, OUTPUT);
  pinMode(SENSING_SHUNT_PIN, OUTPUT);
  pinMode(STATUS_LED, OUTPUT);

  digitalWrite(POLARIZATION_PIN, LOW);
  digitalWrite(SENSING_SHUNT_PIN, HIGH);
  digitalWrite(STATUS_LED, LOW);

  Serial.begin(115200);
  Serial.println("Proton Precession Magnetometer Ready");
  Serial.println("Send 's' to start.");
}

void loop() {
  if (Serial.available() > 0) {
    if (Serial.read() == 's') {
      runPolarizationCycle();
    }
  }
}

void runPolarizationCycle() {

  // 1. Keep sensing coil shunted
  digitalWrite(SENSING_SHUNT_PIN, HIGH);

  // 2. Turn polarization ON
  digitalWrite(POLARIZATION_PIN, HIGH);
  digitalWrite(STATUS_LED, HIGH);
  delay(POLARIZATION_TIME);

  // 3. Turn polarization OFF
  digitalWrite(POLARIZATION_PIN, LOW);
  digitalWrite(STATUS_LED, LOW);

  // 4. Wait 10 ms while sensing coil remains shunted
  delay(WAIT_AFTER_POLARIZATION);

  // 5. Release sensing-coil shunt
  digitalWrite(SENSING_SHUNT_PIN, LOW);

  // 6. Measure for 2 seconds
  delay(MEASUREMENT_TIME);

  // 7. Re-shunt sensing coil for next cycle
  digitalWrite(SENSING_SHUNT_PIN, HIGH);

  Serial.println("Cycle complete. Send 's' to repeat.");
}
