[![C/C++ CI](https://github.com/tikkel/xdigger/actions/workflows/c-cpp.yml/badge.svg)](https://github.com/tikkel/xdigger/actions/workflows/c-cpp.yml)
[![CodeQL](https://github.com/tikkel/xdigger/actions/workflows/codeql.yml/badge.svg)](https://github.com/tikkel/xdigger/actions/workflows/codeql.yml)

# XDigger is a game for UNIX-XWindows.

Original programmed by:<br>
Alexander Lang (lang@mueritz-comp.de)<br>
Jan Fricke (fricke@rz.uni-greifswald.de) (KC85-sound emulation)<br>

## XDigger is the X-version of the (KC85-)Digger game. You are a little (digger-)man and have to collect diamonds.

Digger was originally developed for the KC 85/3 and KC 85/4.<br>
The program code was by Alexander Lang, the graphics were by Martin Guth, and the title graphic was by Stefan Dahlke.<br>
The levels were developed by Thomas Carstens, Andrea Ernert, Martin Guth, Alexander Lang and Heiko Schade.

* The <b>arrow keys</b> will move the man
* <b>Esc</b> or <b>C-b</b> restarts the level
* <b>x</b> or <b>m</b> returns to the main menu
* <b>q</b> exits the game
* <b>+</b> and <b>-</b> will change the size of the window
* At the start screen: <b>p</b> for play, <b>l</b> for level preview and <b>e</b> for level editor

<hr>

<b>Start screen</b><br>
<img src="./screenshots/digger_startscreen.png"/><br>
<b>In game</b><br>
<img src="./screenshots/digger_ingame.png"/><br>
<b>Level editor</b><br>
<img src="./screenshots/digger_leveleditor.png"/>

<hr>

## Parameters and options

Run `./xdigger --help` to show the built-in help.

| Option | Description |
| --- | --- |
| `-display display` | Connect to an X11 display. |
| `-N` | Set the window size multiplier, where `-1` is 320×256, `-2` 640×512 (default), `-3` 960×768, and `-4` 1280×1024. |
| `-iconmove` / `-noiconmove` | Enable or disable icon changes while playing. |
| `-blink` / `-noblink` | Enable or disable diamond blinking. |
| `-vert240` | Use a vertical resolution of 240 instead of 256. |
| `-standardcolor` | Use the standard X11 color allocation. |
| `-sound device` | Select sound: `pipewire`, `dsp`, `audio`, `xbell`, `rplay`, `nas`, `auto`, or `off`. `auto` prefers PipeWire when available. |
| `--pipewire` | Shortcut for `-sound pipewire`. |
| `--nosound` | Disable sound. |
| `-levelfilename file` or `-f file` | Start with a specific level file. |
| `--laszlo` | Enable Laszlo mode. |
| `-d` | Enable debug output. |
| `-v`, `--version` | Show the XDigger version. |
| `-?`, `-h`, `--help` | Show command-line help. |

Example:

```bash
./xdigger -3 -vert240 -d
```

## Build and run

XDigger is a classic X11 program. Under Wayland it runs via XWayland
automatically. Copy the block for your distribution.

### Ubuntu / Debian

```bash
sudo apt install xutils-dev libx11-dev libxext-dev make gcc libpipewire-0.3-dev pkg-config
git clone https://github.com/tikkel/xdigger.git
cd xdigger
xmkmf
make
./xdigger -3 -vert240 -d
```

`libpipewire-0.3-dev` and `pkg-config` are required for PipeWire sound output.
PipeWire has been the default sound server on Ubuntu since 22.10 and is
preferred automatically by `-sound auto`.

Legacy sound (optional, for OSS emulation): `sudo apt install libfuse2 osspd osspd-pulseaudio`

### CachyOS / Arch

```bash
sudo pacman -S --needed base-devel imake libx11 libxext pipewire
git clone https://github.com/tikkel/xdigger.git
cd xdigger
xmkmf
make
./xdigger -3 -vert240 -d
```

The `pipewire` package contains the headers (`libpipewire-0.3`) required for
PipeWire sound output. `pkg-config` (`pkgconf`) is part of `base-devel`.
PipeWire is already the standard sound server on CachyOS/Arch and is preferred
automatically by `-sound auto`.

Legacy sound (optional, for OSS emulation): `sudo pacman -S osspd osspd-pulseaudio`

### System install/uninstall (both distributions)

```bash
sudo make install
sudo make install.man
make uninstall
make uninstall.man
```

### Build packages

The repository contains packaging files for Debian and CachyOS/Arch Linux.
Do not publish a package without testing it in a clean environment or virtual machine.

#### Debian package

Install the Debian packaging tools and build the binary package:

```bash
sudo apt install build-essential debhelper devscripts xutils-dev libx11-dev libxext-dev \
  libpipewire-0.3-dev pkg-config
cd xdigger
dpkg-buildpackage --no-sign -b
```

The package is created in the parent directory, for example:

```text
xdigger_1.0.11-1_amd64.deb
```

Test installation and removal in a Debian or Ubuntu environment:

```bash
sudo apt install ../xdigger_1.0.11-1_amd64.deb
xdigger --help
sudo apt remove xdigger
```

Optional package checks:

```bash
lintian ../xdigger_1.0.11-1_amd64.deb
```

#### CachyOS / Arch package

From the repository directory, install missing build dependencies and create the package:

```bash
sudo pacman -S --needed base-devel imake libx11 libxext pipewire
cd xdigger
makepkg -s
```

The package file is created in the project directory, for example:

```text
xdigger-1.0.11-1-x86_64.pkg.tar.zst
```

Install and test the package:

```bash
sudo pacman -U xdigger-1.0.11-1-x86_64.pkg.tar.zst
xdigger --help
xdigger -4 -vert240
```

Verify the installed files and package metadata:

```bash
pacman -Qi xdigger
pacman -Ql xdigger
```

Remove the test installation with:

```bash
sudo pacman -R xdigger
```

Before committing, remove the generated build and package artifacts:

```bash
rm -rf pkg src xdigger
rm -f *.pkg.tar.zst *.pkg.tar.zst.sig
make clean
git status --short
```

Do not remove the package file if it should be kept separately for a GitHub release.

## Levels created by ##

| Level | Author |
| ---: | :--- |
| 1 | Heiko Schade |
| 2 | Heiko Schade |
| 3 | Heiko Schade |
| 4 | Martin Guth |
| 5 | Martin Guth |
| 6 | Martin Guth |
| 7 | — |
| 8 | — |
| 9 | — |
| 10 | — |
| 11 | — |
| 12 | — |
| 13 | ?2 |
| 14 | — |
| 15 | Heiko Schade |
| 16 | Thomas Carstens |
| 17 | Alexander Lang |
| 18 | — |
| 19 | Alexander Lang |
| 20 | — |
| 21 | Alexander Lang |
| 22 | Martin Guth |
| 23 | — |
| 24 | Alexander Lang |
| 25 | Alexander Lang |
| 26 | Martin Guth |
| 27 | Martin Guth |
| 28 | — |
| 29 | Alexander Lang |
| 30 | Alexander Lang |
