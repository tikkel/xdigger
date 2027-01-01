# Maintainer: Marko Klingner <dr.tikkel@gmail.com>

pkgname=xdigger
pkgver=1.0.11
pkgrel=1
pkgdesc='Classic Digger game for X11'
arch=('x86_64' 'i686' 'aarch64')
url='https://github.com/tikkel/xdigger'
license=('GPL-2.0-or-later')
depends=('libx11' 'libxext' 'pipewire')
makedepends=('imake' 'pkgconf' 'base-devel' 'git')
source=("git+$url.git")
sha256sums=('SKIP')

prepare() {
  cd "${srcdir}/${pkgname}"
  xmkmf
}

build() {
  cd "${srcdir}/${pkgname}"
  make
}

package() {
  cd "${srcdir}/${pkgname}"

  install -Dm755 xdigger "${pkgdir}/usr/bin/xdigger"
  install -Dm644 xdigger._man "${pkgdir}/usr/share/man/man6/xdigger.6"
  install -Dm644 xdigger.desktop "${pkgdir}/usr/share/applications/xdigger.desktop"
  install -Dm644 pixmaps/xdigger.xpm "${pkgdir}/usr/share/pixmaps/xdigger.xpm"
  install -Dm644 xdigger.level "${pkgdir}/usr/lib/X11/xdigger/xdigger.level"
  install -Dm666 xdigger.hiscore "${pkgdir}/var/X11R6/scores/xdigger.hiscore"

  install -Dm644 audio/diamond.au "${pkgdir}/usr/lib/X11/xdigger/diamond.au"
  install -Dm644 audio/step.au "${pkgdir}/usr/lib/X11/xdigger/step.au"
  install -Dm644 audio/stone.au "${pkgdir}/usr/lib/X11/xdigger/stone.au"

  install -Dm644 COPYING "${pkgdir}/usr/share/licenses/${pkgname}/COPYING"
  install -Dm644 README.md "${pkgdir}/usr/share/doc/${pkgname}/README.md"
  install -Dm644 ChangeLog "${pkgdir}/usr/share/doc/${pkgname}/ChangeLog"
}
