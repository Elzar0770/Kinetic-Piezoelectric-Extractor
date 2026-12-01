
// KINETIC PIEZOELECTRIC EXTRACTOR
// Arduino Uno + Wokwi

// Mechanical parameters
const float M = 0.001;
const float C = 50e-9;
const float FN = 60.0;
const float ZM = 0.01;
const float ZMAX = 0.03;

// Energy storage
const float CS = 100e-6;
const float V_ON = 2.5;
const float DT = 0.2;

// Joystick inputs
const int PIN_F = A0;
const int PIN_Y = A1;
const int PIN_R = A2;

// LEDs
const int LED_STANDBY = 8;
const int LED_ACTIVE = 9;

float energy = 0.0;

// Calculate generated power
float calcPower(float f, float R, float Y_m) {
  float w = 2.0 * PI * f;
  float wn = 2.0 * PI * FN;

  float r = w / wn;
  float x = w * R * C;

  float ze = 2.0 * ZMAX * x / (1.0 + x * x);
  float z = ZM + ze;

  float den = sqrt(
    pow(1.0 - r * r, 2) +
    pow(2.0 * z * r, 2)
  );

  float Z = Y_m * r * r / den;

  return ze * M * wn * pow(w * Z, 2);
}

void setup() {
  Serial.begin(9600);

  pinMode(LED_STANDBY, OUTPUT);
  pinMode(LED_ACTIVE, OUTPUT);

  // Start in standby mode
  digitalWrite(LED_STANDBY, HIGH);
  digitalWrite(LED_ACTIVE, LOW);

  Serial.println("================================");
  Serial.println("KINETIC PIEZOELECTRIC EXTRACTOR");
  Serial.println("System started!");
  Serial.println("================================");
}

void loop() {

  // Read joystick values
  float f = 1.0 + 299.0 * analogRead(PIN_F) / 1023.0;

  float Y = (0.01 + 0.49 *
    analogRead(PIN_Y) / 1023.0) * 1e-3;

  float R = pow(
    10.0,
    2.0 + 4.0 * analogRead(PIN_R) / 1023.0
  );

  // Calculate power
  float P = calcPower(f, R, Y);

  // Store generated energy
  energy += P * DT;

  // Calculate capacitor voltage
  float V = sqrt(2.0 * energy / CS);

  // Maximum voltage protection
  if (V > 5.0) {
    V = 5.0;
    energy = 0.5 * CS * V * V;
  }

  // Sensor activation
  bool active = (V >= V_ON);

  if (active) {
    // Sensor consumes 200 microwatts
    energy -= 200e-6 * DT;

    if (energy < 0) {
      energy = 0;
    }

    V = sqrt(2.0 * energy / CS);
  }

  // LED control
  if (active) {
    digitalWrite(LED_ACTIVE, HIGH);
    digitalWrite(LED_STANDBY, LOW);
  } else {
    digitalWrite(LED_ACTIVE, LOW);
    digitalWrite(LED_STANDBY, HIGH);
  }

  // Serial Monitor information
  Serial.println("-----------------------------");

  Serial.print("Frequency: ");
  Serial.print(f, 1);
  Serial.println(" Hz");

  Serial.print("Amplitude: ");
  Serial.print(Y * 1000.0, 3);
  Serial.println(" mm");

  Serial.print("Resistance: ");
  Serial.print(R, 0);
  Serial.println(" Ohm");

  Serial.print("Generated power: ");
  Serial.print(P * 1000000.0, 4);
  Serial.println(" uW");

  Serial.print("Stored voltage: ");
  Serial.print(V, 2);
  Serial.println(" V");

  Serial.println(active ?
    "Sensor: ACTIVE" :
    "Sensor: STANDBY");

  delay(200);
}
