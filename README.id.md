# Crossmatch

[![CI](../../actions/workflows/ci.yml/badge.svg)](../../actions/workflows/ci.yml)
[Read in English](README.md)

Crossmatch menjalankan Claude Code, Codex, dan Antigravity CLI dalam satu aplikasi. Tiap chat bekerja di git worktree sendiri. Selagi agent bekerja, Crossmatch menggabungkan hasil sementara semua chat di belakang layar, memeriksanya dengan compiler atau perintah pilihan Anda, dan memberi tahu agent yang perubahannya tidak cocok dengan chat lain. Ditulis dengan [Blood](https://github.com/anomalyco/blood). Rencana dan catatan kemajuannya ada di [PLAN.md](PLAN.md).

![Codex mengganti nama fungsi selagi Claude Code menambah panggilan ke nama lama. Masing-masing lolos, Crossmatch melaporkan gabungannya ditolak, lalu Claude Code menyesuaikan](docs/demo.gif)

Panggilan compiler dari semua agent diantrekan. Dengan tiga salinan proyek yang menjalankan `blood check`, `blood test`, dan `blood build` bersamaan (tanpa agent asli), antrean menurunkan RAM puncak dari sekitar 4,0 GiB ke 1,5 GiB. Bayarannya waktu: 87 detik, bukan 61. Diukur dengan `bench/antrean.sh` di satu komputer, tiga putaran.

## Memasang

### Dari rilis

Untuk Ubuntu 24.04 atau Linux x86-64 yang setara, termasuk WSL2. Unduh arsipnya dari [rilis terbaru](../../releases/latest), lalu:

```sh
sudo apt install git curl unzip libxcb1 libxcb-randr0 libwayland-client0 libxkbcommon0 libharfbuzz0b \
  libfontconfig1 libfreetype6 mesa-vulkan-drivers
tar -xzf crossmatch-0.1.0-linux-x86_64.tar.gz
cd crossmatch-0.1.0-linux-x86_64 && ./install.sh
```

Skripnya memasang ke `~/.local` dan, jika perlu, mengunduh [wgpu-native](https://github.com/gfx-rs/wgpu-native) ke `/usr/local/lib` dengan sudo. Blood sendiri hanya dibutuhkan untuk proyek Blood.

### Dari kode sumber

Butuh Linux x86-64 (diuji di Ubuntu 24.04 pada WSL2) dengan `git`, `clang` 18 atau lebih baru, dan `flock` (bagian dari util-linux). Crossmatch dikunci ke Blood **v0.0.28**, karena Blood masih pre-alpha dan sering berubah.

```sh
sudo apt install clang git curl libxcb1-dev
curl -fsSL https://blood-lang.org/install.sh | sh -s -- --version 0.0.28
export PATH="$PATH:$HOME/.blood/bin"
```

Taruh Blood di belakang `PATH` seperti di atas, juga di `~/.profile`. Kalau di depan, shell login yang dipakai sebagian CLI melewati antrean; Crossmatch memberi peringatan jika itu terjadi.

Lalu, di folder repo ini:

```sh
blood test
blood build
install -Dm755 crossmatch ~/.local/bin/crossmatch
```

### Aplikasi desktop

`crossmatch gui` membuka jendela sendiri, bukan halaman browser. Di Windows, jendelanya tampil lewat WSLg bawaan WSL2. Perintah lain tetap jalan tanpa pustaka tampilan. Kalau membangun dari kode sumber, pasang Clang 19, pustaka tampilan, dan [wgpu-native](https://github.com/gfx-rs/wgpu-native) v29, lalu bangun ulang:

```sh
sudo apt install unzip clang-19 lld-19 libwayland-dev wayland-protocols libxcb1-dev libxcb-randr0-dev \
  libxkbcommon-dev libxkbcommon-x11-dev libfreetype-dev libharfbuzz-dev libfontconfig-dev libvulkan-dev \
  libdbus-1-dev mesa-vulkan-drivers
curl -fsSLO https://github.com/gfx-rs/wgpu-native/releases/download/v29.0.1.1/wgpu-linux-x86_64-release.zip
echo "95a4d90c071005a98d03eab348beaa6b07e16eb00d1dcdb9f8348f75eb97ec5a  wgpu-linux-x86_64-release.zip" | sha256sum -c
sudo unzip wgpu-linux-x86_64-release.zip 'include/*' 'lib/*.so' -d /usr/local
sudo ldconfig
BLOOD_CC=clang-19 blood build
install -Dm755 crossmatch ~/.local/bin/crossmatch
mkdir -p ~/.local/share/crossmatch/font && cp font/*.ttf ~/.local/share/crossmatch/font/
```

Untuk membukanya dari desktop Windows, jalankan `windows/pintasan.ps1` di PowerShell. Pintasannya membuka proyek terakhir tanpa terminal.

Emoji berwarna digambar dari huruf emoji Windows saat Crossmatch berjalan di WSL. Di sistem lain, arahkan `CROSSMATCH_EMOJI` ke huruf emoji berwarna yang ukurannya bisa diubah; tanpa itu, emoji tampil sebagai teks biasa.

### CLI agent

Pasang dan login ke CLI yang ingin dipakai (`claude`, `codex`, `agy`). Crossmatch hanya memanggil perintahnya, dan tidak membaca atau menyimpan token.

## Memakai

Jalankan di dalam repo git yang sudah punya minimal satu commit:

```sh
crossmatch gui
crossmatch run 600 codex login "Tambahkan fitur login" claude tes-login "Tulis tes untuk login"
crossmatch tui
crossmatch merge login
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

`AGENT` adalah `claude`, `codex`, atau `agy`. `DETIK` adalah batas waktu, 1 sampai 3600. Saat habis, atau saat Anda menekan Ctrl-C, Crossmatch menghentikan agent beserta proses anaknya. Tiap tugas mulai dari commit terakhir, jadi agent tidak melihat hasil agent lain sebelum digabung.

## Jendela

- **Chat.** Sebut agent dengan `@claude`, `@codex`, atau `@agy`. Beberapa agent di satu pesan bekerja bergiliran dan membaca jawaban sebelumnya. Chat biasa tidak butuh proyek; di sana agent hanya menjawab.
- **Memori bersama.** Catatan per proyek yang dibaca semua agent. Agent bisa mengusulkan catatan, dan Anda yang memutuskan.
- **Model dan pemakaian.** Pilihan model dan sisa kuota dibaca dari CLI resmi masing-masing. Untuk Antigravity, itu hanya dibaca setelah agent-nya dipakai atau saat Anda menekan **Periksa lagi**.
- **Kecocokan antar chat.** Berjalan sendiri selagi agent bekerja, untuk enam chat terbaru, tanpa menyentuh branch atau folder kerja. Chat yang bentrok diberi tanda beserta pesan kesalahannya. Proyek Blood memakai `blood check`. Untuk bahasa lain, isi perintahnya di tab **Kecocokan**, misalnya `cargo check` atau `python3 -m pytest -q`; tanpa itu, yang terlihat hanya perubahan pada baris yang sama. Perintahnya harus lolos dulu di branch utama, dan dihentikan setelah 5 menit. Agent membaca pesannya di keluaran `blood check` berikutnya, atau di awal giliran berikutnya untuk proyek lain.
- **Folder kerja siap pakai.** Folder chat baru hanya berisi berkas yang ada di git. Saat proyek dibuka, Crossmatch menawarkan untuk menyalin berkas `.env` yang diabaikan git dan memasang dependensi sekali untuk tiap chat, misalnya dengan `npm ci`. Tidak ada yang berjalan sebelum Anda memilih. Ubah kapan saja di tab **Kecocokan**.
- **Langkah langsung dan notifikasi.** Langkah Claude Code dan Codex tampil selagi mereka bekerja, dan desktop mengabari saat giliran selesai jika jendelanya tidak sedang dipakai. Langkah Antigravity belum ditampilkan.
- **Pratinjau web.** Lihat halaman yang sedang dibuat agent, dipotret ulang setiap kali berkasnya berubah. Memakai Edge atau Chrome tanpa jendela dengan profil kosong. Baru tersedia di Windows lewat WSL.
- **Bagikan halaman.** Buka halaman di browser dengan profil terpisah, lalu kirim gambarnya ke agent dengan satu tekan. Agent hanya melihat gambar itu dan hanya boleh menjawab di giliran tersebut. Baru tersedia di Windows lewat WSL.
- **Persona per agent.** Tulis peran berbeda untuk Claude Code, Codex, dan Antigravity di tiap proyek, lewat panel Agent. Tiap persona hanya dikirim ke agent-nya, sedangkan percakapan dan memori tetap dibaca bersama. Tulis `@semua` untuk memanggil ketiganya sekaligus; mereka bekerja bergiliran.
- **Peta kode.** Berkas dan hubungannya, catatan memori yang menyebutnya, dan titik bentrok antar chat. Di proyek Blood hubungannya berasal dari compiler; untuk Python, JavaScript, TypeScript, C, dan Rust dari baris impor. Berkas lain tampil tanpa garis.

## Pindah dari Aorta

Tutup jendela Aorta yang lama, lalu buka proyeknya dengan Crossmatch. Folder `.aorta`, branch `aorta/...`, dan data di `~/.local/share/aorta` dipindahkan ke nama baru, termasuk riwayat, memori, dan worktree.

## Keamanan

- Agent boleh mengubah file tanpa bertanya, tetapi hanya lewat mode bawaan CLI: `acceptEdits` di Claude Code, `workspace-write` di Codex, dan `accept-edits` dengan `--sandbox` di Antigravity. Mode yang melewati semua izin tidak dipakai.
- Worktree memisahkan pekerjaan, tetapi bukan sandbox.
- Penggabungan hanya terjadi setelah Anda mengetik nama tugas di terminal, atau menekan tombol setuju di jendela setelah meninjau, dan hanya untuk commit yang ditampilkan. Perubahan di atas 2.000 baris tidak bisa disetujui di jendela, karena tidak ditampilkan utuh.
- Agent yang mengerjakan tugas boleh menjalankan `blood check` dan `blood test` tanpa bertanya. `blood test` menjalankan kode yang ditulis agent, dan Claude Code tidak dijalankan dalam sandbox, jadi pakai Crossmatch hanya di repo yang Anda percayai. Claude Code juga boleh menjalankan perintah pemeriksaan yang Anda isi di tab **Kecocokan**, persis seperti tertulis. Perintah lain tetap mengikuti izin bawaan CLI.
- Perintah kecocokan yang Anda isi berjalan sendiri setiap ada chat yang berubah. Jika menjalankan tes atau skrip build, perintah itu menjalankan kode yang ditulis agent, tanpa sandbox. Perintahnya disimpan di `~/.local/share/crossmatch` dan tidak pernah dibaca dari repo, jadi proyek yang diunduh tidak bisa membawa perintahnya sendiri.
- Proyek bisa membawa hook, server MCP, dan skill yang dijalankan Claude Code dan Antigravity tanpa bertanya jika dipanggil dengan cara ini. Crossmatch menampilkan berkasnya saat proyek dibuka. Selama belum Anda izinkan, Claude Code berjalan tanpa itu dan giliran Antigravity ditolak. Jika isinya berubah, Anda ditanya lagi. Codex mengabaikannya sendiri di proyek yang belum Anda percayai di Codex.
- Perintah persiapan folder kerja berjalan tanpa sandbox, dan pemasangan paket bisa menjalankan skrip dari paketnya. Isi `.env` yang disalin bisa dibaca agent. Pilihan Anda disimpan di `~/.local/share/crossmatch` dan tidak pernah dibaca dari repo.
- Untuk proyek di drive Windows, folder kerja chat baru disimpan di disk Linux, di `~/.local/share/crossmatch/folder-kerja`, karena WSL lambat membaca drive Windows. `.crossmatch/worktrees` di proyeknya lalu berisi tautan ke sana. Jangan hapus folder data itu selagi ada chat yang belum digabung.
- Antrean hanya mengatur `blood` yang dipanggil agent lewat `PATH`. Compiler yang Anda jalankan sendiri, atau yang dipanggil dengan path lengkap, tidak ikut mengantre.

Untuk melaporkan celah keamanan, lihat [SECURITY.md](SECURITY.md).

## Berkontribusi

Issue dan pull request boleh ditulis dalam bahasa Indonesia atau Inggris. Cara menyiapkannya, daftar modul, dan tempat yang enak untuk mulai ada di [CONTRIBUTING.md](CONTRIBUTING.md).

## Lisensi

[MIT](LICENSE). Huruf yang disertakan memakai [SIL Open Font License](font/README.md).
