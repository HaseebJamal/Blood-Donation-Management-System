# Blood Donation Management System (C++)

A console-based, file-persisted, multi-user Blood Donation Management System
written in modern C++ (C++17). No external database — all data is stored in
plain delimited text files under `data/`, so the project builds and runs with
nothing but a standard C++ compiler.

## Features

- **Multi-user authentication** — role-based accounts (`Admin` / `Staff`),
  login with 3 attempts, masked password entry, password change/reset.
  A default `admin / admin123` account is created automatically on first run.
- **Donor management (full CRUD)** — add, view, search (by ID / name / blood
  group), update, delete, and record donations. Enforces the standard 56-day
  minimum gap between donations and age eligibility (18–65).
- **Blood request management (full CRUD)** — submit requests with priority
  levels (Normal/Urgent/Critical), search/filter by status or blood group,
  update status, delete, and fulfill requests (automatically deducts units
  from inventory, blocked if stock is insufficient).
- **Blood inventory tracking** — live per-blood-group unit counts across all
  8 standard groups (A+, A-, B+, B-, AB+, AB-, O+, O-), automatically updated
  by donations and fulfilled requests, with low-stock indicators.
- **User management (Admin only)** — create/update/disable/delete staff and
  admin accounts.
- **Reports & statistics** — donor counts by blood group, request counts by
  status, current inventory, and low-stock alerts.

## Project layout

```
blood_donation_system/
├── include/         Header files (class declarations)
├── src/              Implementation files, incl. main.cpp
├── data/             Created automatically; holds the .txt data files
├── Makefile
└── README.md
```

Each entity (User, Donor, BloodRequest) has its own model class plus a
manager class (UserManager, DonorManager, RequestManager, InventoryManager)
that owns file I/O and CRUD logic — the UI layer in `main.cpp` never touches
files directly.

## Build & run

Requires a C++17 compiler (g++ or clang++) and `make`.

```bash
make          # builds ./blood_donation_system
make run      # builds (if needed) and runs it
make clean    # removes the compiled binary
```

Or manually:

```bash
g++ -std=c++17 -Wall -O2 src/*.cpp -o blood_donation_system
./blood_donation_system
```

On first launch, if no users exist yet, a default administrator account is
created and printed to the screen:

```
Username: admin
Password: admin123
```

Log in with this and create real accounts from **User Management**; consider
changing the default password via **Change My Password**.

## Data files

All data lives in `data/` as simple `|`-delimited text files, one record per
line:

- `data/users.txt`
- `data/donors.txt`
- `data/requests.txt`
- `data/inventory.txt`

These are plain text and safe to back up, inspect, or version-control
(aside from the password hashes).

## Notes & limitations

- Password storage uses a simple non-cryptographic hash purely to avoid
  storing plaintext passwords in the demo data files. **This is not
  production-grade security** — a real deployment should use a proper
  password hashing algorithm (bcrypt/argon2/scrypt) and a real database.
- Data files use `|` as a field delimiter; avoid entering `|` characters in
  free-text fields (name, address, etc.).
- Designed and tested on Linux; the masked password prompt also has a
  Windows (`_getch`) code path.
