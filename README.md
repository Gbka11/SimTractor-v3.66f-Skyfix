# skyfix.asi - skybox follows the camera (SimTractor 3.5, V3.66f)

*Polski: [README_PL.md](README_PL.md)*

In the original game the skybox lags behind the camera by a frame, which is visible when the camera moves fast (for example with a free camera). `skyfix.asi` moves the skybox object to the exact camera position every frame, right before rendering.

## Requirements
* SimTractor 3.5, version **V3.66f** (32-bit).
* The ASI loader for SimTractor V3.66f (separate download: https://github.com/Gbka11/ASI-loader-for-SimTractor-V3.66f).

## Installation
Put `skyfix.asi` (and optionally `skyfix.ini`) into the `mods` folder next to `SimTractor.exe`. No hotkeys. To uninstall, delete the files.

Works with or without `freecam.asi` (it follows whichever camera is active).

## Settings (`skyfix.ini`)
* `Enabled` - 1 on, 0 off.
* `ObjectName` - name prefix of the skybox object (default `SkyAround`).
* `LogSamples` - number of sky/camera offset samples written to `skyfix.log` (0 = none; for diagnostics).

## Building from source
In the *x86 Native Tools Command Prompt for VS*: `build.bat` or

    cl /nologo /LD /O2 /MT /EHa skyfix.cpp /Fe:skyfix.asi user32.lib

## Changelog
* **1.0.1** - first public release: English code and docs, quiet log by default.

## Author / support
Sponge (Gbka). MIT license. Tips are welcome but never required: https://ko-fi.com/gbka1
