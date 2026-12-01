# OpenMediaVault UGREEN Control

Experimental native OMV 8 plugin for Debian 13 and UGREEN DXP6800 Pro.

## v0.1.0

Administrator-only DAY, NIGHT, OFF and RESTART actions and live status of the existing LED services. Requires the separately installed [ugreen-led-complete](https://github.com/Damien91070/ugreen-led-control) >= 1.0.4. No new driver, systemd service or LED configuration changes on installation.

## Build and test

```bash
bash scripts/build-deb.sh
apt -s install ./dist/openmediavault-ugreen-control_0.1.0-3_all.deb
```

Review the simulation before installing on a test system. Navigate to System → UGREEN Control → LEDs. Refresh after each action. NIGHT and OFF stop the existing LED monitoring services. Restore DAY after testing.

Uninstall with `apt remove openmediavault-ugreen-control`. Do not autoremove without reviewing the proposed changes.

## Roadmap

- 0.1.0: mode control and service status.
- 0.2.0: disk/network RGB and brightness; preserve warning colors.
- 0.3.0: power LED customization.
- 0.4.0: day/night scheduling.
- 1.0.0: stable LED management.
- 2.0.0: fan management with thermal safeguards, after hardware validation.

GPL-3.0-only. Existing LED runtime remains independently licensed under MIT. This development version has not yet been validated in a running OMV web interface.
