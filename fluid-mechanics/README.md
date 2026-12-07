# Unsteady 2D Flow & Obstacle Visualization Analysis

A MATLAB kinematic simulation study analyzing a 2D time-dependent flow field with and without a rectangular obstacle using velocity vectors, streamlines, pathlines, and streaklines.

## System Architecture & Modules
- **Undisturbed Flow Simulation (`nob.m`)** — Computes the 2D time-dependent base velocity field combining steady strain and oscillatory rotation across the domain (-2 to 2 in x and y) and generates evolution plots without an obstacle.
- **Obstacle Flow Simulation (`ob.m`)** — Applies a radial Gaussian disturbance function to model velocity attenuation and lateral deflection around a stationary 0.3 x 0.3 obstacle, generating disturbed velocity, streamline, pathline, and streakline plots.
- **Flow Visualization Outputs** — Produces vector contour maps and comparative plots for instantaneous velocity fields, streamlines, particle pathlines, and continuous tracer streaklines over time.

## Key Assumptions & Implementation Details
- Built and simulated in **MATLAB** using a kinematic disturbance model rather than solving full Navier-Stokes equations.
- Evaluates periodic flow over a 3-second window with angular frequency pi/2 rad/s, off-center stagnation point (-0.8, 0.9), and obstacle centered at (0.7, -0.1).
- Preserves the stagnation point position while capturing side acceleration, downstream wake deceleration, and divergence between streamlines, pathlines, and streaklines in unsteady flow.
