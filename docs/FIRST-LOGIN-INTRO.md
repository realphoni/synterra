# Amethyst pre-login introduction

Synterra 4.0 Build 3015 includes the approved 60-second introduction: extruded
Montserrat welcome lettering flying toward the camera, Spanish “Bienvenido” as
the final welcome, a top-to-bottom box turn and a thicker custom purple glass 4.
The original violin-style string theme is included in the movie.

## Before sign-in

On an installed system, SDDM shows the introduction before revealing the sign-in
form. Finishing the movie, choosing **Skip intro**, Escape or Space records
completion once per installation. Later greeter starts open the form directly.
This replaces the previous per-user, after-login automatic playback.

Completion is saved by the unprivileged SDDM account in
`/var/lib/sddm/synterra-intro.ini`, section `Amethyst3015`. No account is logged
in by the intro. Username/password submission is disabled while it is visible.
The greeter resumes its normal authentication once it ends or is skipped.

Missing media, decoding errors, failure to start within 15 seconds, a 75-second
playback limit, or a failed optional player component reveal the sign-in form.
Failed playback does not mark completion. Qt Multimedia is loaded separately
from the form so an unavailable media module does not prevent sign-in.

The player uses the greeter's available audio output at an application volume
of 65%; it never changes system volume or mute. If the greeter has no audio
output, the video plays silently. Music before login depends on the system's
greeter audio support; no extra audio privileges are granted.

Automatic playback is disabled on the live ISO. Installed payloads enable it
through the theme's `introEnabled=true`; the live theme keeps it false. Autologin
bypasses the greeter and therefore bypasses this intro. Desktop login opens
Welcome directly. To replay the approved movie manually with normal session
audio, run `synterra-intro` as your regular account.

## Approved media

The movie remains `assets/intro/amethyst-3015.mp4`, SHA-256:
`b65765f322bbcaf17176dfca960f81f7dad413048c96baf5ebc126be3802cd58`.
It is installed under `/usr/share/synterra/intro/` in both the live image and
installed desktop payload. Its content has not changed in the pre-login revision.

The footage is 1920 × 1080 at 30 fps, with stereo AAC audio. No recording or
samples from Bytecry are included. Original animation/composition sources are
retained under `assets/intro/source/`; the media's license is alongside the movie.
The numeral is a custom vector shape. Font files used to render the welcome
sequence are not required by the installed player.

## Validation

The actual login QML is exercised with an isolated state file and an unprivileged
account. Checks cover live suppression, hidden/blocked authentication during
playback, a visibly rendered greeting, Escape skip, saved completion across
greeter recreation, natural completion and missing-media/component fallback.
A short excerpt is used for these control-flow tests; the native manual player
also decoded the complete unchanged 60-second movie in the earlier build.

A full disk installation, real greeter audio and first-boot hardware behavior
remain separate validation steps. Test fixtures never create a real login.
