# OpenMediaVault Ugreen LED Control

Experimental native OMV 8 plugin for Debian 13 and UGREEN DXP6800 Pro.

## v0.1.0

Administrator-only DAY, NIGHT, OFF and RESTART actions and live status of the existing LED services. Requires the separately installed [ugreen-led-complete](https://github.com/Damien91070/ugreen-led-control) >= 1.0.4. No new driver, systemd service or LED configuration changes on installation.

## Build and test

```bash
bash scripts/build-deb.sh
apt -s install ./dist/openmediavault-ugreen-led-control_0.1.0-3_all.deb
```

Review the simulation before installing on a test system. Navigate to System → UGREEN Control → LEDs. Refresh after each action. NIGHT and OFF stop the existing LED monitoring services. Restore DAY after testing.

Uninstall with `apt remove openmediavault-ugreen-led-control`. Do not autoremove without reviewing the proposed changes.

## Roadmap

- 0.1.0: mode control and service status.

GPL-3.0-only. Existing LED runtime remains independently licensed under MIT. This development version has not yet been validated in a running OMV web interface.
