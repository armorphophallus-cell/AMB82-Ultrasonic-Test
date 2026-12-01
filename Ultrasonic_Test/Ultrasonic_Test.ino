// AMB82-MINI + RCWL-9610A in GPIO mode. Serial: 115200 baud.
const uint8_t TRIG_PIN = 2; // AMB_D2 / PF_7
const uint8_t ECHO_PIN = 1; // AMB_D1 / PF_6
const unsigned long INTERVAL_MS = 250;
const unsigned long ECHO_TIMEOUT_US = 40000;
unsigned long lastMeasurement = 0;

void setup() {
  Serial.begin(115200);
  pinMode(TRIG_PIN, OUTPUT);
  digitalWrite(TRIG_PIN, LOW);
  pinMode(ECHO_PIN, INPUT);
  Serial.println("millis_ms,echo_us,distance_cm,status");
}

void loop() {
  const unsigned long now = millis();
  if ((unsigned long)(now - lastMeasurement) < INTERVAL_MS) return;
  lastMeasurement = now;

  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(12);
  digitalWrite(TRIG_PIN, LOW);
  const unsigned long echo = pulseIn(ECHO_PIN, HIGH, ECHO_TIMEOUT_US);
  Serial.print(now);
  Serial.print(',');
  Serial.print(echo);
  Serial.print(',');
  if (echo == 0) {
    Serial.println(",NO_ECHO_TIMEOUT");
  } else {
    const float cm = echo * 0.0343f / 2.0f;
    Serial.print(cm, 2);
    Serial.print(',');
    Serial.println((cm < 2.0f || cm > 400.0f) ? "OUT_OF_RANGE" : "OK");
  }
}
