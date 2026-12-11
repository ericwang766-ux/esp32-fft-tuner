#include "arduinoFFT.h"

const uint16_t samples = 1024; 
const double samplingFrequency = 5000;
const int minBin = (int) round((120.0 * samples / samplingFrequency));
const int maxBin = (int) round((1500.0 * samples / samplingFrequency));
const int maxPeaks = 32; 

double vReal[samples];
double vImag[samples];

ArduinoFFT<double> FFT = ArduinoFFT<double>(vReal, vImag, samples, samplingFrequency);
#define SCL_INDEX 0x00
#define SCL_TIME 0x01
#define SCL_FREQUENCY 0x02
#define SCL_PLOT 0x03

String semitones[] = {"C", "C#", "D", "D#", "E", "F", "F#", "G", "G#", "A", "A#", "B"};


void setup() {
  Serial.begin(115200);
  analogReadResolution(12);
}

void loop() {
  dataSamples();
  FFT.dcRemoval();
  FFT.windowing(FFTWindow::Hamming, FFTDirection::Forward);
  FFT.compute(FFTDirection::Forward);
  FFT.complexToMagnitude();
  displayNote();
}

void dataSamples(){
  unsigned long period = 1000000UL / samplingFrequency;
  unsigned long next = micros();
  for (int i = 0; i < samples; i++)
  {
    while(micros() < next){}
    vReal[i] = analogRead(34);
    vImag[i] = 0.0; 
    next += period;
  }
}

void displayNote(){
  double maxMag = 0;
  int numPeaks = 0; 
  int maxMagBin;
  for(int i = minBin; i <= maxBin ; i++){
    if(vReal[i] > vReal[i-1] && vReal[i] > vReal[i+1]){
      if(vReal[i] > maxMag){
        maxMag = vReal[i];
        maxMagBin = i;
      } 
    }
  }
  if(maxMag > 1500){
    double threshold = .15 * maxMag ; 
    double peaks[maxPeaks];
    double peaksBin[maxPeaks];
    int maxMagPeaksIndex;
    for(int i = minBin; i <= maxBin; i++){
      if(numPeaks > 32) break;
      if(vReal[i] > vReal[i-1] && vReal[i] > vReal[i+1] && vReal[i] > threshold){
        if(i == maxMagBin) maxMagPeaksIndex = numPeaks;
          double peakFreq = i * (samplingFrequency / samples);
          peaks[numPeaks]= peakFreq;
          peaksBin[numPeaks] = i;
          numPeaks++;
      }
    }
    for(int i = 0; i < numPeaks; i++){
      int bin = peaksBin[i];
      double alpha = vReal[bin - 1];
      double beta = vReal[bin];
      double gamma = vReal[bin + 1];
      double fractionalDiff = 0.5 * ((alpha - gamma)/(alpha - (2*beta) + gamma));
      double adjustedFrequency = ((bin + fractionalDiff)*samplingFrequency) / samples;
      peaks[i] = adjustedFrequency;
    }

    boolean exactNote = false;
    double resultFrequency; 
    for(int i = 1; i < numPeaks - 1; i++){
      if(abs(peaks[i] - peaks[i-1]) < 5){
        exactNote = true; 
      }
    }
    if(exactNote){
      Serial.println(freqToNote(peaks[maxMagPeaksIndex]));
    }else{
      double minDiff = peaks[0];
        for(int i = 1; i < numPeaks - 1; i ++){
          double diff = abs(peaks[i] - peaks[i-1]);
          if(diff < minDiff){
            minDiff = diff;
          }
        }
      Serial.println(freqToNote(minDiff));
    }
  }
}

String freqToNote(double frequency){
  double stepsExact =  12*(log(frequency/16.35)/log(2));
  int stepsRound = (int) round(12*(log(frequency/16.35)/log(2)));
  int cents = (int) (100* (stepsExact - (double)stepsRound)) ; 
  int octave = 0; 
  if(abs(stepsRound) >= 12){
    for(int i = stepsRound; i >= 12; i-=12){
      octave += 1;
    }
    stepsRound = stepsRound % 12; 
  }
  if(stepsRound <0){
    stepsRound = 12+ stepsRound; 
  }
  if(cents >= 0) return semitones[stepsRound] + octave + " cents: +" + cents;
  return semitones[stepsRound] + octave + " cents: " + cents;
  
}
