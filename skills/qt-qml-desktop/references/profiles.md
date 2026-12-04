# Native and Flatpak profiles

Use one executable and the same `--profile DIR` contract in both formats. Treat this option as the root of an isolated instance.

1. Parse and validate the CLI before side effects. Keep help, version, and invalid invocations free of profile writes. Declare accepted forms (such as `--profile DIR`, `--profile=DIR`, and `-p DIR`) and respect `--` as the end of options. Reject missing or empty values and define repeated-option behavior. Prefer one parser. If a library needs the profile before Qt constructs the application, use an early parsing phase and ensure it agrees with full parsing, including Qt options that consume arguments.
2. With no override, use Qt standard paths and the environment's default profile. With an override, resolve the directory, check access, and create needed app-owned subdirectories. Prefer absolute paths in documentation. Pass one resolved path configuration to all services, covering settings, data, cache, database, managed logs, and per-profile locking or IPC. Disable QSettings fallbacks if they would pull values from outside the profile. Explicit settings files and injected paths keep isolation portable. If dependencies require XDG variables, set them before those dependencies or Qt cache paths, and check where they actually write.
3. Read settings from the chosen profile, then apply CLI logging overrides before starting services or loading QML. Fail clearly if a requested profile is inaccessible. If the app is single-instance, scope instance identity to the resolved profile so two profiles can launch side by side. Avoid silently creating a default instance on error.

For a native binary and an installed Flatpak, for example:

```sh
myapp --profile "$HOME/.local/share/myapp/profiles/test" --log-file run.log --log-level debug
flatpak run org.example.MyApp --profile "$HOME/.var/app/org.example.MyApp/data/profiles/test" --log-file run.log --log-level debug
```

Put Flatpak options before the app ID and application flags after it. Point the manifest's `command` at the application binary. If a launcher wrapper is required, end it with `exec /app/bin/myapp "$@"`. Keep Flatpak profiles under the app's writable data directory by default. To test a directory elsewhere, grant access only to that directory, for example `flatpak run --filesystem="$profile" org.example.MyApp --profile "$profile"` for an existing absolute directory allowed by Flatpak. Absolute log destinations need their own sandbox access when they fall outside the profile. A host path in a CLI flag grants no access by itself.

The bundled [startup code](../assets/desktop-example/main.cpp) resolves explicit paths and passes the profile settings file to QML at creation. The [Flatpak manifest](../assets/desktop-example/org.example.DesktopExample.yml) launches that same binary with app-private storage. See the [Flatpak command reference](https://docs.flatpak.org/en/latest/flatpak-command-reference.html) and [sandbox permissions](https://docs.flatpak.org/en/latest/sandbox-permissions.html).
