[![C/C++ CI](https://github.com/tikkel/xdigger/actions/workflows/c-cpp.yml/badge.svg)](https://github.com/tikkel/xdigger/actions/workflows/c-cpp.yml)
[![CodeQL](https://github.com/tikkel/xdigger/actions/workflows/codeql.yml/badge.svg)](https://github.com/tikkel/xdigger/actions/workflows/codeql.yml)

# XDigger is a game for UNIX-XWindows.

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

## Build and run

XDigger is a classic X11 program. Under Wayland it runs via XWayland
automatically. Copy the block for your distribution.

### Ubuntu / Debian

```bash
sudo apt install xutils-dev libx11-dev libxext-dev make gcc
git clone https://github.com/tikkel/xdigger.git
cd xdigger
xmkmf
sed -i 's/-D_BSD_SOURCE -D_SVID_SOURCE/-D_DEFAULT_SOURCE/g' Makefile
make
./xdigger -3 -vert240 -d
```

Optional sound: `sudo apt install libfuse2 osspd osspd-pulseaudio`

### CachyOS / Arch

```bash
sudo pacman -S --needed base-devel imake libx11 libxext
git clone https://github.com/tikkel/xdigger.git
cd xdigger
xmkmf
sed -i 's/-D_BSD_SOURCE -D_SVID_SOURCE/-D_DEFAULT_SOURCE/g' Makefile
make
./xdigger -3 -vert240 -d
```

Optional sound: `sudo pacman -S osspd osspd-pulseaudio`

### System install/uninstall (both distributions)

```bash
sudo make install
sudo make install.man
make uninstall
make uninstall.man
```

<hr>

Levels created by:<br>
 1 Heiko Schade
 2 Heiko Schade
 3 Heiko Schade
 4 Martin Guth
 5 Martin Guth
 6 Martin Guth
 7
 8
 9
10
11
12
13 ?2
14
15 Heiko Schade
16 Thomas Carstens
17 Alexander Lang
18
19 Alexander Lang
20
21 Alexander Lang
22 Martin Guth
23
24 Alexander Lang
25 Alexander Lang
26 Martin Guth
27 Martin Guth
28
29 Alexander Lang
30 Alexander Lang


Original programmed by:<br>
Alexander Lang (lang@mueritz-comp.de)<br>
Jan Fricke (fricke@rz.uni-greifswald.de) (KC85-sound emulation)<br>
