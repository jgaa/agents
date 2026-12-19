# One item lifecycle

Reuse a shared list header, row menu and editor shell. Commands from menus, buttons, keyboard and empty states must call the same action with the same target ID.

1. New <noun> uses the current collection and explicit privacy choice. For immediately usable items such as a chat, open a focused draft with an editable default name. Avoid saving abandoned empty drafts. For required configuration, open the same editor as Edit with defaults.
2. Edit copies values into a draft. Give the editor a descriptive title, labelled controls, inline validation and Create or Save plus Cancel. Keep required fields first and advanced fields folded. Rename uses F2 or the row menu, selects the existing name and supports Enter and Escape.
3. Disable duplicate submission while awaiting confirmation. On failure retain the draft and focus the actionable error. On success select the returned ID, reveal it even under a filter, and focus the working control. Cancel restores the prior selection and focus. Resolve dirty navigation with Save, Discard or Cancel.
4. Separate Delete from frequent actions. Prefer reversible archive with Undo when appropriate. For permanent deletion name the object and affected data, make Cancel safe and respect running operations. Select the next surviving row or focus New.

Check duplicate names, resort during edit, cancel after modification, failed persistence, repeated Enter and deleting the last item. A private item must never become persistent through an implicit default.
