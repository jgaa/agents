# Keyboard and focus

Define shared QML Actions at the narrowest applicable scope. Reuse them in menus, toolbars and context menus, including enabled state and shortcut hints. Use platform standard bindings when available. Resolve collisions with the host app. These are desktop defaults.

| Keys | Scope and behavior |
| --- | --- |
| F6 / Shift+F6 | Cycle app rail, local list, detail and footer, skipping hidden panes |
| Tab / Shift+Tab | Traverse visible controls in visual order |
| Arrows, Home, End | Move within a list or rail, keeping current row visible |
| Enter / Space | Activate current command or toggle as appropriate |
| Ctrl+N, F2, Ctrl+S | New in active collection, rename row, save editor |
| Ctrl+F, Ctrl+C, Ctrl+A | Find, copy, select all in focused content |
| Shift+F10 / Menu | Open actions for the current item |
| Ctrl+comma, Ctrl+plus/minus, Ctrl+0 | Settings, zoom, reset |
| Escape | Close innermost popup or cancel the current edit safely |

Use focus scopes and restore the invoking control after dismissal. Trap focus only in modal dialogs. Preserve editor shortcuts, IME composition, multiline Enter and text Delete. Provide Ctrl+Enter for explicit submission where appropriate. Avoid one Tab stop per row in large lists. Give icon buttons accessible names, visible focus rings and discoverable shortcuts. Provide a shortcut list under Help.

Unplug the mouse. Create, edit, copy, open settings, change zoom, cancel a dialog and return to the same item. Repeat with the rail folded. Check that each key triggers once.
