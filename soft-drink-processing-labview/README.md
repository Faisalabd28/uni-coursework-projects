# Soft Drink Processing via LabVIEW

A LabVIEW simulation and monitoring application modeling a carbonated soft drink manufacturing line across batch execution, material cost tracking, run logging, and browser-based monitoring.

## System Architecture & Modules
- **Main Production Engine (`Main_program.vi`)** — Runs a continuous while loop with a 4-frame sequence and stage counter (0 to 14) covering input validation, filling, mixing, heating, cooling, carbonation, container deduction, and emergency stop handling across the Production Line, Materials & Prices, and Production Run Report tabs.
- **Input Validation SubVI (`logic gates.vi`)** — Validates batch count (1–20) and start state logic before allowing production stages to execute.
- **Shared State & Globals (`Global values.vi`)** — Maintains shared variables across loops and VIs including stage counter, event ID, run ID, and accumulated refill costs.
- **Run Logging SubVI (`excel.vi`)** — Formats and appends completed run records to `Production Run Log.csv` and reads the log back into the front panel table.

## Key Assumptions & Implementation Details
- Built and simulated in **LabVIEW** as a software simulation with `1000 ms` loop/stage delays, dynamic batch-scaled deductions, and automatic tank refills when levels reach zero or below.
- Tracks eight materials/stocks (Water, Sugar, Vida Flavour, Kinza Flavour, Citric Acid, CO2, Bottles, and Cans) with live percentage levels, price updates on refill, and refill cost statistics (mean, standard deviation, variance, max, min, count, and total).
- Supports remote front panel viewing via LabVIEW's Web Publishing Tool over the same network.
