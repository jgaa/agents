# Application zoom

Use one bounded, observable scale property per profile. Drive shared font sizes, icon sizes, spacing, hit areas and layout breakpoints from unscaled base metrics. Leave device pixel ratio to Qt. Avoid root transforms and cumulative rounding. Keep document magnification separate.

- Put minus, a stable-width percentage and plus at the trailing edge of the status bar. Double-click the percentage to reset to exactly 100%. Provide the same Reset zoom action in View and on keyboard. Show a tooltip and accessible values. Disable steps at limits.
- Route View actions, standard zoom keys, Ctrl+= where needed, Ctrl+0 and Ctrl+wheel to the same controller. Suggested defaults are 10 percentage points per step, 70–200%. Clamp persisted values and coalesce writes.
- Handle modified vertical wheel events once across the window including scroll views and footer. Leave ordinary scrolling and unrelated modifiers untouched. Prefer pixel delta when available, otherwise accumulate angle delta in 120-unit steps. Start with 40 logical pixels per trackpad step. Keep partial remainder within a gesture, reset on reversal or gesture end. Consume handled gestures even at bounds to avoid accidental scrolling.
- Preserve focus, text selection and the visible content anchor. Reflow before clipping. Temporary rail collapse must not overwrite the user's preference.

Check a wheel detent, fractional touchpad input, nested editors, a monitor change, reset by mouse and keyboard, relaunch and zoom while a dialog is open.
