#!/bin/sh
# Memasang Crossmatch dari paket rilis ke ~/.local. Pakai: ./install.sh
set -eu
here=$(cd "$(dirname "$0")" && pwd)
wgpu_sha=95a4d90c071005a98d03eab348beaa6b07e16eb00d1dcdb9f8348f75eb97ec5a
wgpu_url=https://github.com/gfx-rs/wgpu-native/releases/download/v29.0.1.1/wgpu-linux-x86_64-release.zip

[ "$(uname -sm)" = "Linux x86_64" ] || { echo "Crossmatch needs Linux x86-64." >&2; exit 1; }

missing=$(ldd "$here/crossmatch" 2>&1 | grep 'not found' | grep -v libwgpu_native || true)
if [ -n "$missing" ]; then
  echo "$missing" >&2
  echo "Some libraries are missing. On Ubuntu 24.04, run this, then try again:" >&2
  echo "  sudo apt install git curl unzip libxcb1 libxcb-randr0 libwayland-client0 libxkbcommon0 libharfbuzz0b libfontconfig1 libfreetype6 mesa-vulkan-drivers" >&2
  exit 1
fi

if [ ! -e /usr/local/lib/libwgpu_native.so ]; then
  for tool in curl unzip sudo; do
    command -v "$tool" >/dev/null || { echo "Please install $tool, then try again." >&2; exit 1; }
  done
  echo "Installing wgpu-native v29.0.1.1 to /usr/local/lib (uses sudo)."
  tmp=$(mktemp -d)
  trap 'rm -rf "$tmp"' EXIT
  curl -fsSL -o "$tmp/wgpu.zip" "$wgpu_url"
  echo "$wgpu_sha  $tmp/wgpu.zip" | sha256sum -c - >/dev/null
  unzip -q "$tmp/wgpu.zip" 'lib/libwgpu_native.so' -d "$tmp"
  sudo install -Dm644 "$tmp/lib/libwgpu_native.so" /usr/local/lib/libwgpu_native.so
fi

# Program yang sedang berjalan tidak bisa ditimpa, jadi yang baru dipasang lewat nama sementara.
install -Dm755 "$here/crossmatch" "$HOME/.local/bin/.crossmatch.new"
mv -f "$HOME/.local/bin/.crossmatch.new" "$HOME/.local/bin/crossmatch"
mkdir -p "$HOME/.local/share/crossmatch/font"
cp "$here"/font/* "$HOME/.local/share/crossmatch/font/"

echo "Installed: $HOME/.local/bin/crossmatch"
case ":$PATH:" in
  *":$HOME/.local/bin:"*) ;;
  *) echo "Add $HOME/.local/bin to your PATH to run it by name." ;;
esac
