# ESP32 FFT Chromatic Tuner

A chromatic tuner built on an ESP32 that listens through a MAX9814
microphone, runs an FFT to find the dominant frequency, and maps it to
the nearest musical note, its cent, and how many cents sharp or flat it is. I built it for my viola. 

## Why I Built This

I have been playing viola and been apart of several orchestras for around 7 years. I also have an interest in different parts of electrical engineering. So I built something that combined the two. I first built a Arduino metronome but noticed that many metronomes have a tuning feature as well, so therefore I decided to make a tuner as well. I had to learn about FFT, audio processing, and how to deal with real, noisy audio. 

### Known Limitation
The octave can briefly flicker for a split second during a bow change, when the fundamental dips and a harmonic wins. 

## Features
- Detects pitch from a live microphone signal
- Displays note name, octave, and cents sharp or flat
- Parabolic interpolation between FFT bins for sub-bin frequency accuracy
- Fundamental selection to reduce octave errors from strong harmonics
- Tested from C3 (130.81 Hz) to A5 (880 Hz), the range of a viola's open strings and beyond


## Hardware
| Component | Purpose |
| ------------------------------------- | ---------------------------------------------------------------- |
| ESP32 DevKit | Main microcontroller; runs the signal processing |
| MAX9814 microphone amplifier module | Captures audio through an electret microphone with automatic gain control (AGC) |
| Serial Monitor| Displays the detected note, octave, and cents deviation |
| Breadboard and jumper wires | Component connections |

## Software
- Arduino IDE with the Espressif ESP32 board package
- arduinoFFT library

## Future Improvements
- Amplitude gate and octave persistence filter to suppress bow-change flicker (planned v1.1, to be measured before and after)
- Autocorrelation or YIN as a second detector, compared against the FFT version on the same test data
- A display, so it works as a standalone device
- A custom PCB designed in KiCad
