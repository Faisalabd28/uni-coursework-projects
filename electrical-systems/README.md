# DC Shunt Motor Speed Control & Single-Phase Transformer Analysis

A MATLAB/Simulink simulation study analyzing DC shunt motor speed control methods and single-phase transformer equivalent circuit parameters through open-circuit and short-circuit tests.

## System Architecture & Modules
- **DC Shunt Motor Speed Control ** — Simulates a wound-field DC shunt motor in MATLAB/Simulink across three control methods: armature resistance control, field resistance control, and armature voltage control, monitoring speed (RPM), armature current, field current, and armature voltage.
- **Single-Phase Transformer Tests ** — Models a 60 Hz linear transformer in MATLAB/Simulink with RMS and power measurement blocks to run open-circuit (OC) and short-circuit (SC) tests at different voltage levels.
- **Parameter & Loss Analysis** — Extracts core parameters (Rc, Xm) from open-circuit test data and equivalent series parameters (Req, Xeq) from short-circuit test data, comparing simulated results against theoretical block parameters.

## Key Assumptions & Implementation Details
- Built and simulated in **MATLAB/Simulink** in continuous mode (`powergui`) under no-load conditions (`TL = 0`) for the DC motor speed control study.
- Speed in radians per second is converted to RPM using a gain block (`30/pi`), and sinusoidal AC sources use peak amplitude values (`V_rms * sqrt(2)`).
- Core losses are approximated from open-circuit active power and winding copper losses from short-circuit active power, assuming linear impedance across test voltages.
