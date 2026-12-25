# Verification results

## Environment and commands

- Windows; MSYS2 UCRT64 g++ 16.1.0, C++17; Python 3.14.5 for test runners.
- `test.bat` compiled both the real application and integration-test executable.
- **15/15 integration/regression scenarios passed.**
- The real application's scripted console-menu walkthrough exited with status 0 and matched **22/22 expected output checkpoints**.
- No UI, screen-clear, pause, payment or core data functions were stubbed in the final test runs. Integration tests redirect standard input/output to call real module functions. The menu walkthrough runs the separately compiled main executable with scripted keyboard input.
- No live patient records, payment providers or remote services were used.

## Reproduced original defects

The baseline snapshot in tests/baseline-results.json records nine regression failures and one passing integration chain before fixes. Initial test harness inputs omitted a catalog-list pause; those inputs were corrected before recording this baseline. The later five scenarios extend coverage and are not part of the original baseline.

| Scenario | Final result |
| --- | --- |
| duplicate-bill | A second invoice for one consultation is rejected |
| cash-rounding | Exact displayed RM47.91 cash amount is accepted; values are rounded to cents |
| latest-consultation | A later-inserted older visit does not replace the chronologically newest visit |
| unpaid-revenue | Unpaid invoices do not inflate daily or summary revenue |
| expired-stock | Expired or malformed-expiry inventory fails stock validation |
| seed-dates | Demo dates are valid and reseeding preserves stable ID references |
| queue-status | Call sets In Progress; matching recorded consultation sets Completed |
| billed-prescription | Invoice-linked consultation cannot gain more prescribed items |
| missing-price | Missing medicine record prevents bill creation |
| prescription-expiry | The prescription flow rejects expired items without deducting stock |
| appointment-changes | Booking, reschedule, cancellation and slot release work |
| inventory-management | Add/restock/delete unused medicine; preserve referenced medicine |
| staff-registration | Register, authenticate, reject wrong password and duplicate username |
| payment-validation | Member invoice calculation; invalid cash/method rejection; simulated debit |
| flow | Register/update patient, book appointment, record consultation, prescribe, inspect history, invoice, pay, receipt, all four reports |

## Financial example

The integration chain uses a General consultation (RM45.00) and five demo tablets at RM0.20 each:

- Consultation + medicine: RM46.00.
- Configured 6% assignment charge: RM2.76.
- Payable: RM48.76.
- Cash received: RM50.00.
- Change: RM1.24.
- A repeated payment is rejected.
- The same test also generates a separate Senior invoice and exercises simulated debit.

The 6% charge is the source project's demonstration setting, not validation of current tax rules.

## Actual menu walkthrough

The test logs in, registers/searches/updates a new patient, books/views/reschedules/cancels a future appointment, inspects today's seeded queue and calls a seeded patient, records that patient's consultation, prescribes medicine, manages stock, creates a bill, attempts insufficient cash, pays correctly, rejects repeat payment, prints/searches the bill, generates all reports, logs out and exits.

Because the queue only serves today's appointments, the future-booking and today's seeded queue are separate cases. The integration chain separately verifies the new patient through consultation, prescription and billing. No date or clock was mocked.

## Remaining boundaries

- Data is in memory; application restart discards changes.
- No clinical suitability, allergy interaction, dosage correctness, real payment authorization, persistent audit trail, or production authentication was tested or implemented.
- The input layer does not consistently exit on end-of-file; scripted tests provide complete inputs with a timeout.
- Calendar date validation retains the original 2010–2030 year restriction.
- Reports other than paid revenue derive from invoice records and may exclude unbilled visits.
- Not every possible state, multi-patient overlap or invalid input has been tested.
- CMake configuration is included for convenience; the verified build path is the Windows g++ batch scripts.

Result snapshots are included in this docs directory. Detailed logs can be regenerated under build/ by running test.bat.

