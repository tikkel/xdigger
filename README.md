[![C/C++ CI](https://github.com/tikkel/xdigger/actions/workflows/c-cpp.yml/badge.svg)](https://github.com/tikkel/xdigger/actions/workflows/c-cpp.yml)
[![CodeQL](https://github.com/tikkel/xdigger/actions/workflows/codeql.yml/badge.svg)](https://github.com/tikkel/xdigger/actions/workflows/codeql.yml)

# XDigger is a game for UNIX-XWindows.

Original programmed by:<br>
Alexander Lang (lang@mueritz-comp.de)<br>
Jan Fricke (fricke@rz.uni-greifswald.de) (KC85-sound emulation)<br>

## XDigger is the X-version of the (KC85-)Digger game. You are a little (digger-)man and have to collect diamonds.

Digger was originally developed for the KC 85/3 and KC 85/4.<br>
The program code was by Alexander Lang, the graphics were by Martin Guth, the titlegraphic by Stefan Dahlke.<br>
The levels were developed by Thomas Carstens, Andrea Ernert, Martin Guth, Alexander Lang and Heiko Schade.

* The <b>arrow keys</b> will move the man
* <b>Esc</b> or <b>C-b</b> restarts the level
* <b>x</b> or <b>m</b> returns to the main menu
* <b>q</b> exits the game
* <b>+</b> and <b>-</b> will change the size of the window
* At startscreen: <b>p</b> for play, <b>l</b> for Levelpreview and <b>e</b> for Leveleditor

<hr>

<b>Startscreen</b><br>
<img src="./screenshots/digger_startscreen.png"/><br>
<b>Ingame</b><br>
<img src="./screenshots/digger_ingame.png"/><br>
<b>Leveleditor</b><br>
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

`libpipewire-0.3-dev` und `pkg-config` werden für die PipeWire-Soundausgabe
benötigt. PipeWire ist seit Ubuntu 22.10 der Standard-Soundserver und wird
von `-sound auto` automatisch bevorzugt.

Legacy sound (optional, für OSS-Emulation): `sudo apt install libfuse2 osspd osspd-pulseaudio`

### CachyOS / Arch

```bash
sudo pacman -S --needed base-devel imake libx11 libxext pipewire
git clone https://github.com/tikkel/xdigger.git
cd xdigger
xmkmf
make
./xdigger -3 -vert240 -d
```

Das Paket `pipewire` enthält die Header (`libpipewire-0.3`) und wird für die
PipeWire-Soundausgabe benötigt. `pkg-config` (`pkgconf`) ist Teil von
`base-devel`. Auf CachyOS/Arch ist PipeWire bereits der Standard-Soundserver
und wird von `-sound auto` automatisch bevorzugt.

Legacy sound (optional, für OSS-Emulation): `sudo pacman -S osspd osspd-pulseaudio`

### System install/uninstall (both distributions)

```bash
sudo make install
sudo make install.man
make uninstall
make uninstall.man
```

## Levels created by ##

| Level | Autor |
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
