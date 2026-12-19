---
name: qt-qml-desktop
description: Create, extend or review Qt 6 C++ and QML desktop applications, including adaptive tablet and phone layouts, styling, navigation, settings, list/detail workspaces, editing, zoom, status, keyboard access, copy, logfault and Flatpak profiles.
---

# Qt Quick desktop applications

Read the target project's instructions first. Inspect the nearest working sibling and reuse its actions, models and styled controls. Load only the matching rows below. For example, a Voice preferences change starts with Settings, a broken Ctrl+wheel gesture with Zoom. Follow links only for dependencies you actually change.

| Task | Read |
| --- | --- |
| New application | [Skeleton](references/skeleton.md) |
| Module, controls, sizing | [Components](references/components.md) |
| Themes, palette, typography | [Appearance](references/appearance.md) |
| App rail and route lifetime | [Navigation](references/navigation.md) |
| Preference sections and forms | [Settings](references/settings.md) |
| Chat, workflow, transcript or comparable feature | [Workspaces](references/workspaces.md) |
| Create, edit, rename, delete | [Item editing](references/items.md) |
| Prioritize content or review screenshots | [Layout review](references/layout.md) |
| Application scale and wheel handling | [Zoom](references/zoom.md) |
| Transient feedback and RAII | [Status](references/status.md) |
| Shortcuts, focus and accessibility | [Keyboard](references/keyboard.md) |
| Selection, clipboard and diagnostics | [Copy](references/copy.md) |
| Logging settings and CLI | [Logging](references/logging.md) |
| Live diagnostics | [Log viewer](references/log-viewer.md) |
| Touch and narrow screens | [Adaptive layouts](references/adaptive.md) |
| Startup and isolation | [Profiles](references/profiles.md) |
| Test plan or release check | [Verification](references/verification.md) |

## Every change

Identify the user's next action and the content they need to see while doing it. Give that content the growing area. Keep QML declarative and business state in typed models. Use translated labels, shared metrics and semantic colors. Give every command a keyboard path, visible focus and an accessible name. Make useful values copyable. Preserve selection and drafts on resize.

Check the affected task at normal and increased zoom, with long values and keyboard alone. Respect project build and test permissions. Distinguish observed results from proposed checks. Never claim a visual review from lint alone.
