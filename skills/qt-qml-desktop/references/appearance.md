# Styles and appearance

- Choose a Qt Quick Controls implementation supported by the native and Flatpak builds. Set the runtime style before importing or loading Controls, using `QQuickStyle::setStyle` when the app owns that choice. Include the style module in the packaged runtime. Fusion is a desktop-oriented option that can use the app palette.
- Keep the Controls style, color scheme, and app theme as separate decisions. Expose semantic colors and shared metrics from one appearance model. Support system palette following where the app offers it. For app themes, propagate palette roles to the window and Controls, including disabled and inactive roles. Preserve contrast for focus, hover, selection, and disabled states. A style change can require restart while palette and scale changes can update live.
- Persist stable theme IDs, scale, and navigation preference in the selected profile. Validate persisted values with fallback defaults. If settings have Apply/Cancel, stage changes and restore any live previews on Cancel. Keep system theme updates live in automatic mode.

The bundled [application window](../assets/desktop-example/qml/Main.qml) and [preferences page](../assets/desktop-example/qml/PreferencesPage.qml) show shared scale and a palette override. See [Styling Qt Quick Controls](https://doc.qt.io/qt-6/qtquickcontrols-styles.html).
