// === MPX10DP - Lectura con detección automática de polaridad y calibración real ===
// Usa calibración obtenida de tus mediciones:
// slope = 0.00575 V/kPa
// offset = 0.00340 V

const int pinP = A0;   // salida +
const int pinN = A1;   // salida -
const int N = 512;     // oversampling para estabilidad
const float Vcc = 5.0;
const float ADC_RES = 1023.0;

// Coeficientes calibrados con tus datos
const float slope = 0.00575;  // V/kPa
const float offset = 0.00340; // V

float offset_auto = 0.0;
int signFactor = 1;

void setup() {
  Serial.begin(115200);
  delay(300);

  Serial.println("\nCalibrando (detección de polaridad)...");
  Serial.println("No aplicar presión durante 3 segundos.");
  delay(200);

  unsigned long sumP = 0, sumN = 0, count = 0;
  unsigned long t0 = millis();

  while (millis() - t0 < 3000) {
    sumP += analogRead(pinP);
    sumN += analogRead(pinN);
    count++;
    delayMicroseconds(300);
  }

  float avgP = sumP / (float)count;
  float avgN = sumN / (float)count;

  float diffCounts = avgP - avgN;
  float diffV = (diffCounts / ADC_RES) * Vcc;

  // Detectar polaridad
  signFactor = (diffV < 0) ? -1 : 1;

  // Guardar offset de arranque
  offset_auto = diffV * signFactor;

  Serial.print("Offset_auto: "); Serial.println(offset_auto, 6);
  Serial.print("signFactor: "); Serial.println(signFactor);
  Serial.println("Listo!\n");
}

void loop() {
  unsigned long sumP = 0, sumN = 0;

  for (int i = 0; i < N; i++) {
    sumP += analogRead(pinP);
    sumN += analogRead(pinN);
  }

  float avgP = sumP / (float)N;
  float avgN = sumN / (float)N;

  float diffCounts = avgP - avgN;
  float diffV = (diffCounts / ADC_RES) * Vcc;

  float Vcorr = (diffV * signFactor) - offset_auto;

  // Convertir a kPa con tu calibración real
  float pressure_kPa = (Vcorr - offset) / slope;
  if (pressure_kPa < 0) pressure_kPa = 0;

  Serial.print("Voltaje: ");
  Serial.print(Vcorr, 5);
  Serial.print(" V  |  Presion: ");
  Serial.print(pressure_kPa, 3);
  Serial.println(" kPa");

  delay(350);
}