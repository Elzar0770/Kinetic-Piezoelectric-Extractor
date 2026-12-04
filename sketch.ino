// Kinetic Piezoelectric Extractor — модель для Wokwi (Arduino Uno)
const float M     = 0.001;     // масса балки, кг
const float C     = 50e-9;     // ёмкость пьезоэлемента, Ф
const float FN    = 60.0;      // собственная частота балки, Гц
const float ZM    = 0.01;      // механическое демпфирование
const float ZMAX  = 0.03;      // макс. электрическое демпфирование
const float CS    = 100e-6;    // ёмкость накопителя, Ф
const float V_ON  = 2.5;       // напряжение включения датчика, В
const float DT    = 0.2;       // шаг времени, с (delay 200 мс)
const int PIN_F = A0;
const int PIN_Y = A1;
const int PIN_R = A2;
const int LED_STANDBY = 8;     // красный
const int LED_ACTIVE  = 9;     // зелёный
float energy = 0.0;            // энергия в накопителе, Дж
// Мощность в Вт
float calcPower(float f, float R, float Y_m) {
  float w  = 2 * PI * f;
  float wn = 2 * PI * FN;
  float r  = w / wn;
  float x  = w * R * C;
  float ze = 2 * ZMAX * x / (1 + x * x);
  float z  = ZM + ze;
  float den = sqrt(pow(1 - r * r, 2) + pow(2 * z * r, 2));
  float Z  = Y_m * r * r / den;
  return ze * M * wn * pow(w * Z, 2);
}
void setup() {
  Serial.begin(9600);
  pinMode(LED_STANDBY, OUTPUT);
  pinMode(LED_ACTIVE, OUTPUT);
  Serial.println("Kinetic Piezo Extractor: старт");
}
void loop() {
  float f = 1.0 + 299.0 * analogRead(PIN_F) / 1023.0;
  float Y = (0.01 + 0.49 * analogRead(PIN_Y) / 1023.0) * 1e-3;  // мм -> м
  float R = pow(10, 2 + 4.0 * analogRead(PIN_R) / 1023.0);
  float P = calcPower(f, R, Y);          // Вт
  energy += P * DT;                      // накапливаем энергию
  // Накопитель: V = sqrt(2E/C), ограничим 5 В стабилитроном
  float V = sqrt(2.0 * energy / CS);
  if (V > 5.0) {
    V = 5.0;
    energy = 0.5 * CS * V * V;
  }
  // Датчик потребляет энергию, когда активен
  bool active = V >= V_ON;
  if (active) {
    energy -= 200e-6 * DT;               // нагрузка датчика 200 мкВт
    if (energy < 0) energy = 0;
    V = sqrt(2.0 * energy / CS);
  }
  digitalWrite(LED_ACTIVE, active ? HIGH : LOW);
  digitalWrite(LED_STANDBY, active ? LOW : HIGH);
  Serial.print("Stored energy voltage: ");
  Serial.print(V, 2);
  Serial.println(" V");
  Serial.println(active ? "Energy OK" : "Not enough stored energy");
  Serial.println(active ? "Sensor: ACTIVE" : "Sensor: STANDBY");
  Serial.println("---------------------------");
  delay(200);
}
