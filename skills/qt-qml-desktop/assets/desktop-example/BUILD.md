# Build the desktop example

Copy this directory into an empty working directory. It contains a complete example for Linux. Use a C++17 compiler, CMake 3.24 or newer, Ninja, and Qt 6.8 or newer with Qt Quick, Qt Quick Controls, Qt Quick Layouts, and Qt Core QML modules. The native configure step downloads a pinned, hash-checked logfault archive. For an offline build, extract that archive and configure with `-DFETCHCONTENT_SOURCE_DIR_LOGFAULT=/absolute/path/to/extracted/source`.

## Native

```sh
cmake -S . -B /tmp/desktop-example-native -G Ninja
cmake --build /tmp/desktop-example-native
/tmp/desktop-example-native/desktop-example --help
profile="$(mktemp -d)"
QT_QPA_PLATFORM=offscreen /tmp/desktop-example-native/desktop-example \
  --profile "$profile" --log-file run.log --log-level debug --smoke-test
cat "$profile/data/logs/run.log"
```

Expect both startup and debug messages in the file. Launch without `--smoke-test` or the offscreen environment variable to try the rail and Settings page. The example parses its own CLI, so use environment variables such as `QT_QPA_PLATFORM` for Qt platform selection.

## Flatpak

Install Flatpak Builder and make the KDE 6.10 SDK and Platform available through your Flatpak remote. The manifest fetches the same pinned logfault archive before the sandboxed build.

```sh
flatpak-builder --user --install /tmp/desktop-example-flatpak org.example.DesktopExample.yml
flatpak run --env=QT_QPA_PLATFORM=offscreen org.example.DesktopExample \
  --profile "$HOME/.var/app/org.example.DesktopExample/data/profiles/test" \
  --log-file run.log --log-level debug --smoke-test
cat "$HOME/.var/app/org.example.DesktopExample/data/profiles/test/data/logs/run.log"
```

Settings are stored in `config/preferences.ini` relative to the selected profile. The example directs XDG caches to `cache/` for explicit Linux profiles. Relative file log paths are resolved under the profile's `data/logs`; the Settings page saves preferences for the next launch. CLI flags only affect the current process. The source of the example can be used as a starting point for adding application data, caches, page models, or packaged metadata.
