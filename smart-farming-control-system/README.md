# Smart Farming Control System (LabVIEW IEMS)

A LabVIEW-based Indoor Environmental Management System (IEMS) for vertical farming that simulates sensor physics and signal conditioning, applies four-state Chase Logic with hysteresis deadbands, drives PWM LED grow lights, and exports batch data to CSV.

## System Architecture & Modules
- **Crop Profiles & HMI Control (`Untitled 1.vi`)** — Provides a `Crop Selector` with default setpoints and growth durations for **Lettuce** (`35` days), **Tomato** (`75` days), and **Basil** (`28` days), along with `Start`, `Stop`, `Reset`, and `Shut Down System` controls, live gauges/LEDs, and a `Trend History` tab.
- **Sensor Physics & Formula Nodes (`Untitled 1.vi`)** — Models realistic environmental drift, noise, and hardware clamps using C-based Formula Nodes, including an NTC thermistor voltage-divider/ADC model (`R0 = 10000.0 Ohm`, `T0 = 298.15 K`, `beta = 3950.0`, `Vcc = 5.0 V`, `10k Ohm` resistor, `+-0.03 V` noise, clamped to `10.0 C`–`35.0 C`) and a four-state Chase Logic template for Relative Humidity (`20.0%`–`90.0%` clamp, `+-10.0%` deadband), Soil Moisture, CO2, Light Intensity, and pH.
- **Dynamic PWM Lighting & Batch Logging (`Untitled 1.vi`)** — Scales target light intensity (`0`–`30,000 lux`) and deficits into a dynamic duty cycle driving a Point-by-Point square-wave generator instead of binary ON/OFF switching, and runs a three-frame batch completion sequence that logs six parameters and loop count to CSV.

## Key Assumptions & Implementation Details
- Built and simulated in **LabVIEW** (`EE034-4-2-SNA` assignment) using nested `While Loop`, `Case Structure`, and `Event Structure` blocks, shift registers for state/time tracking, and a `Flat Sequence Structure` at batch completion.
- Uses hysteresis deadbands (e.g., `+-10.0%` for humidity, `+-2.0 C` for temperature, `+-1500 lux` for lighting) and calibrated noise amplitudes to prevent actuator chattering and false state transitions.
- Clears the `Sensor Trend` waveform chart via an Event Structure when switching the selected parameter (`Select Parameter to View`) so series do not mix.
