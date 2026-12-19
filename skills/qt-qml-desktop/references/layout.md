# Review the layout before polishing it

Name the object, the decision and the primary action. At a glance the user should know what is selected, what is happening and what to do next. Sketch the minimum useful view in words before writing QML.

- Keep app navigation, local selection and content visually distinct. Use a quiet background, one active selection per level and a stronger surface for working content. Avoid framing every label. Use a single icon family and consistent baselines.
- Start with a scaled 4-unit spacing grid, 4–8 within a group, 12–16 around it and 20–24 between groups. Use weight and proximity before adding borders. Check actual font metrics. Keep secondary text legible in every theme.
- Put common actions beside their target. Move rare commands to a named menu, options to a disclosure and diagnostic detail to a copyable panel. Keep consequential state, cost, privacy and blocking errors visible. Never hide the only path behind hover.
- Assign surplus width to identifying text before eliding. Wrap or move trailing actions first. Give short values intrinsic width. Use Layout.fillHeight for the main document and a single scroll owner per axis per pane. Avoid anchors on layout-managed children.

## Screenshot checks

- Model browser. Keep tabs, search and active filters visible. Align name, source and capability facts on the left, fit and Review variants on the right. A title cut to six characters beside empty space fails. Put Load more after results. Distinguish selected tabs from disabled text.
- Transcript. If a small editor floats above a large blank lower half, make the editor grow. If recording, playback, language, paths and maintenance compete equally, group by task and demote maintenance.
- Voice. If every field has the width of the longest path and no groups can be named, restructure the form.

Compare the same populated screen at 1366×768 and a narrow window, at 100% and 150%, light and dark. Try long translations and empty, busy, failed and successful states. Check for clipped focus, nested scrolling, dead space and controls jumping when state changes.
