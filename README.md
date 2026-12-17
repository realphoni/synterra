# Synterra

**Synterra 4.0 Build 3015 (Amethyst)** is an Arch-based x86_64 distribution with
Synaqua, Light and Dark Glass, Synterra Surf 1.3 and native Synterra Setup.

The approved one-minute introduction plays before the installed system's sign-in
form, once per installation. It includes multilingual 3D greetings, original
string-led music and the purple glass 4. Escape, Space or Skip intro reveals
sign-in. Playback failures also fall back to sign-in. Live autologin skips the
intro. See [intro behavior and audio support](docs/FIRST-LOGIN-INTRO.md).

## Download Build 3015

Get both ISO parts and checksum files from the
[Build 3015 release](https://github.com/realphoni/synterra/releases/tag/v4.0.3015).
The parts must be joined before booting.

```bash
sha256sum -c SHA256SUMS.parts
cat synterra-4.0.3015-x86_64.iso.part00 synterra-4.0.3015-x86_64.iso.part01 > synterra-4.0.3015-x86_64.iso
sha256sum -c SHA256SUMS
```

Windows Command Prompt:

```cmd
copy /b synterra-4.0.3015-x86_64.iso.part00+synterra-4.0.3015-x86_64.iso.part01 synterra-4.0.3015-x86_64.iso
```

ISO SHA-256: `663273250fe92bc08ebd028c1b0bb40cda380bb9deaf83163c4db6f76d7c4d02`.

[Setup guide](docs/SETUP.md) · [Build validation and limits](docs/BUILD-STATUS.md) ·
[Updates](docs/UPDATES.md). A complete disk-installation/first-boot hardware run
remains untested. The image retains its existing Arch package/kernel base; fresh
source builds resolve current Arch packages and will differ from the published ISO.

## Full setup soundtrack

**Amethyst / First Light — Full Setup Theme** lasts 2:50. Its first minute is the
actual intro song, followed by an extended original arrangement. Download
[MP3](https://github.com/realphoni/synterra/releases/download/v4.0.3015/Synterra-Amethyst-First-Light-full.mp3)
or [lossless FLAC](https://github.com/realphoni/synterra/releases/download/v4.0.3015/Synterra-Amethyst-First-Light-full.flac).
The longer track is a separate release asset; the OS intro remains one minute.
No Bytecry recordings or samples are included.

This branch contains the Build 3015 source and approved intro asset. The release's
attached source snapshot records the source at image-build time. Its existing tag
and GitHub-generated source archives retain their original commit; this source
synchronization does not rewrite the published tag. Earlier release validation is
archived in [the 2.0 report](docs/BUILD-STATUS-2.0.md).

## Desktop

- Variscite glass wallpaper by default; Graphite remains available in the wallpaper picker. Both original Prism 3840 Ã— 2160 source PNGs are retained. The new Variscite image is 1672 Ã— 941.
- Synterra Glass light/dark Plasma styles: translucent glass, highlight edges and blur masks.
- Matching Synterra Glass Aurorae window frames: smooth translucent side borders, pale title text, glossy buttons and a red close button.
- Bottom taskbar with launcher, pinned applications, tray, clock and Show Desktop.
- Synterra Glass Qt 6 application controls, light/dark palettes, blue selection colors, Noto Sans and original glass icons with upstream fallback. Wayland session, PipeWire audio, NetworkManager and VMware guest tools.

## Build inside the Manjaro VM

Allocate at least 4 vCPUs, 8 GB RAM and 35 GB of free space. Copy this folder into the VM (for example `~/synterra`); build on the guest's Linux filesystem, not directly on a VMware shared folder.

## Build with WSL on this Windows workspace

The first ISO was built using WSL 3.0.1 and a dedicated official Arch Linux distribution named `SynterraBuild`. The official Arch WSL image was downloaded and SHA-256 verified under `out/installers/`.

On the configured Windows workspace, run `scripts/resume-wsl-build.ps1` from PowerShell. It registers `SynterraBuild` if needed (using the downloaded image), installs Arch's build dependencies, validates Synterra's source with Rust, runs Archiso on the distribution's Linux filesystem, and copies the ISO, checksums and logs to `E:\tuff\out`. New WSL installations may require a Windows restart before registration works. The helper assumes this workspace is at `E:\tuff`; native Arch and Manjaro instructions below are portable.

```powershell
& E:\tuff\scripts\resume-wsl-build.ps1
```

### Manjaro build instructions

The public GitHub repository is the preferred transfer method. Clone over HTTPS; authentication is not required:

```bash
git clone https://github.com/realphoni/synterra.git ~/synterra
cd ~/synterra
sudo bash scripts/build-manjaro.sh
```

If an earlier failed copy created `~/synterra`, clone into `~/synterra-git` instead and build from that directory. To update an existing clone, run `git pull --ff-only` there before building.

Host prerequisites: `bash`, `curl`, `gnupg`, `tar`, `zstd`, `util-linux`, and `/usr/share/pacman/keyrings/archlinux.gpg`. Install missing prerequisites using Manjaro's package manager. Do not replace Manjaro's repositories with Arch repositories.

The existing Manjaro VM has a read-only VMware share named `Synterra` pointing to `E:\tuff`. If it is mounted at `/mnt/hgfs/Synterra`, copy it into the guest with `cp -a /mnt/hgfs/Synterra ~/synterra`. If the share is not mounted, open it through VMware shared folders or mount it with `sudo mkdir -p /mnt/hgfs` then `sudo vmhgfs-fuse .host:/ /mnt/hgfs -o allow_other`.

```bash
cd ~/synterra
sudo bash scripts/build-manjaro.sh
```

The script verifies the official Arch bootstrap signature against the installed Arch keyring, creates an isolated Arch chroot in `/var/tmp`, installs Arch's build tools there, generates a profile from that version's `releng` template, and builds the live image. Host Manjaro repositories and installed desktop are untouched. Logs and ISO checksums are written under `out/`. The build root is retained for inspection. It can contain tens of GB; unmount it before removing it manually.

On a native Arch build host, install `archiso`, `fakeroot`, `libarchive`, `rust`, `gcc`, `cmake`, `ninja`, `pkgconf`, `qt6-webengine`, `qt6-multimedia`, `qt6-multimedia-ffmpeg`, `qt6-svg`, `qt6-declarative`, `qt6-wayland`, `layer-shell-qt`, `kservice`, `kio`, `kglobalaccel`, `kwindowsystem`, `kirigami`, `plasma-workspace`, `plasma-desktop`, `grub`, `librsvg` and `ttf-dejavu`, then run:

```bash
sudo bash scripts/build-arch.sh
```

`ARCHISO_PROFILE` may select a local releng template. Each build uses a fresh profile and work directory to avoid stale archiso artifacts. Arch packages are rolling releases, so builds are not bit-for-bit reproducible without pinned package snapshots.

## Test in VMware

Boot the generated ISO in a separate test VM (Other Linux 6.x 64-bit, UEFI, 3D acceleration enabled). Keep Manjaro as the builder. Verify:

1. The live session enters Synaqua automatically as `live`.
2. Variscite and the desktop shortcuts are visible, the floating dock has a centered Start button, and glass frames have working minimize/maximize/close buttons.
3. Test Start search, pinning, running-window controls, network/sound settings, resize, clipboard and the wallpaper picker.
4. `cat /etc/os-release` identifies Synterra; `pacman -Si plasma-desktop` uses Arch repositories.
5. Verify the Synterra GRUB splash on UEFI. Reboot and test the Syslinux fallback on BIOS.
6. Switch Light Glass â†’ Dark Glass â†’ Light Glass in Hub. Verify panels, frames and application colors change while your wallpaper and layout stay intact.

The live account has no password; root administration is available through sudo. SSH is not enabled. Synterra Setup provides the native graphical entry point; its Rust backend uses Archinstall for disk and account configuration and applies Synterra's desktop afterwards. Release signing remains future work.

## Install Synterra

Open **Install Synterra** from the desktop or application menu. Synterra Setup checks prerequisites and review acknowledgement, then opens the guided installation terminal with KDE Plasma, Synterra's packages and NetworkManager selected. Connect to the internet first; installation downloads packages from Arch mirrors.

Choose the target disk, partition layout, timezone, bootloader and a regular administrator account with a password. GRUB is selected by default; retain it for the Synterra splash. Other bootloaders do not display the GRUB theme. Review the disk summary before confirming: formatting erases existing data. Keep the KDE profile and Synterra package list selected.

**At Archinstall's completion screen choose Exit, not Reboot.** The wrapper then copies Synterra's desktop and GRUB themes, wallpapers and user defaults, applies branding and enables the desktop services. Wait for **Synterra installation finished**, then shut down, eject the live ISO and boot from the installed disk.

Installed systems select Synaqua by default, with Plasma (Wayland) available in the sign-in session selector. They use the account you created. Live-session autologin, the live account and passwordless sudo are not copied. The installer rejects cancelled or incomplete base installations and targets without a regular account. See the build validation notes for installation coverage.

## GRUB splash

The splash uses the Variscite wallpaper. Arrow keys select an entry; Enter boots, E edits and C opens GRUB's console. Theme sources live in `assets/grub/`; the builder generates fonts and glass frame PNGs using GRUB and librsvg.

Installed GRUB systems keep the theme under `/boot/grub/themes/SynterraPrism`, including when `/boot` is separate from an encrypted root. Settings live in `/etc/default/grub.d/10-synterra.cfg`; `/etc/default/grub` retains its existing disk and kernel options. To refresh the theme on an installed Synterra GRUB system, run `sudo /usr/local/libexec/synterra-grub-setup`.

## Finish a partial installation

The recovery helper can finish a mounted partial installation. Build 1170 opens it when the installation target is already mounted, without running the partitioner again. It asks for `REPAIR` before making changes.

The older published 0.2 ISO can stop with `display-manager.service already exists ... cosmic-greeter.service` if Archinstall selected COSMIC's greeter. The installer source is corrected: the base stage leaves greeter selection to Archinstall, then Synterra finalization explicitly selects SDDM. The existing ISO assets have not been rebuilt with this fix.

For an installation still mounted at `/mnt/synterra-install`, run this from a new terminal in the same live session:

```bash
curl -fL https://raw.githubusercontent.com/realphoni/synterra/main/scripts/recover-install.sh -o /tmp/synterra-recover.sh
sudo bash /tmp/synterra-recover.sh
```

The helper checks the mounted root, installed packages and (on UEFI) the mounted EFI partition and bootloader. It asks you to type `REPAIR`, then restores Synterra's desktop, switches the login service to SDDM and generates fstab with a backup. If no regular user was created, it prompts for a new administrator account and password inside the VM. It does not partition or format disks. Wait for `Synterra recovery finished` before shutting down and removing the ISO. If it stops at a guard check, retain the live session and inspect the reported condition.

## Files

- scripts/: verified-bootstrap builder, Arch builder, profile generator and theme validator.
- desktop/: native Qt Synterra Hub, Glass widget plugin and preview checks.
- `profile/packages.txt`: extra packages layered onto upstream Arch releng.
- `profile/airootfs/`: branding, live-session configuration and desktop defaults.
- `assets/wallpapers/`: the Variscite default, its generation prompt and supplied Prism originals.
- `assets/grub/`: GRUB layout, live loader and BIOS splash artwork.
- `docs/BUILD-STATUS.md`: actual validation and VMware status.

## Rust development tools

The project's artwork generator, source validator and bootstrap signature regression are Rust utilities in `src/`. Generated desktop assets are committed, so the ISO builder can use them directly. Archiso's build and mount orchestration remains Bash. The Synterra package manifest includes Rust and its Cargo provider; upstream desktop packages may still use their own language runtimes.

In Manjaro, install Rust using the official rustup installer as your normal user:

```bash
bash scripts/install-rust.sh
source "$HOME/.cargo/env"
```

A native linker is also required: install Manjaro's `base-devel` package group if it is missing. Run the utilities with the committed dependency lockfile:

```bash
cargo run --locked -- generate-artwork
cargo run --locked -- validate
cargo run --locked -- test-bootstrap-signature
cargo run --locked -- test-installer
```

The signature regression requires GPG and uses throwaway keys. Windows builds use Rust with Visual Studio's C++ tools; run Cargo from a Developer PowerShell or Developer Command Prompt so Microsoft's linker is selected.

## Upstream and licensing

Uses [Archiso](https://wiki.archlinux.org/title/Archiso), [KDE Plasma styles](https://develop.kde.org/docs/plasma/theme/) and [Aurorae](https://develop.kde.org/docs/plasma/aurorae/). Synterra is an independent derivative; it is not an official Arch, Manjaro or Microsoft product. Original code and vector artwork in this repository are MIT licensed. Wallpaper ownership remains with their creator; their inclusion here does not grant redistribution rights. Upstream packages retain their own licenses.

