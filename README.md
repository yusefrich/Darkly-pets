# Darkly Pets

![Pet](kdecoration/pet.svg)

A companion window decoration for [Darkly](https://github.com/Bali10050/Darkly) on KDE Plasma 6. Choose **Darkly Pets** for a pet beside the window controls or switch back to **Darkly** at any time.

KWin uses one decoration at a time. This plugin includes the decoration drawing code from Darkly 0.6.4 and shares the installed Darkly settings panel and configuration. Changes to shared settings affect both decorations. The application style, effects and original decoration stay under your package manager’s control.

## Install on Arch Linux

Install Darkly first. If you already have it, skip the first command.

```sh
yay -S darkly
sudo pacman -S --needed base-devel cmake extra-cmake-modules kwin vulkan-headers qt6-svg kdecoration kconfigwidgets kguiaddons kiconthemes kwindowsystem ki18n
./install.sh
```

Run the script from this checkout as your regular user. It asks for sudo only to copy org.kde.darklypets.so into Qt 6's system decoration directory. Reopen System Settings → Colors & Themes → Window Decorations, select **Darkly Pets** and apply. The outside click handler uses KWin’s native input API. Rebuild after KWin upgrades before enabling the plugin again.

[Add your own pet](PETS.md) with a transparent PNG. No rebuild needed.

## Remove

Select **Darkly** or another decoration first. Run `./uninstall.sh` from this checkout. This removes only the manually installed Pets plugin and keeps your local artwork and settings.

## Packaging

Use `cmake -S . -B build -DCMAKE_INSTALL_PREFIX=/usr`, then `cmake --build build` and `DESTDIR="$pkgdir" cmake --install build`. The sole install target is the Pets decoration. Depend on Darkly and Qt 6 SVG support.
