# Synterra Setup

Synterra Setup is the native Qt installer frontend introduced with Synterra 2.0
final. Open **Install Synterra** on the live desktop. It checks the live
environment, installer backend, desktop payload and terminal, explains local
accounts, and requires acknowledgement before opening the installation terminal.
It runs as the desktop user; administrator authentication happens in the terminal.

This first version uses Archinstall for disk selection, partitioning and local
account creation, followed by Synterra's Rust desktop finalization. It is not a
new partitioning engine. Review the disk summary, retain KDE Plasma and the
Synterra packages, and choose **Exit** at Archinstall completion. Wait for
**Synterra installation finished** before shutting down and removing the ISO.
Setup does not infer success from opening or closing a terminal.

For a partially installed system still mounted at `/mnt/synterra-install`, choose
**Finish or repair**. The recovery backend validates the mount and installed
system before asking for `REPAIR`; it does not repartition. Keep the live session
running if installation stops. Do not start a second partitioning run to repair
an already installed system.

## PT Accounts boundary

The provider definitions in `desktop/setup.cpp` keep local Linux administration
separate from online account linking. Only the local provider is available in
this release. There is no PT sign-in button, network authentication request,
password collection or token persistence in Setup yet.

PT Accounts uses external browser authorization, PKCE S256, independent random
state, exact registered
callbacks, short-lived one-use authorization codes, bearer sessions and
revocation. Atlas client IDs, routes, scopes and callbacks are specific to Atlas
and must not be reused for Synterra.

Before enabling the PT provider, register a dedicated Synterra client and its
callback with PT Accounts. Implement browser authorization and callback/state
validation, cancellation, expiry, revocation and OS-protected token storage. Link
after local account creation in the installed user's session, never in the root
partitioning process. Do not send PT passwords, tokens or browser cookies through
callbacks, shell arguments, installation logs or the live ISO. A PT service outage
must not prevent signing in to the local administrator or repairing the system.

## Validation

`synterra-setup --self-test` exercises navigation, prerequisites, acknowledgement
and fixed install/repair arguments without launching any installation.
`synterra-setup --preview --screenshot /absolute/output.png` is non-destructive.
Neither test certifies a complete disk installation or PT authentication.
