# OpenMediaVault Ugreen LED Control

Native OMV 8 plugin for Debian 13 and UGREEN DXP6800 Pro.

## v1.0.0

Administrator-only Day mode, Night mode, LEDs off and Reapply saved LED mode actions, with live status of the existing LED services. Requires the separately installed [ugreen-led-complete](https://github.com/Damien91070/ugreen-led-control) >= 1.0.4. No new driver, systemd service or LED configuration changes on installation.

This release retains the tested v0.1.0 functionality under the new LED-specific package and RPC names. RGB editing and fan control are not included.

## Build and test

```bash
bash scripts/build-deb.sh
apt -s install ./dist/openmediavault-ugreen-led-control_1.0.0-1_all.deb
```

Review the simulation before installing. Navigate to System → UGREEN LED Control → LEDs. Refresh after each action. NIGHT and OFF stop the existing LED monitoring services. Restore DAY after testing.

## Migration from the old package name

The new package conflicts with and replaces `openmediavault-ugreen-control`. Review the APT simulation before installing; the old plugin should be removed and the separate LED runtime retained. Historical release binaries are not rebuilt by renaming their filenames.

Uninstall with `apt remove openmediavault-ugreen-led-control`. Do not autoremove without reviewing the proposed changes.

GPL-3.0-only. Existing LED runtime remains independently licensed under MIT.
