/*
 * DIAVAL Music Frequency Analyzer
 * ================================
 * Play music through the exciter and watch the frequencies!
 * 
 * Wiring: Same as before (piezo on A0, 1M resistor to GND)
 * 
 * Open Serial Monitor at 115200 baud
 * Then play music through your laptop → amp → exciter
 */

#include "arduinoFFT.h"

// FFT Settings
#define SAMPLES 128
#define SAMPLING_FREQ 2048

double vReal[SAMPLES];
double vImag[SAMPLES];
ArduinoFFT<double> FFT = ArduinoFFT<double>(vReal, vImag, SAMPLES, SAMPLING_FREQ);

unsigned long samplingPeriod;
unsigned long lastUpdate = 0;
int updateInterval = 100; // Update every 100ms

void setup() {
  Serial.begin(115200);
  samplingPeriod = round(1000000.0 / SAMPLING_FREQ);
  
  Serial.println();
  Serial.println("=====================================");
  Serial.println("   DIAVAL MUSIC FREQUENCY ANALYZER");
  Serial.println("=====================================");
  Serial.println();
  Serial.println("Play music through the exciter!");
  Serial.println("Watch the frequencies dance...");
  Serial.println();
  delay(1000);
}

void loop() {
  // Collect samples
  for (int i = 0; i < SAMPLES; i++) {
    unsigned long startMicros = micros();
    vReal[i] = analogRead(A0);
    vImag[i] = 0;
    while (micros() - startMicros < samplingPeriod) {
      // wait
    }
  }
  
  // FFT magic
  FFT.windowing(FFT_WIN_TYP_HAMMING, FFT_FORWARD);
  FFT.compute(FFT_FORWARD);
  FFT.complexToMagnitude();
  
  // Find peak frequency
  double peakFreq = 0;
  double peakMag = 0;
  
  for (int i = 2; i < (SAMPLES / 2); i++) {
    double freq = (i * SAMPLING_FREQ) / SAMPLES;
    if (vReal[i] > peakMag && vReal[i] > 10) { // threshold
      peakMag = vReal[i];
      peakFreq = freq;
    }
  }
  
  // Display
  if (millis() - lastUpdate > updateInterval) {
    lastUpdate = millis();
    
    if (peakMag > 10) {
      // Show frequency
      Serial.print(getNoteName(peakFreq));
      Serial.print("\t");
      Serial.print(peakFreq, 0);
      Serial.print(" Hz\t");
      
      // Visual bar
      int barLen = map(constrain(peakMag, 0, 1000), 0, 1000, 0, 40);
      Serial.print("|");
      for (int i = 0; i < barLen; i++) {
        Serial.print("█");
      }
      for (int i = barLen; i < 40; i++) {
        Serial.print(" ");
      }
      Serial.print("|");
      
      Serial.println();
    } else {
      Serial.println("...\t\t(quiet)");
    }
  }
}

// Convert frequency to musical note name
String getNoteName(double freq) {
  if (freq < 30) return "---";
  
  // Note frequencies (A4 = 440Hz)
  const char* notes[] = {"C", "C#", "D", "D#", "E", "F", "F#", "G", "G#", "A", "A#", "B"};
  
  // Calculate which note
  int halfSteps = round(12 * (log(freq / 440.0) / log(2)));
  int noteIndex = ((halfSteps % 12) + 12 + 9) % 12; // A is index 9
  int octave = 4 + (halfSteps + 9) / 12;
  
  if (octave < 0 || octave > 8) return "---";
  
  String result = notes[noteIndex];
  result += octave;
  
  // Pad to 4 chars
  while (result.length() < 4) result += " ";
  return result;
}
