# Multi-Function Arithmetic Logic Unit (ALU)

A combinational digital logic Arithmetic Logic Unit (ALU) designed and simulated in Logisim Evolution using discrete logic gates and a multiplexer control unit.

## System Architecture & Modules
- **Individual Arithmetic Sub-Modules (`.circ`)** — Gate-level combinational circuits built from basic logic gates (`AND`, `OR`, `NOT`, etc.) that evaluate algebraic equations on two 2-bit binary inputs (`A` and `B`, values `0`–`3`), round results to the nearest integer, and drive three 7-segment displays (hundreds, tens, and ones/units).
- **BCD & 7-Segment Display Logic** — Converts computed outputs into 3-digit decimal values and decodes each digit (`0`–`9`) into segment signals (`a`–`g`) for display.
- **Central Control Unit (MUX)** — Uses selector lines to route one selected module output at a time to the display stage, preventing signal collisions across operations.
- **Integrated ALU (`Project.circ` / `Project.zip`)** — Combines the individual arithmetic modules, control logic, and display outputs into a single selectable multi-function ALU.

## Key Assumptions & Implementation Details
- Built and simulated in **Logisim Evolution** using discrete logic gates for the individual mathematical modules rather than specialized arithmetic ICs.
- Each module takes two 2-bit binary inputs (`16` total input combinations) and outputs a rounded 3-digit integer (`000`–`999` range across three 7-segment displays).
- A single central multiplexer control unit activates one mathematical operation path at a time.
