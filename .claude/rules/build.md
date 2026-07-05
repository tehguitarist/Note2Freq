# Build & Release

Note2Freq is a JUCE 8 audio plugin, shipping as AU on macOS and VST3 on
macOS/Windows/Linux. It was originally built via Projucer/Xcode (AU only);
`CMakeLists.txt` now drives CI and releases across all three platforms so the
build doesn't depend on a developer machine's local JUCE path or Xcode
project state. The `.jucer` file and `Builds/MacOSX` Xcode project are still
fine to use for local editor/IDE work in Projucer (macOS/AU only).

## Toolchain

- CMake 3.22+
- JUCE 8.0.11, vendored as a git submodule at `JUCE/` (pinned tag `8.0.11`)
- macOS 10.13+ deployment target, arm64 (AU + VST3); Windows/Linux x64 (VST3 only)

Clone with submodules:

```sh
git clone --recurse-submodules <repo-url>
# or, if already cloned:
git submodule update --init --recursive
```

## Local build

```sh
# macOS / Linux
cmake -B build -DCMAKE_BUILD_TYPE=Release
# Windows (Visual Studio generator is multi-config, no -DCMAKE_BUILD_TYPE needed)
cmake -B build

cmake --build build --config Release --parallel
```

Artefacts land at `build/Note2Freq_artefacts/Release/AU/Note2Freq.component`
(macOS only) and `build/Note2Freq_artefacts/Release/VST3/Note2Freq.vst3`
(all platforms).

## AU validation (auval)

Every CI run and release copies the built `.component` into
`~/Library/Audio/Plug-Ins/Components/` and runs `auval` against it, retrying
a few times with the `AudioComponentRegistrar` bounced in between — a
freshly-copied component on a clean runner isn't always registered yet:

```sh
killall -9 AudioComponentRegistrar || true
auval -v aufx Nf8x Manu
```

The three codes come from `CMakeLists.txt` (`PLUGIN_CODE Nf8x`,
`PLUGIN_MANUFACTURER_CODE Manu`) and the plugin type (`aufx` = effect). If
those codes ever change, update this command and both workflow files to
match. VST3 has no equivalent host-side validator in this pipeline — it's
covered by successfully building and loading the shared code.

## CI (`.github/workflows/ci.yml`)

Runs on every push/PR to `master` across a `[macos-14, windows-latest,
ubuntu-latest]` matrix: configure, build Release (AU + VST3 on macOS, VST3
only elsewhere — JUCE's CMake API silently skips AU on non-Apple platforms),
then `auval` on macOS. No signing — this only confirms the plugin builds and
validates structurally on all three platforms.

## Release (`.github/workflows/release.yml`)

Dispatch-only (`workflow_dispatch`, takes a `version` input) — never runs
automatically. Four jobs: `macos`, `windows`, `linux` (build + package in
parallel), then `publish` (gathers all artifacts into one GitHub Release).

Each platform produces **both** a raw zip of the plugin bundle(s) and a
native installer:

| Platform | Zip | Installer |
| --- | --- | --- |
| macOS | `Note2Freq-macOS-vX.Y.Z.zip` (AU + VST3) | `Note2Freq-macOS-vX.Y.Z-Installer.pkg` (choice of AU/VST3) |
| Windows | `Note2Freq-Windows-vX.Y.Z.zip` (VST3) | `Note2Freq-Windows-vX.Y.Z-Installer.exe` (NSIS, VST3) |
| Linux | `Note2Freq-Linux-vX.Y.Z.zip` (VST3) | `Note2Freq-Linux-vX.Y.Z-Installer.deb` (VST3) |

The macOS job additionally:

1. Imports the Developer ID Application and Developer ID Installer
   certificates into a throwaway keychain.
2. Code-signs the AU + VST3 bundles with hardened runtime
   (`.github/entitlements.plist`) and re-validates the AU with `auval`.
3. Notarizes and staples both bundles, then zips them.
4. Builds the `.pkg` via `installer/macos/build_installer.sh` (uses
   `installer/macos/Distribution.xml` for the AU/VST3 choice screen).
5. Signs the `.pkg` with `productsign`, notarizes, and staples it too.

Windows/Linux are unsigned (no code-signing secrets exist for those
platforms) — Windows will show a SmartScreen warning on first run.

### Installer scripts

- `installer/macos/build_installer.sh` + `Distribution.xml` — builds the
  `.pkg`, called from release.yml.
- `installer/windows/Note2Freq.nsi` — NSIS script, compiled with `makensis`
  (installed via Chocolatey if not already on the runner).
- `installer/linux/build_deb.sh` + `control` — builds the `.deb`.

All three take `<version> [artefacts-dir] [output-dir]` and expect the
matching `Note2Freq_AU`/`Note2Freq_VST3` targets already built.

### Required secrets (already configured, macOS only)

| Secret | Purpose |
| --- | --- |
| `APPLE_CERT_P12_BASE64` / `APPLE_CERT_PASSWORD` | Developer ID Application cert |
| `APPLE_INSTALLER_CERT_P12_BASE64` / `APPLE_INSTALLER_CERT_PASSWORD` | Developer ID Installer cert |
| `APPLE_SIGNING_IDENTITY` | e.g. `Developer ID Application: Leigh Pierce (TEAMID)` |
| `APPLE_INSTALLER_SIGNING_IDENTITY` | e.g. `Developer ID Installer: Leigh Pierce (TEAMID)` |
| `APPLE_TEAM_ID` | Apple Developer Team ID |
| `APPLE_ID` / `APPLE_APP_SPECIFIC_PASSWORD` | Notarization (notarytool) credentials |

### Cutting a release

Run the `Release` workflow from the Actions tab (or
`gh workflow run release.yml -f version=1.0.1`) with the version to publish.
Bump the version to actually change the component's
`CFBundleShortVersionString`/`CFBundleVersion` for that build. All three
platform jobs run in parallel; `publish` waits for all of them and creates
`vX.Y.Z` with every zip/pkg/exe/deb attached.
