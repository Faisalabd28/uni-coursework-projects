# Engineering Lab Inventory Management System (ELIMS)

A modular, menu-driven command-line application written in ANSI C for managing university engineering laboratory equipment, components, raw materials, borrowing transactions, and maintenance reports using plain-text CSV file storage.

## System Architecture & Modules
* main.c - Program entry point that launches the central navigation loop (mainMenu).
* equipment.c / equipment.h - Manages laboratory equipment (EQxxx) and tools (TLxxx) in equipment.txt with auto-incremented IDs, duplicate name validation, CRUD operations, and low-stock / maintenance flag alerts.
* components_material.c / inventory.h - Manages electronic components (CPxxx) and raw materials (MTxxx) in components_materials.txt using dynamic arrays, linked lists, persistent ID counters (id_counter.txt), and startup low-stock alerts.
* checkout.c / checkout.h - Handles returnable item borrowing (EQ, TL, CP) and consumable material usage (MT) in borrowing.txt (Txxx), tracks ongoing/overdue items with date-based late penalty calculation, and updates stock or maintenance counts based on return condition (Good/Poor).
* interface.c / interface.h - Implements the top-level menu router and generates console summaries for normal activity (overdue borrows, ongoing checkouts, all-time borrowing frequency) and maintenance reports (items returned in poor condition).

## Build & Run
gcc main.c equipment.c components_material.c checkout.c interface.c -o elims
./elims

## Key Assumptions & Data Storage
* All records persist locally in comma-separated text files (equipment.txt, components_materials.txt, id_counter.txt, borrowing.txt).
* Item prefixes enforce transaction rules: MTxxx items are logged permanently as consumed (Used), while EQxxx, TLxxx, and CPxxx items follow borrow-and-return workflows.
* Items returned in Poor condition are routed to the maintenance counter rather than returned to available stock.
