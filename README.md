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

XDigger is a classic X11 program and can be compiled on most modern Linux
distributions. It uses Xlib/Xext and needs no toolkit. Under Wayland
compositors it runs via XWayland automatically.

### Ubuntu / Debian

Install the following dependencies:

* xutils-dev libx11-dev libxext-dev
* make
* gcc
* libfuse2 osspd osspd-pulseaudio (for local sound, optional)

Compile and run:

* xmkmf
* sed -i 's/-D_BSD_SOURCE -D_SVID_SOURCE/-D_DEFAULT_SOURCE/g' Makefile (Imake bug workaround)
* make
* ./xdigger -h
* ./xdigger -3 -vert240 -d
* make install (as root)
* make install.man (as root)

If the compiler reports an error about an incompatible signal handler
type in `TimerHandler` (recent GCC versions, e.g. GCC 14 on Ubuntu
24.04, treat this as an error instead of a warning), apply the
following fix before `make`:

* sed -i 's/void TimerHandler()/void TimerHandler(int sig)/' xdigger.c

### CachyOS / Arch

Install the following dependencies:

* base-devel
* imake
* libx11 libxext

Example:

    sudo pacman -S --needed base-devel imake libx11 libxext

`base-devel` brings in `gcc` and `make`. The sound packages
(`osspd`, `libfuse2`) can be skipped if sound is not required.

Clone, compile and run:

    git clone https://github.com/tikkel/xdigger.git
    cd xdigger
    xmkmf
    sed -i 's/-D_BSD_SOURCE -D_SVID_SOURCE/-D_DEFAULT_SOURCE/g' Makefile
    sed -i 's/void TimerHandler()/void TimerHandler(int sig)/' xdigger.c
    make
    ./xdigger -h
    ./xdigger -3 -vert240 -d

The second `sed` command is a fix for a GCC type error (`signal()`
expects a handler with an `int` argument) that occurs on modern GCC
versions such as GCC 14. Without it, the compilation aborts with
"passing argument 2 of 'signal' from incompatible pointer type".

### Running under Wayland / XWayland

XDigger is a pure X11 program. On a Wayland desktop it runs via
XWayland; no change to the source code is necessary as long as
XWayland is active. Check your session with:

    echo $XDG_SESSION_TYPE

If this prints `wayland`, XWayland is normally running (on CachyOS and
Ubuntu it is preinstalled and started by the compositor). Then start
the game directly:

    ./xdigger -3 -vert240 -d

### Sound

Out of the box XDigger uses OSS (`/dev/dsp`, `/dev/audio`). On modern
systems without OSS, the game falls back to `xbell` (the X11 bell),
which is unreliable under Wayland. To get sound via PulseAudio or
PipeWire, install `osspd` and `osspd-pulseaudio` (or the corresponding
package on your distribution). A native PipeWire backend is not part
of the upstream source.

If you want to use NAS (Network Audio System) or RPlay, edit the
`configure.h` file first.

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