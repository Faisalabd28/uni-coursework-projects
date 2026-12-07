# Multi-Domain Signal Transformation Simulator

A MATLAB App Designer GUI application for synthesizing composite waveforms, injecting optional Gaussian noise, and visualizing signals across time and transform domains.

## System Architecture & Modules
- **App Initialization & Callbacks (`project.mlapp`)** — Initializes default signal parameters on startup (`startupFcn`), validates positive amplitudes, frequencies, and cycle counts with alert dialogs, and updates plots automatically on UI changes.
- **Dual-Waveform & Noise Synthesis (`project.mlapp`)** — Generates two independent waveforms (Sine, Cosine, Square, Sawtooth) over a dynamically sampled time vector, sums them via superposition, and optionally adds scaled Gaussian noise.
- **Domain Transformation Engine (`project.mlapp`)** — Plots the combined time-domain signal and computes single-sided FFT magnitude, real-axis Laplace transform magnitude, or discrete Z-transform magnitude (at radius `0.95`).

## Key Assumptions & Implementation Details
- Built and simulated in **MATLAB App Designer** using callback-driven real-time plotting across two UI axes (`UIAxes` and `UIAxes_2`).
- Sampling frequency scales dynamically (`20 * max(f1, f2)`), with frequency sliders spanning `0`–`100 Hz` and input validation blocking zero or negative amplitudes, frequencies, or cycle counts.
- Evaluates one selected transformation at a time with `try/catch` error handling to prevent runtime crashes.
