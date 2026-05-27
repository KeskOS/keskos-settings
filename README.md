# keskos-settings

`keskos-settings` is the KeskOS settings application package. It adds custom KDE System Settings modules, launchers, and a privileged helper for branding, browser, panel, splash, and top-bar controls.

## What this is

This repository builds the package that extends KDE System Settings with KeskOS-specific KCMs and support files so desktop customization and identity controls feel native inside Plasma.

## Role in KeskOS

GUI app package.

## Package name

```txt
Package: keskos-settings
Repo: [keskos]
Architecture: x86_64
```

## What it installs or provides

- Installs custom KCM modules through the CMake/KDE install step.
- Installs the privileged helper at `/usr/lib/kesk/kesk-settings-helper`.
- Installs `/usr/local/bin/keskos-about`, the polkit action `org.keskos.settings.policy`, and About page QML under `/usr/share/keskos/about/AboutKeskOS.qml`.
- Installs GUI launchers `kesk-settings.desktop`, `systemsettings.desktop`, and `keskos-about.desktop`.

## Commands and launchers

- `systemsettings` launches KDE System Settings with the KeskOS modules installed.
- `kesk settings`, `kesk settings <kcm-module>`, and `kesk settings --dry-run` route into the same settings surface when `keskos-tools` is installed.
- `kesk-settings-helper set-sddm-theme <theme>` changes the active SDDM theme.
- `kesk-settings-helper set-sddm-background <theme> <background>` rewrites the theme background.
- `kesk-settings-helper set-plymouth-theme <theme>`, `set-quiet-boot on|off`, `set-boot-splash-duration <seconds>`, and `rebuild-initramfs` manage boot visuals.

## Config, logs, and state

- Privileged changes use the polkit policy at `/usr/share/polkit-1/actions/org.keskos.settings.policy`.
- Backups created by `kesk-settings-helper` are stored under `/var/lib/kesk/settings-backups`.
- The package does not maintain a dedicated log directory of its own; helper failures are reported on stderr or through the calling GUI.
- No systemd service or timer units are shipped by the package.

## Dependencies

- Runtime dependencies: `kcmutils`, `kde-cli-tools`, `kirigami`, `python`, `systemsettings`, and `xdg-utils`.
- Optdepends: `keskos-tools` for the full repair/top-bar/helper integration inside the app.
- Build uses CMake, Qt, KDE Frameworks, and the makedepends declared in `PKGBUILD`.

## Build

```bash
makepkg -s --noconfirm
sudo pacman -U ./keskos-settings-*.pkg.tar.zst
```

## Packaging notes

- This package provides, conflicts with, and replaces `kesk-settings-kcms`.
- The repo stays separate from `keskos-tools` and `keskos-welcome` because it has its own GUI lifecycle and build toolchain.
- Package name stays `keskos-settings` in the pacman repo.

## Troubleshooting

- If a privileged action fails, verify the polkit policy is installed and the helper can prompt for authentication.
- If theme or boot changes do not apply, check whether the target files under `/etc/sddm.conf.d`, `/etc/default/grub`, `/boot/loader/entries`, or `/etc/kernel/cmdline` were rewritten as expected.
- If a KCM is missing, verify the KDE install step completed and that the module metadata JSON was installed.

## Docs website export notes

- Good website split: overview, KCM module list, helper-command reference, and privileged-action troubleshooting.
- Keep the helper subcommand list in sync with the actual argparse parser when adding features.
