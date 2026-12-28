# Synterra 4.0 Build 3550 (Amethyst)

[Release and downloads](https://github.com/realphoni/synterra/releases/tag/v4.0.3550)

This desktop refresh keeps the Build 3015 Arch packages, kernel, boot search
identifier and pre-login movie. The release includes rebuilt Synterra apps,
an updated installer payload and the desktop package `1:4.0.3550-1`.
Avoid attaching both ISO versions to the same VM because they share a boot identifier.

## Checks

- Surf URL handling, private sessions and notices passed.
- Native Hub rendering, Setup navigation, account guards and the SDDM conflict regression passed.
- Synaqua launcher, layout extremes, settings reload and dismissal passed in a virtual display.
- Updater tests, desktop package and manifest checksums passed.
- Archiso permissions, live sudo, linked libraries, filesystem checksum,
  boot search identifiers and joined ISO checksum passed.

ISO SHA-256 `81fdbf958d91c2f217d98ab9c03610086dfae235e1d0ad90451475c141845bdf`.

This revision has not been tested through a complete installation, a hardware
shutdown or an authenticated Connect session. The desktop update does not
upgrade the underlying Arch packages. Review [Setup](SETUP.md) before installing.
