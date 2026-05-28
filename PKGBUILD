pkgname=keskos-settings
pkgver=0.1.0
pkgrel=2
pkgdesc="KeskOS System Settings modules, launchers, and privileged settings helper"
arch=(x86_64)
url="https://github.com/memegeko/keskos"
license=(GPL-3.0-or-later)
depends=(
  kcmutils
  kde-cli-tools
  keskos-release
  kirigami
  python
  systemsettings
  xdg-utils
)
makedepends=(
  cmake
  extra-cmake-modules
  gcc
  kcmutils
  kcoreaddons
  qt6-base
  qt6-declarative
)
provides=(kesk-settings-kcms)
conflicts=(kesk-settings-kcms)
replaces=(kesk-settings-kcms)
optdepends=('keskos-tools: enables the full repair, top-bar, and launcher helper integration inside Kesk Settings')
source=()
sha256sums=()

build() {
  local source_dir="${startdir}/files/kcm-src"

  cmake -B "${srcdir}/build" -S "${source_dir}" \
    -DCMAKE_BUILD_TYPE=None \
    -DCMAKE_INSTALL_PREFIX=/usr
  cmake --build "${srcdir}/build"
}

package() {
  local srcroot="${startdir}/files"

  DESTDIR="${pkgdir}" cmake --install "${srcdir}/build"

  install -D -m 755 "${srcroot}/airootfs/usr/lib/kesk/kesk-settings-helper" "${pkgdir}/usr/lib/kesk/kesk-settings-helper"
  install -D -m 755 "${srcroot}/airootfs/usr/local/bin/keskos-about" "${pkgdir}/usr/local/bin/keskos-about"
  install -D -m 644 "${srcroot}/airootfs/usr/share/polkit-1/actions/org.keskos.settings.policy" "${pkgdir}/usr/share/polkit-1/actions/org.keskos.settings.policy"
  install -D -m 644 "${srcroot}/desktop/kesk-settings.desktop" "${pkgdir}/usr/share/applications/kesk-settings.desktop"
  install -D -m 644 "${srcroot}/desktop/systemsettings.desktop" "${pkgdir}/usr/share/applications/systemsettings.desktop"
  install -D -m 644 "${srcroot}/desktop/keskos-about.desktop" "${pkgdir}/usr/share/applications/keskos-about.desktop"
  install -D -m 644 "${srcroot}/configs/about/AboutKeskOS.qml" "${pkgdir}/usr/share/keskos/about/AboutKeskOS.qml"

  install -d "${pkgdir}/usr/share/keskos/source/configs/about"
  install -m 644 "${srcroot}/configs/about/AboutKeskOS.qml" "${pkgdir}/usr/share/keskos/source/configs/about/AboutKeskOS.qml"
}
