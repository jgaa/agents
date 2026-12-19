# Copyable information

Inventory what a user might paste into a report, terminal or another document. Include full names, paths, identifiers, versions, URLs, generated content, errors, status and log records. Avoid selection overlays that steal row activation.

- Use selectable read-only TextEdit or TextArea for blocks with keyboard and mouse selection. Treat untrusted diagnostics as plain text. For short labels and elided values provide a named Copy action on the underlying full value.
- Ctrl+C copies the focused selection first. With no text selection, copy explicitly selected rows in display order. Provide Copy message, Copy details or Copy all where scope would otherwise be ambiguous. Offer plain text by default and source Markdown or JSON when meaningful.
- Share the app clipboard adapter. Never auto-copy, expose masked credentials or include hidden private fields in bulk output. Give brief feedback without moving focus or echoing sensitive data.

Paste into a plain editor. Check Unicode, indentation, line breaks, wrapped lines, long elided IDs and a selection spanning virtualized rows.
