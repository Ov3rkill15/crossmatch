# Aorta

Aorta menjalankan Claude Code, Codex, dan Antigravity CLI secara paralel, masing-masing di git worktree sendiri, dan mengantrekan compiler [Blood](https://github.com/anomalyco/blood) di antara mereka. Ditulis dengan Blood. Rencana dan catatan kemajuannya ada di [PLAN.md](PLAN.md).

Dengan tiga salinan proyek yang menjalankan `blood check`, `blood test`, dan `blood build` bersamaan (tanpa agent asli), antrean menurunkan RAM puncak dari sekitar 4,0 GiB ke 1,5 GiB. Bayarannya waktu: 87 detik, bukan 61. Diukur dengan `bench/antrean.sh` di satu komputer, tiga putaran.

## Memasang

Butuh Linux x86-64 (diuji di Ubuntu 24.04 pada WSL2) dengan `git`, `clang` 16 atau lebih baru, dan `flock` (bagian dari util-linux). Aorta dikunci ke Blood **v0.0.28**, karena Blood masih pre-alpha dan sering berubah.

```sh
sudo apt install clang git curl
curl -fsSL https://blood-lang.org/install.sh | sh -s -- --version 0.0.28
export PATH="$PATH:$HOME/.blood/bin"
```

Taruh Blood di belakang `PATH` seperti di atas, juga di `~/.profile`. Kalau di depan, shell login yang dipakai sebagian CLI melewati antrean; Aorta memberi peringatan jika itu terjadi.

Lalu, di folder repo ini:

```sh
blood test
blood build
install -Dm755 aorta ~/.local/bin/aorta
```

### Aplikasi desktop

`aorta gui` membuka jendela sendiri, bukan halaman browser. Di Windows, jendelanya tampil lewat WSLg bawaan WSL2. Perintah lain tetap jalan tanpa langkah ini. Untuk jendelanya, pasang Clang 19, pustaka tampilan, dan [wgpu-native](https://github.com/gfx-rs/wgpu-native) v29, lalu bangun ulang:

```sh
sudo apt install unzip clang-19 lld-19 libwayland-dev wayland-protocols libxcb1-dev libxcb-randr0-dev \
  libxkbcommon-dev libxkbcommon-x11-dev libfreetype-dev libharfbuzz-dev libfontconfig-dev libvulkan-dev \
  libdbus-1-dev mesa-vulkan-drivers
curl -fsSLO https://github.com/gfx-rs/wgpu-native/releases/download/v29.0.1.1/wgpu-linux-x86_64-release.zip
echo "95a4d90c071005a98d03eab348beaa6b07e16eb00d1dcdb9f8348f75eb97ec5a  wgpu-linux-x86_64-release.zip" | sha256sum -c
sudo unzip wgpu-linux-x86_64-release.zip 'include/*' 'lib/*.so' -d /usr/local
sudo ldconfig
BLOOD_CC=clang-19 blood build
install -Dm755 aorta ~/.local/bin/aorta
```

### CLI agent

Pasang dan login ke CLI yang ingin dipakai (`claude`, `codex`, `agy`). Aorta hanya memanggil perintahnya, dan tidak membaca atau menyimpan token.

## Memakai

Jalankan di dalam repo git yang sudah punya minimal satu commit:

```sh
aorta gui
aorta run 600 codex login "Tambahkan fitur login" claude tes-login "Tulis tes untuk login"
aorta tui
aorta merge login
```

| Perintah | Fungsi |
|---|---|
| `ask AGENT DETIK PROMPT` | Bertanya ke satu agent dalam mode baca |
| `run DETIK AGENT TUGAS PROMPT ...` | Menjalankan satu tugas atau lebih, paling banyak tiga sekaligus |
| `gui` | Membuka jendela: memberi tugas, melihat status, laporan, dan perubahannya, menghentikan agent, lalu meninjau dan menggabungkan. Menutup jendela menghentikan agent yang dijalankan dari sana |
| `tui` | Melihat tugas dan diff-nya, lalu memilih yang akan digabung |
| `diff TUGAS` | Menampilkan perubahan sebuah tugas |
| `merge TUGAS` | Menampilkan perubahan, meminta persetujuan, lalu menggabungkannya ke branch aktif |
| `remove TUGAS` | Menghapus worktree dan branch yang sudah digabung; git menolak jika belum |
| `log` | Menampilkan 20 tugas terakhir |

`AGENT` adalah `claude`, `codex`, atau `agy`. `DETIK` adalah batas waktu, 1 sampai 3600. Saat habis, atau saat Anda menekan Ctrl-C, Aorta menghentikan agent beserta proses anaknya. Tiap tugas mulai dari commit terakhir, jadi agent tidak melihat hasil agent lain sebelum digabung.

## Keamanan

- Agent boleh mengubah file tanpa bertanya, tetapi hanya lewat mode bawaan CLI: `acceptEdits` di Claude Code, `workspace-write` di Codex, dan `accept-edits` dengan `--sandbox` di Antigravity. Mode yang melewati semua izin tidak dipakai.
- Worktree memisahkan pekerjaan, tetapi bukan sandbox.
- Penggabungan hanya terjadi setelah Anda mengetik nama tugas di terminal, atau menekan tombol setuju di jendela setelah meninjau, dan hanya untuk commit yang ditampilkan. Perubahan di atas 2.000 baris tidak bisa disetujui di jendela, karena tidak ditampilkan utuh.
- Agent yang mengerjakan tugas boleh menjalankan `blood check` dan `blood test` tanpa bertanya. `blood test` menjalankan kode yang ditulis agent, dan Claude Code tidak dijalankan dalam sandbox, jadi pakai Aorta hanya di repo yang Anda percayai. Perintah lain tetap mengikuti izin bawaan CLI.
- Antrean hanya mengatur `blood` yang dipanggil agent lewat `PATH`. Compiler yang Anda jalankan sendiri, atau yang dipanggil dengan path lengkap, tidak ikut mengantre.

## Lisensi

[MIT](LICENSE)
