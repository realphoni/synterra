# Build status — 2026-12-11

Synterra 2.0 Build 2040 (Variscite) is a development build with Surf 1.3.0,
Synaqua 0.3.0 and clearer release-update status. It is prepared as the
[v2.0.2040 prerelease](https://github.com/realphoni/synterra/releases/tag/v2.0.2040). Build
[2020](https://github.com/realphoni/synterra/releases/tag/v2.0.2020) remains available, with its
validation archived in [Build 2020 status](BUILD-STATUS-2020.md).

## Improvements

- Surf: duplicate/copy/mute/close tools on tab right-click, bulk close to the right
  or all other tabs, Ctrl+Shift+K duplication and Ctrl+PageUp/PageDown cycling.
- Synaqua: ranked multiword app search across names, descriptions, keywords and
  desktop IDs, Unicode/accent normalization, search clearing and selection reset.
- Updates: explicit latest-full-release messages when an installed version is
  ahead, and an All releases link to stable/development downloads. No changes to
  privileged update validation or automatic installation policy.
- Build 2040 branding throughout the apps, installer, sign-in and boot screens.

## Validation

Native compilation and notice/search/updater tests passed. Surf's unprivileged,
sandboxed Chromium tests passed, including tab duplication, profile/position,
bulk close, cycling/wrapping and reopening, plus previous notice, JavaScript,
PDF/download, popup, private-window and recovery checks. Synaqua's real Qt Quick
launcher tests passed, including search clearing, settings persistence, compact
and wide layouts, visibility and eight-pin extremes. UI previews were captured
and reviewed. The launcher preview uses the builder's preview background; it is
not a screenshot of the live ISO desktop.

Rust source validation and installer regressions passed. The actual Archiso copy
and permission overrides passed, as did real live-sudo elevation, rejection of
the old world-writable policy defect, startup repair and unrelated-user denial.
Final ISO/filesystem checksums, policy modes and 2040 branding passed. The exact
tested Surf, Synaqua and updater binaries match the live ISO, installed payload
and desktop package. The browser-only archive also matches the tested Surf.

BIOS and UEFI boot menus from the final ISO were captured and visually checked.
A fresh full desktop boot and installation cycle have not been rerun. Native
application previews use Xvfb; they are not live-ISO desktop captures.

## Artifacts

| File | Bytes | SHA-256 |
| --- | ---: | --- |
| `synterra-2.0.2040-x86_64.iso` | 2,580,217,856 | `3ebd593827c0829c1a675ed7fe86edb52166c52f7f8342ed0e3754a6ff6defc2` |
| `synterra-surf-1.3.0-linux-x86_64.tar.gz` | 193,105 | `ea84787ccdebb8b20784eb7741ed5100b82b587cb529df9c324fcd01d19bec40` |
| `synterra-release-2.0.2040-1-x86_64.pkg.tar.zst` | 6,780,932 | `7037f0f319bf6ffb07a79e276d2a984e9ebb9e468c64f32572758bb28d0ecd37` |

Checksums, the update manifest, previews and verification logs are retained under
`out/2040-work/`. The ISO is split into two parts for GitHub's per-file limit.
The release includes both ISO parts, checksums, application update archives,
the update manifest and native application/boot previews.

Build staging used a temporary ext4 disk file on E: to limit C: growth. Generated
staging files are removed after verification; source caches and artifacts remain.

## Remaining coverage

The image reuses the Build 2020 Arch package/kernel base; it does not claim a
fresh update of all Arch packages. Full installation/first-login, end-to-end
release upgrades, encryption, VMware 3D and wider hardware still need validation.
Synaqua continues to use KWin/Plasma desktop services. This build is a prerelease,
which the stable updater will not install automatically.
