# Synterra 4.0 Build 3015 (Amethyst)

Pre-login revision built and verified on 17 December 2026. Published as [Synterra 4.0 Build 3015 (Amethyst)](https://github.com/realphoni/synterra/releases/tag/v4.0.3015).
The repository source was synchronized after publication; the existing release
tag remains at its original commit. Use main or the attached source snapshot for
Build 3015 source rather than the tag-generated source archives.

## Included

The approved 60-second introduction now runs in SDDM before the sign-in form,
once per installation. Finishing or skipping saves greeter-owned state; playback
or optional-component failures reveal sign-in without marking completion.
The live environment suppresses automatic playback. Desktop Welcome no longer
launches the intro after authentication. See [intro behavior](FIRST-LOGIN-INTRO.md).
The approved movie, including its original music, is unchanged.

OS/application branding identifies Synterra 4.0 Build 3015 (Amethyst). Surf 1.3,
Synaqua 0.3, both Glass modes, Setup and the existing wallpaper are retained.
The Arch package/kernel base is retained. The desktop update package uses epoch
1 (`1:4.0.3015-1`) so it sorts after the final 2.0 package.

## Validation

- Rust metadata/artwork validation and installer account/readiness/home guards.
- Profile/sudo permissions and display-manager conflict regressions.
- Surf, Synaqua, Setup and updater application regressions from the initial
  Build 3015 assembly; profile preparation repeats their applicable self-tests.
- The original native player decoded all 1,800 video frames and 2,584 audio
  buffers of the approved 60-second movie under Xvfb. Media bytes are unchanged.
- Actual login QML tested unprivileged under Xvfb/OpenGL using a short excerpt:
  visible video, live suppression, hidden authentication and no login request
  during playback, Escape skip, saved completion across greeter recreation,
  natural completion, missing media and an unavailable player component.
- ISO/SquashFS checksums, policy ownership/modes and boot-loader search identifiers.
- Exact approved movie and tested binaries in live, installer and update payloads.
- Exact tested Main.qml/Intro.qml in all payloads; installed/update themes enable
  the intro while the live theme disables it. Qt Multimedia QML is present.
- BIOS and UEFI boot-menu captures generated with the new image.

The revision also ran the actual SDDM greeter in an isolated offline QEMU guest.
A diagnostic kernel command line starts a root serial test shell and the
multi-user target; the test then disables live autologin and enables the intro
as on an installed system. The full approved intro was visibly captured before
sign-in. It completed naturally, produced an SDDM-owned completion file and
revealed the login form. Restarting SDDM showed the form without replaying the
movie. Both final states were captured and visually checked. No user login was
performed. This is a greeter runtime test, rather than a full disk installation.

The earlier after-login image booted offline through its own BIOS loader with
no diagnostic kernel overrides and reached the Synaqua desktop. That earlier
normal-boot test is separate from this revision's diagnostic greeter test.

## Artifacts

| File | Bytes | SHA-256 |
| --- | ---: | --- |
| `synterra-4.0.3015-x86_64.iso` | 2,593,587,200 | `663273250fe92bc08ebd028c1b0bb40cda380bb9deaf83163c4db6f76d7c4d02` |
| `synterra-release-4.0.3015-1-x86_64.pkg.tar.zst` | 20,171,136 | `364422895e343e2d819ed059d71597159de0f52903940b0155a4458849c6d004` |

ISO checksum: `out/SHA256SUMS.3015`. Desktop manifest/checksums, test logs and
captures: `out/3015-prelogin-work/`. The prior after-login image is preserved as
`out/3015-work/first-login-original.iso` with its original checksum list.
The temporary 16 GiB build filesystem was unmounted and removed after validation.

## Limits

A complete disk installation followed by first boot has not been exercised for
this build. Hardware audio/GPU compatibility needs installed-system validation.
The greeter plays silently when it has no audio output; real pre-login sound was
not tested in the offline guest. Autologin bypasses the greeter and its intro.
Setup still uses Archinstall for disk and local-account configuration; PT Accounts
sign-in is not implemented. Earlier final 2.0 validation is archived in
[BUILD-STATUS-2.0.md](BUILD-STATUS-2.0.md).
