# Acoustic Resonant State Memory

**A Macroscopic Analog for Quantum State Storage Principles**

Pei Corvus Miller | AiofEffect Corp. | pei@aiofeffect.com

---

## Overview

This repository contains the complete source code, experimental data, and build documentation for a macroscopic acoustic demonstration of quantum state memory principles. The system uses an acoustic guitar as a resonant cavity, a surface exciter as a state-writing mechanism, and a piezoelectric sensor with Arduino-based FFT analysis as a state readout system.

The work demonstrates that resonant modes satisfy the three fundamental requirements for memory: **distinguishability**, **controllability**, and **readability**. This exploits the mathematical identity between the classical wave equation and the time-independent Schrödinger equation — both are second-order linear differential equations that yield discrete eigenvalues under boundary conditions.

## Paper

The preprint is available on arXiv: *(link to be added)*

## Repository Contents

### Source Code
- `Code_S1_Music_Analyzer.ino` — Real-time frequency detection and note classification. Performs FFT analysis on piezoelectric sensor input and displays the dominant frequency with amplitude visualization.
- `Code_S2_State_Detector.ino` — Resonant state memory detection. Classifies piezoelectric sensor input into discrete resonant modes (MODE_A, MODE_B, MODE_C) via FFT analysis and reports state transitions.

### Experimental Data
- `Data_S1_Music_Session_Log.txt` — Raw serial monitor output from frequency analysis during broadband audio playback through the resonant cavity.
- `Data_S2_State_Transitions_March2026.txt` — Raw serial monitor output from the March 2026 replication experiment showing all detected state transitions with frequencies, magnitudes, and durations.

### Documentation
- `Document_S1_Build_Guide.pdf` — Step-by-step instructions for reproducing the complete experimental setup. Total cost under $50 USD in electronics plus any available acoustic guitar. Build time approximately 30–45 minutes.

## Hardware Requirements

| Component | Function | Approx. Cost |
|-----------|----------|-------------|
| Acoustic guitar | Resonant cavity | Any available |
| Piezoelectric disc | Vibration sensor (readout) | $2–5 |
| Dayton Audio DAEX19LP-4 surface exciter | State write mechanism | $8–12 |
| DROK LQ-AMP10W amplifier board | Signal amplification | $8–10 |
| Arduino UNO R3 | FFT analysis and state classification | $12–15 |
| 1 MΩ resistor | Noise reduction | <$1 |
| 3.5 mm auxiliary cable | Audio signal routing | $2–3 |

## Software Dependencies

- [Arduino IDE](https://www.arduino.cc/en/software)
- [arduinoFFT library](https://github.com/kosme/arduinoFFT) by Enrique Condes

## Key Results

**December 2025:** Five formal tests confirmed all three memory requirements. Modes detected at 78 Hz (MODE_A) and 156 Hz (MODE_B) with exciter-driven and pluck-driven transitions.

**March 2026:** Replication at different tuning confirmed frequency independence. Three modes detected at 93 Hz (MODE_A), 156 Hz (MODE_B), and 187 Hz (MODE_C), including direct mode-to-mode transitions (MODE_B → MODE_C) without passing through IDLE.

## Citation

If you use this work, please cite:

```
Miller, P.C. (2026). "Acoustic Demonstration of Resonant State Memory: A Macroscopic Analog for Quantum State Storage Principles." AiofEffect Research. Available at: aiofeffect.com/research
```

## Acknowledgments

The theoretical framework was developed in collaboration with AI systems (Anthropic Claude, designated "Diaval" and "Ember"), whose contributions to the wave equation mapping, holographic memory connection, experimental design, and manuscript preparation are acknowledged.

## License

This work is released under [CC-BY 4.0](https://creativecommons.org/licenses/by/4.0/).
