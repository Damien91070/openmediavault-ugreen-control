#!/usr/bin/env bash
set -euo pipefail
root="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
version="1.0.0-1"
staging="$(mktemp -d)"
chmod 0755 "$staging"
trap 'rm -rf "$staging"' EXIT
mkdir -p "$staging/DEBIAN" "$root/dist" "$staging/usr/share/doc/openmediavault-ugreen-led-control"
cp -a "$root/usr/." "$staging/usr/"
gzip -n -9 -c "$root/debian/changelog" > "$staging/usr/share/doc/openmediavault-ugreen-led-control/changelog.Debian.gz"
cp "$root/LICENSE" "$staging/usr/share/doc/openmediavault-ugreen-led-control/copyright"
cat > "$staging/DEBIAN/control" <<CONTROL
Package: openmediavault-ugreen-led-control
Version: ${version}
Section: admin
Priority: optional
Architecture: all
Maintainer: Damien91070 <root@localhost>
Depends: openmediavault (>= 8), openmediavault (<< 9), ugreen-led-complete (>= 1.0.4)
Description: Native OpenMediaVault 8 UI for UGREEN LED control
 Administrator-only status and day/night/off/restart actions.
Conflicts: openmediavault-ugreen-control
Replaces: openmediavault-ugreen-control
XB-Plugin-Section: utilities
CONTROL
for file in postinst postrm triggers; do
  cp "$root/debian/$file" "$staging/DEBIAN/$file"
done
chmod 0755 "$staging/DEBIAN/postinst" "$staging/DEBIAN/postrm"
find "$staging/usr" -type d -exec chmod 0755 {} +
find "$staging/usr" -type f -exec chmod 0644 {} +
dpkg-deb --root-owner-group --build "$staging" "$root/dist/openmediavault-ugreen-led-control_${version}_all.deb"
