const int PIN_DC = A0; // A0 -> MPX5050GP
const int PIN_AC = A1; // A1 -> Op-Amp Output

// Sampling configuration
const unsigned long SAMPLE_INTERVAL_MS = 10; // 100 Hz sample rate
unsigned long lastSampleTime = 0;

const float V_SUPPLY = 5.0;
const float SENSITIVITY_V_PER_KPA = 0.09; // 90 mV/kPa
const float KPA_TO_MMHG = 7.50062;

// zero references (independent of filter component values)
float vZeroOffset = 0.0;
float acBaseline  = 0.0;

void setup() {
  Serial.begin(9600);
  delay(500);

  // Measure resting DC offset and AC baseline at 0 mmHg (cuff deflated)
  long sumDC = 0;
  long sumAC = 0;
  const int calSamples = 50;

  for (int i = 0; i < calSamples; i++) {
    sumDC += analogRead(PIN_DC);
    sumAC += analogRead(PIN_AC);
    delay(5);
  }

  vZeroOffset = (sumDC / (float)calSamples) * (V_SUPPLY / 1023.0);
  acBaseline  = sumAC / (float)calSamples;
}

void loop() {
  unsigned long now = millis();
  if (now - lastSampleTime >= SAMPLE_INTERVAL_MS) {
    lastSampleTime = now;

    // Read DC Cuff Pressure (A0)
    int rawDC = analogRead(PIN_DC);
    float vDC = rawDC * (V_SUPPLY / 1023.0);
    float pressure_kPa = (vDC - vZeroOffset) / SENSITIVITY_V_PER_KPA;
    float pressure_mmHg = pressure_kPa * KPA_TO_MMHG;
    if (pressure_mmHg < 0.0) pressure_mmHg = 0.0;

    // Read Hardware-Filtered AC Signal (A1) directly
    int rawAC = analogRead(PIN_AC);
    float acCentered = rawAC - acBaseline;

    Serial.print(now);
    Serial.print(",");
    Serial.println(pressure_mmHg, 2);
  }
}