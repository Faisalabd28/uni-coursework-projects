# Laptop Repair Services Management System (LRSMS)

A role-based, menu-driven command-line application built in Python for managing laptop repair shop operations using local JSON and text file storage.

## System Architecture & Modules
* `login.py` — Handles initial admin setup (`login.json`), 3-attempt login authentication, and role-based routing (`1` Admin, `2` Technician, `3` Receptionist, `4` Customer).
* `admin.py` — Registers and deletes staff (`login.json`, `employee.json`), views staff roles, updates staff experience/job titles, updates admin password, generates monthly reports (feedbacks, total income, service count from `receipt.json`), and manages services (`service.txt`).
* `receptionist.py` — Checks/completes employee profile details (`employee.json`), registers new customers and assigns services/urgency fees (`customer_details.json`, `orders.json`, `login.json`), accepts payments and generates receipts (`receipt.json`, `orders.json`), views customer feedback, and updates employee profiles.
* `technician.py` — Views all service orders (`orders.json`), starts unassigned/pending services with completion notes and collection dates, marks services completed with timestamps and completion descriptions, and updates technician profiles across records.
* `customer.py` — Allows customers with `Not started` orders to switch services or urgency levels (`service.txt`, `orders.json`), view order status/collection date/fees/receipt status, submit feedback on completed/paid orders (`receipt.json`), and update customer profile details.

## Key Assumptions & Data Storage
* Plain text and JSON files (`service.txt`, `login.json`, `employee.json`, `customer_details.json`, `orders.json`, `receipt.json`) store application data locally without external databases.
* Each customer manages one active repair request at a time with fixed normal/urgent fees per service.
* Unique usernames identify users across records, with a 3-attempt login limit and role-restricted menus.
