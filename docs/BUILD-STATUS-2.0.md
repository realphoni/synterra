# Synterra 2.0 validation — 14 December 2026

**Synterra 2.0 (Variscite)** is the final 2.0 version, without a build number.
Release tag: `v2.0.0`. It retains Surf 1.3.0, Synaqua 0.3.0, both Glass modes
and Variscite artwork, and adds a native Synterra Setup frontend.
Earlier [Build 2040 validation](BUILD-STATUS-2040.md) remains archived.

## Final-version support

Applications, sign-in, installer, browser and BIOS/UEFI artwork identify Synterra
2.0 without a development build. `VERSION_ID=2.0` has no `BUILD_ID`. Internal
application/tool metadata uses semantic version 2.0.0.

The updater supports final manifests without a build field and compares a final
version after numbered development builds of the same version. Existing schema 1
validation remains. The final package uses epoch 1 to upgrade earlier packages.
Older updater binaries need the one-time [compatibility update](UPDATES.md).

## Setup

[Synterra Setup](SETUP.md) checks its live environment, backend, payload and
terminal, explains the local administrator, requires review acknowledgement,
and opens fixed installation or recovery commands. Archinstall remains the disk
and account backend; Synterra's Rust backend applies the desktop afterwards.
PT Accounts sign-in is not implemented. A future provider requires its own
registered browser authentication and must retain local Linux administration.

## Validation

- Rust metadata/artwork validation and installer readiness/account/home guards.
- COSMIC-to-SDDM alias-conflict regression and actual Archiso permission overrides.
- Real live-sudo elevation, rejection/repair of the old writable-policy defect,
  and denial for unrelated accounts.
- Surf notices and sandboxed Chromium tests, including tab tools, profiles,
  downloads/PDF, JavaScript/fetch, popups, mute and renderer recovery.
- Synaqua ranked-search and native launcher/dock/layout/settings tests.
- Updater final/development ordering, manifest rejection, package validation,
  streaming, cache reuse, checksum failure, cancellation and redirect restrictions.
- Native Setup navigation, prerequisite guards, review acknowledgement and fixed
  install/repair arguments. Tests do not launch a disk installation.
- Final ISO/SquashFS checksums, policy permissions and final-version branding.
- Exact tested Surf/Synaqua/updater binaries in live and installed payloads and
  the desktop package; exact tested Setup binary in the live payload.
- BIOS and UEFI menu screenshots captured and visually checked.

The corrected final ISO booted through its own BIOS loader with no network and
no diagnostic kernel overrides. Its Synaqua desktop, wallpaper, shortcuts and dock
were captured and visually checked. A separate diagnostic live boot also checked
SDDM/KWin/Plasma/Synaqua processes and ran Setup's self-test inside the live system.
Native application previews use offscreen/Xvfb rendering and are labeled separately.

The live profile also avoids an indefinite offline time-sync wait while keeping
timesyncd enabled. The installed system retains normal time synchronization.

## Artifacts

| File | Bytes | SHA-256 |
| --- | ---: | --- |
| `synterra-2.0-x86_64.iso` | 2,580,217,856 | `f36e7570e4182b71ab86dc368767b0323331239492b620b0f6d5d5229f3a75f1` |
| `synterra-release-2.0-1-x86_64.pkg.tar.zst` | 6.781.201 | `0b1bd780f3bde1a3709e1967a36155b76301cc2ec1fa90fdce76b6ab9d775258` |

Verification logs and previews are retained in `out/2.0-work/`. Both ISO parts,
checksums, browser/desktop packages, updater compatibility archive and guides
are prepared for the [final release](https://github.com/realphoni/synterra/releases/tag/v2.0.0).

## Limits

The image retains the existing Arch package/kernel base; this is not a fresh
update of every Arch package. Full disk installation/first-login and an
authenticated GitHub release upgrade have not been rerun. Encryption, VMware 3D,
multi-display and broader hardware need validation. Test in a disposable VM before
using a primary machine. PT account linking is future work.

Temporary staging uses an E:-backed ext4 disk to limit C: growth. Generated
scratch space is removed after verification; existing releases and source remain.
