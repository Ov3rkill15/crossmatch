#!/bin/sh
# Membuat paket rilis di dist/. Pakai: linux/paket.sh
set -eu
cd "$(dirname "$0")/.."
version=$(sed -n 's/^ *version: "\(.*\)"$/\1/p' package.blood)
name=crossmatch-$version-linux-x86_64
rm -rf "dist/$name"
mkdir -p "dist/$name"
# Tanpa BLOOD_CPU, programnya hanya jalan di CPU yang setara dengan komputer pembuatnya.
BLOOD_CPU=generic BLOOD_CC="${BLOOD_CC:-clang-19}" blood build crossmatch.main -o "dist/$name/crossmatch"
ldd "dist/$name/crossmatch" | grep -q libwgpu_native || { echo "Jendelanya tidak ikut dibangun; pasang pustaka tampilan di README dulu." >&2; exit 1; }
install -m755 linux/pasang.sh "dist/$name/install.sh"
cp -r font windows LICENSE README.md README.id.md "dist/$name/"
tar -C dist --sort=name --owner=0 --group=0 --numeric-owner --mtime="$(git log -1 --format=%cI)" -czf "dist/$name.tar.gz" "$name"
cd dist && sha256sum "$name.tar.gz" | tee "$name.tar.gz.sha256"
