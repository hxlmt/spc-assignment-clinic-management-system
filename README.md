# TARUMT Clinic Management System

A C++17 console application that connects patient registration, appointment scheduling and queues, consultation records, medicine inventory, billing, and reports.

This is an academic demonstration using in-memory data and simulated payments. It does not connect to a payment gateway or provide clinical decision support.

## Features

| Module | Available operations |
| --- | --- |
| Staff access | Register staff, reject duplicate usernames, validate password length, log in, log out |
| Patients | Register a patient, reject duplicate IC numbers, search by IC/name, update details, list patients |
| Appointments | Book a doctor/time slot, inspect schedules, prevent occupied-slot bookings, reschedule and cancel |
| Queue | List today's pending appointments, call the next patient, track In Progress and Completed visits |
| Consultations | Record a consultation, diagnosis text and optional follow-up date; view patient history |
| Medicine inventory | List, add, search, restock and delete unreferenced medicines; view low-stock and expiry warnings |
| Prescriptions | Add medicines to a consultation, validate quantities and expiry, deduct stock |
| Billing | Generate one invoice per consultation, use prescribed medicines and inventory prices, apply demo patient-category discounts, calculate the configured 6% demo charge |
| Payments | Accept cash with change, reject insufficient/duplicate payments, simulate debit payment, print receipts |
| Reports | Daily paid revenue with unpaid amount shown separately; diagnosis, doctor workload, paid revenue and medicine-usage summaries |

Medicine records referenced by consultations cannot be deleted. Prescriptions cannot be changed after an invoice is generated, keeping invoice details consistent.

## Requirements

- **Windows** with a C++17 compiler, such as MSYS2 UCRT64 `g++`, on PATH.
- No database, web server, third-party C++ package or API key is required.
- **Python 3 is optional** and only needed for the included test scripts.

The source uses the Windows console API. Linux/macOS builds are not supported by this package.

## Build and run

Open a terminal in the repository root:

```bat
build.bat
build\ClinicManagement.exe
```

In PowerShell, use `.\build.bat` and `.\build\ClinicManagement.exe`.

The build script compiles **all eight C++ files**. Building only `main.cpp` will produce unresolved-symbol errors.

Equivalent direct command:

```bat
g++ -std=c++17 main.cpp clinic_shared.cpp input_utils.cpp login_module.cpp patient_module.cpp appointment_queuemanagement.cpp consultation_medicine.cpp billing_report.cpp -o ClinicManagement.exe
```

The VS Code default build task also runs `build.bat`.

An optional CMake configuration is included:

```text
cmake -S . -B cmake-build
cmake --build cmake-build --config Debug
ctest --test-dir cmake-build -C Debug --output-on-failure
```

The g++ batch-script build is the verified build path. The CMake path was not exercised in the test environment.

## Demo login

| Username | Password |
| --- | --- |
| admin | 123456 |
| reception1 | pass123 |

You can also register a local staff account through the login menu. New passwords require at least six characters. Staff registration currently provides access to the same demonstration menus; role-based restrictions are not implemented.

## Suggested walkthrough

1. Log in, then register a patient and note the generated patient ID.
2. Book an appointment for an available doctor and future time slot.
3. On the appointment day, open the queue and call the patient. Its status becomes **In Progress**.
4. Record a consultation using the same patient, doctor and date. The matching In Progress appointment becomes **Completed**.
5. Prescribe available, non-expired medicines against the consultation ID. Stock is deducted when each medicine is added.
6. Generate a bill for the patient. Billing selects the most recent consultation **by consultation date**, with consultation ID breaking same-date ties.
7. Choose a patient category: Normal, Member, or Senior. Discounts apply to the consultation fee only.
8. Pay by cash or simulated debit, print a receipt, and review reports.

To inspect a patient's older visit, use medical history. The current billing menu only selects the latest consultation; it does not offer an arbitrary historical-consultation selector.

Bookings in the past and occupied slots are rejected. Queue operations use the computer's current local date; seeded appointments include today's date so the queue can be demonstrated immediately.

## Data and calculation behavior

- All data is stored in shared vectors **in memory**. Changes survive logout within the same process, but are lost when the application closes.
- Every new process loads demonstration patients, doctors, appointments, consultations and medicines.
- Seed medicine expiry dates are relative to launch day so the bundled demo does not become unusable as time passes.
- Monetary invoice totals, configured charge, discounts and cash change are rounded to two decimal places.
- Daily revenue uses the bill's **service date** and includes paid invoices only. This is not a separate cash-receipt-date report.
- Diagnosis, doctor-workload and medicine-usage reports are based on generated invoices. They are not a complete count of all unbilled consultations.
- A cancelled or rejected payment leaves the bill unpaid.
- Each prescription item is saved and deducted immediately. Cancelling a later quantity entry does not roll back medicines already added.
- The date validator currently accepts calendar years **2010–2030**; appointments additionally limit the future year to the current year plus two.
- Medicine prices are taken from the current shared inventory when a bill is generated. Invoices store their own medicine details afterward.
- Demo fee, discount and 6% charge values are assignment settings, not a claim about current healthcare billing rules.

## Project layout

```text
.
├── main.cpp
├── clinic_shared.cpp / clinic_shared.h
├── input_utils.cpp / input_utils.h
├── login_module.cpp / login_module.h
├── patient_module.cpp / patient_module.h
├── appointment_queuemanagement.cpp / appointment_queuemanagement.h
├── consultation_medicine.cpp / consultation_medicine.h
├── billing_report.cpp / billing_report.h
├── build.bat
├── test.bat
├── CMakeLists.txt
├── .vscode/tasks.json
├── tests/
│   ├── integration_tests.cpp
│   ├── run_tests.py
│   └── menu_flow.py
└── docs/
    ├── CHANGES.md
    └── TEST-RESULTS.md
```

## Verification

Run:

```bat
test.bat
```

This builds the app and integration-test binary, runs 15 integration/regression scenarios, and drives the actual application through its console menus. Test outputs are written under `build/`, which is ignored by Git.

See [changes](docs/CHANGES.md) and [test results](docs/TEST-RESULTS.md) for the verified scope and remaining limitations.

## Limitations

Passwords and demo records are held in memory without production authentication or audit controls. Debit payment is simulated. The application is not intended to manage real patient records or real transactions. Not every possible invalid input or workflow combination has been tested; input exhaustion in interactive prompts is not yet handled consistently.

Original module author comments have been preserved. No license has been added; repository ownership and licensing should be decided by the project authors.

