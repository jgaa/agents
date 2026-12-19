# Live log viewer

Use a dedicated Settings section or tool backed by a bounded logfault sink independent of file and console thresholds. Show capture state, a link to Logging, severity filter, search, Pause/Resume follow, Jump to latest and a clearly scoped Clear view. Distinguish filtering from capture. Explain an empty result.

- Queue immutable, redacted records from producers. Batch GUI-thread model changes. Bound pending bytes and retained rows/bytes. Report dropped records without logging recursively. Disconnect safely on shutdown.
- Use a virtualized table or list with stable sequence IDs. Align time, severity, optional category/thread and a growing selectable message. Use theme-defined Trace, Debug, Info, Warning and Error colors plus readable level text. Test selected rows in light and dark. Support wrapping and full multiline details.
- Keep following only while at the tail. Scrolling up or selecting freezes follow while capture continues. Show a new-record count. Keep the visible anchor stable across inserts. Indicate eviction of selected records.
- Support substring selection, single rows, Shift ranges, Ctrl toggles, keyboard extension and Select all filtered. Copy from model records in visible order including offscreen rows. Offer Copy message and Copy records with metadata. Preserve multiline boundaries. Clear view must leave disk logs untouched.

Stress with a burst exceeding capacity while selecting a range, then filter, copy, resume and close. Check no UI stall, silent selection shift, secret leakage or file deletion.
