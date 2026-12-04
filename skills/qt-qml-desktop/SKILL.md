---
name: qt-qml-desktop
description: Build or extend Qt 6 desktop apps with C++ and QML for scalable controls, a compact and expanded left navigator, appearance settings, logfault, and isolated CLI profiles in native and Flatpak launches.
---

# Qt/QML desktop apps

Start from the [bundled desktop example](assets/desktop-example/BUILD.md) for a runnable C++/QML app and Flatpak manifest. It includes the source and build configuration. The build instructions identify toolchain requirements and how to fetch the pinned logfault dependency. Adapt the example's app ID, routes, branding, and Qt baseline to the target project.

For a new project, establish one runnable vertical slice with an application window, two routes, appearance and logging settings, and the same CLI in both launch modes. For a focused change, read only the references it touches.

- [Components and scaling](references/components.md) for the CMake module, typed QML interfaces, and reusable controls.
- [Left navigation](references/navigation.md) for wide and compact layouts, breakpoints, and keyboard access.
- [Styles and appearance](references/appearance.md) for Qt Quick Controls styles, semantic colors, and persisted appearance.
- [Logging and settings](references/logging.md) for logfault sinks and per-run CLI precedence.
- [Native and Flatpak profiles](references/profiles.md) for startup ordering, path isolation, and launch commands.
- [Verification](references/verification.md) for testing UI states and the real native and installed Flatpak launch paths.

Keep the target project's root instructions short. For a new repository, adapt [the example AGENTS.md](AGENTS.md) to record its actual build commands and route agents to the relevant project documentation.
