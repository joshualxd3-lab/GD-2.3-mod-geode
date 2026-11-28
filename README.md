# Neon Orbit Icons — Geode mod

A Geode mod that installs six original Geometry Dash cube designs into the More Icons custom-icon folder.

## Cubes

- Astra
- Circuit
- Crystal
- Volt
- Orbit
- Mecha

## Compatibility

- Geometry Dash: Windows 2.2091
- Geode SDK: v6.0.0
- Optional integration: More Icons >= v2.1.0
- Mod ID: `neonorbit.icons`

More Icons is needed to display the new cubes in the icon selector. If it is not installed or enabled, this mod shows a notification and safely skips installation.

## Automatic build

GitHub Actions builds the Windows `.geode` whenever files are pushed to `main`, and can also be run manually from **Actions → Build Neon Orbit Icons → Run workflow**.

When a build succeeds, open the workflow run and download the **NeonOrbit-Icons-Windows** artifact. It contains `neonorbit.icons.geode`.

The individual PNG parts are stored compactly in `.github/neonorbit-assets.zip.b64`. The workflow restores them into `resources/icons/icon/` before compiling, so the packaged `.geode` contains every cube.

## Local build

Install Geode CLI and the SDK for v6.0.0, restore the PNGs with `python .github/prepare_icons.py`, then run `build.bat` from a Windows terminal. The GitHub Actions workflow is the easiest way to produce a clean Windows build.


## Build status

Every commit to `main` triggers the Windows Geode build workflow. Check the Actions tab for the `NeonOrbit-Icons-Windows` artifact.
