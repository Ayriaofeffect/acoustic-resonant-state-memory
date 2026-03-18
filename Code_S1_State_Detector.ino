/*
 * ACOUSTIC RESONANT STATE MEMORY
 * Frequency Detection for Resonant State Demonstration
 * 
 * This code detects WHICH resonant mode the guitar body is in,
 * identifying distinct stable states via FFT analysis.
 * 
 * System Components:
 *   Guitar Body     = Resonant cavity
 *   Harmonic Modes  = Distinct memory states
 *   Exciter         = State write mechanism (control input)
 *   Piezo           = State readout (sensor)
 *   Arduino + FFT   = State classification
 * 
 * Author: Pei Miller
 * Date: December 30, 2025
 * Updated: March 17, 2026
 */

#include "arduinoFFT.h"

// FFT Settings
#define SAMPLES 128           // Must be power of 2
#define SAMPLING_FREQ 2000    // Hz - sufficient for guitar frequencies

// Pin Setup
const int piezoPin = A0;

// FFT objects
double vReal[SAMPLES];
double vImag[SAMPLES];
ArduinoFFT<double> FFT = ArduinoFFT<double>(vReal, vImag, SAMPLES, SAMPLING_FREQ);

// State Detection - calibrated March 17, 2026
// Current tuning: 160 / 96 / 160 / missing / 192 / 320
#define MODE_A_MIN 88
#define MODE_A_MAX 104
#define MODE_B_MIN 150
#define MODE_B_MAX 170
#define MODE_C_MIN 185
#define MODE_C_MAX 200

String currentState = "IDLE";
String previousState = "IDLE";
unsigned long stateStartTime = 0;

void setup() {
  Serial.begin(115200);
  analogReference(DEFAULT);
  
  Serial.println("================================");
  Serial.println("ACOUSTIC RESONANT STATE MEMORY");
  Serial.println("Resonant State Detector");
  Serial.println("================================");
  Serial.println("States:");
  Serial.println("  MODE_A: Fundamental (~80Hz)");
  Serial.println("  MODE_B: 2nd Harmonic (~160Hz)");
  Serial.println("  MODE_C: 3rd Mode (~192Hz)");
  Serial.println("  IDLE: No resonance detected");
  Serial.println("================================");
  Serial.println("");
}

void loop() {
  // STEP 1: Sample the piezo
  for (int i = 0; i < SAMPLES; i++) {
    unsigned long startMicros = micros();
    vReal[i] = analogRead(piezoPin);
    vImag[i] = 0;
    // Wait for next sample time
    while (micros() - startMicros < (1000000 / SAMPLING_FREQ)) {}
  }
  
  // STEP 2: Run FFT
  FFT.windowing(FFTWindow::Hamming, FFTDirection::Forward);
  FFT.compute(FFTDirection::Forward);
  FFT.complexToMagnitude();
  
  // STEP 3: Find dominant frequency
  double peakFreq = 0;
  double peakMag = 0;
  
  // Skip bin 0 (DC offset) and very low frequencies
for (int i = 2; i < (SAMPLES / 2); i++) {
    double freq = (i * SAMPLING_FREQ) / SAMPLES;
    if (vReal[i] > peakMag && vReal[i] > 300) { // threshold to ignore noise
      peakMag = vReal[i];
      peakFreq = freq;
    }
  }
  
  // STEP 4: Determine STATE from frequency
  previousState = currentState;
  
  if (peakMag < 300) {
    currentState = "IDLE";
  }
  else if (peakFreq >= MODE_A_MIN && peakFreq <= MODE_A_MAX) {
    currentState = "MODE_A";
  }
  else if (peakFreq >= MODE_B_MIN && peakFreq <= MODE_B_MAX) {
    currentState = "MODE_B";
  }
  else if (peakFreq >= MODE_C_MIN && peakFreq <= MODE_C_MAX) {
    currentState = "MODE_C";
  }
  else {
    currentState = "UNKNOWN";
  }
  
  // STEP 5: Report state changes
  if (currentState != previousState) {
    stateStartTime = millis();
    Serial.println("");
    Serial.println(">>> STATE TRANSITION <<<");
    Serial.print("    ");
    Serial.print(previousState);
    Serial.print(" -> ");
    Serial.println(currentState);
    Serial.print("    Frequency: ");
    Serial.print(peakFreq);
    Serial.println(" Hz");
    Serial.print("    Magnitude: ");
    Serial.println(peakMag);
    Serial.println("");
  }
  
  // Continuous monitoring (every 500ms)
  static unsigned long lastPrint = 0;
  if (millis() - lastPrint > 500 && peakMag > 300) {
    lastPrint = millis();
    Serial.print("[");
    Serial.print(currentState);
    Serial.print("] ");
    Serial.print(peakFreq, 1);
    Serial.print(" Hz | Duration: ");
    Serial.print((millis() - stateStartTime) / 1000.0, 1);
    Serial.println("s");
  }
  
  delay(50);
}
