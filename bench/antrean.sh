#!/usr/bin/env bash
# Membandingkan RAM puncak dan waktu tiga agent yang memanggil compiler Blood bersamaan, dengan dan
# tanpa antrean Crossmatch. Dependensi dikompilasi sekali di awal; tiap putaran mulai dari salinan cache
# itu, lalu tiap agent mengubah kode proyek dan menjalankan check, test, dan build.
# Pakai: bench/antrean.sh [JUMLAH_PUTARAN]
set -euo pipefail
export LC_ALL=C
root=$(cd "$(dirname "$0")/.." && pwd)
real=$(command -v blood)
shim=$HOME/.cache/crossmatch/bin
[ -x "$shim/blood" ] || { echo "jalankan 'crossmatch run' sekali dulu agar antrean terpasang" >&2; exit 1; }
work=$(mktemp -d); trap '[ -z "${group:-}" ] || pkill -g "$group" || true; rm -rf "$work"' EXIT

# Total PSS (KiB) proses blood dan clang di bawah grup proses $1: halaman bersama tidak dihitung ganda.
pss() {
  local sum=0 pid kb
  for pid in $(pgrep -g "$1" -x 'blood|clang.*|ld.*' || true); do
    kb=$(awk '/^Pss:/{print $2}' "/proc/$pid/smaps_rollup" 2>/dev/null || true)
    sum=$((sum + ${kb:-0}))
  done
  echo "$sum"
}

echo "menyiapkan cache dependensi..." >&2
mkdir "$work/src"; cp -r "$root/src" "$root/native" "$root/package.blood" "$root/package.lock" "$work/src/"; cp -r "$work/src" "$work/warm"
(cd "$work/warm" && BLOOD_CACHE_DIR="$work/cache0" blood build >/dev/null)

round() { # $1 = label, $2 = PATH untuk agent
  rm -rf "${work:?}/r"; mkdir "$work/r"
  cp -a "$work/cache0" "$work/r/cache"
  for i in 1 2 3; do
    mkdir "$work/r/$i"; cp -r "$work"/src/* "$work/r/$i/"
    sed -i "s/\"pakai:/\"pakai ($i):/; s/git: /git $i: /" "$work/r/$i/src/main.blood"
  done
  cat > "$work/go.sh" <<'G'
for i in 1 2 3; do
  ( cd "$W/$i" && export BLOOD_CACHE_DIR="$W/cache" && blood check && blood test && blood build ) >"$W/log$i" 2>&1 &
done
wait
G
  local start end peak=0 now
  start=$(date +%s%N)
  W="$work/r" PATH="$2" CROSSMATCH_BLOOD="$real" CROSSMATCH_LOCK="$HOME/.cache/crossmatch/compiler.lock" setsid bash "$work/go.sh" &
  local pid=$!; group=$pid
  while [ -n "$(jobs -rp)" ]; do now=$(pss "$pid"); [ "$now" -gt "$peak" ] && peak=$now; sleep 0.02; done
  wait "$pid"; end=$(date +%s%N)
  for i in 1 2 3; do [ -x "$work/r/$i/crossmatch" ] || { cat "$work/r/log$i" >&2; echo "build gagal" >&2; exit 1; }; done
  printf '%s\t%d MiB\t%d ms\n' "$1" $((peak / 1024)) $(((end - start) / 1000000))
}

for _ in $(seq "${1:-3}"); do
  round "tanpa antrean" "$PATH"
  round "dengan antrean" "$shim:$PATH"
done
