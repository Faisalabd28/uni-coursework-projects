# Discrete-Time System & Z-Transform Analysis

A MATLAB simulation study designing a three-tone signal and analyzing a second-order recursive discrete-time system via time response, FFT spectra, impulse/step responses, frequency response, and pole-zero stability.

## System Architecture & Modules
- **Signal Generation & Sampling (`clean_version.m`)** — Synthesizes a three-tone continuous-time reference (`792 Hz`, `3500 Hz`, and `12000 Hz`) and samples it at `48 kHz` (`480` samples over `10 ms`) above the `24 kHz` Nyquist rate.
- **System & Stability Model (`clean_version.m`)** — Defines the second-order difference equation (`A1 = 0.6`, `A2 = -0.3`, `A3 = 0.4`), builds the Z-domain transfer function `H(z)`, and checks BIBO stability from the denominator roots (`poles = 0.3 +- 0.4583i`, magnitude `~0.547`, zero at `-0.4`).
- **Time, Spectral & Frequency Analysis (`clean_version.m`)** — Computes output `y(n)` via `filter()`, compares `4096`-point FFT spectra, evaluates impulse (`100` samples) and step (`100` samples) responses, and plots magnitude/phase response on the unit circle alongside a manual pole-zero plot.

## Key Assumptions & Implementation Details
- Built and simulated in **MATLAB** assuming zero initial conditions and a `10 ms` input/output window.
- Evaluates frequency response (`0` to `24 kHz`) and pole-zero placement directly from numerator/denominator coefficients without relying on `freqz` or `zplane`.
- Shows low-pass-tilted shelving amplification (`~+6 dB` at `792 Hz` and `3500 Hz`, `+1.34 dB` at `12000 Hz`) with decaying oscillations in time responses.
