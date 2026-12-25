# Changes from the supplied full-code ZIP

- Reset generated IDs when reseeding demo data; replace malformed/fixed medicine expiry dates with valid dates relative to launch.
- Select the latest consultation by date and then ID instead of vector insertion order.
- Reject duplicate invoices for the same consultation and mismatched patient/consultation pairs.
- Reject invoice generation if a prescribed medicine or usable price is missing instead of silently charging RM0.
- Round discounts, configured charge, invoice totals and cash change to cents. A bill displayed as RM47.91 now accepts RM47.91 in cash.
- Exclude unpaid invoices from daily and summary revenue, and show daily unpaid amount separately.
- Calling a queued patient sets In Progress. Recording the matching consultation sets Completed. A doctor cannot call another patient while a visit remains In Progress.
- Prevent cancellation/rescheduling of In Progress appointments.
- Reject prescribing expired or invalid-date inventory; show malformed expiry dates explicitly.
- Prevent prescription changes after billing and deletion of medicine records referenced by consultations.
- Resolve compiler warnings for signed-size comparisons and retained interface parameters.
- Add a complete multi-file Windows build task, source-only Git ignore rules, integration tests, menu-flow tests and documentation.

No persistence, real payment integration, clinical recommendation engine, or role-permission system was added.

