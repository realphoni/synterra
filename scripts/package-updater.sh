#!/usr/bin/env bash
set -Eeuo pipefail
repo=$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")/.." && pwd)
destination=${1:-$repo/out}
stage=$(mktemp -d)
trap 'rm -rf -- "$stage"' EXIT
name=synterra-updater-2.0-linux-x86_64
mkdir -p "$stage/$name" "$destination"
for executable in synterra-updates synterra-release-update; do
    install -m755 "$repo/target/updater/$executable" "$stage/$name/$executable"
done
cat > "$stage/$name/README.txt" <<'README'
Synterra 2.0 updater compatibility update (x86_64 Synterra only)

Earlier 2.0 development updaters understand numbered builds only. This archive
updates the updater and its verification helper so they can recognize final
releases without a build number. It does not upgrade the desktop by itself.

Verify SHA256SUMS.updater before extracting. Close Synterra Updates, then run:
  sudo pacman -Syu qt6-base libarchive
  sudo install -Dm755 synterra-updates /usr/local/bin/synterra-updates
  sudo install -Dm755 synterra-release-update /usr/local/libexec/synterra-release-update

Open Synterra Updates normally from Start. Once the final 2.0 release is
published, it downloads the verified desktop package and asks before installing.
The root helper checks the release, checksum, package contents and version again.
Your account, browser profile and desktop preferences are retained.
README
install -m644 "$repo/LICENSE" "$stage/$name/LICENSE"
tar -C "$stage" -czf "$destination/$name.tar.gz" "$name"
(cd "$destination" && sha256sum "$name.tar.gz" > SHA256SUMS.updater)
echo "Packaged $name.tar.gz"
