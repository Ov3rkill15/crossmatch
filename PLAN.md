# Crossmatch

Orkestrator agent AI untuk proyek Blood yang mengantrekan compiler, dibuat dengan Blood.

## Posisi

TUI open source yang menjalankan Claude Code, Codex, dan Antigravity CLI secara paralel, masing-masing di git worktree sendiri. Menggabungkan tiga agent sudah ada di andyyaro/orkestra dan awslabs/cli-agent-orchestrator. Pembeda Crossmatch adalah antrean `blood check` dan `blood test` antar-agent. Buktikan dengan perbandingan RAM dan waktu build, dengan dan tanpa antrean.

## Aturan

- Lingkungan: WSL2/Linux. Kunci satu versi Blood dan catat di README.
- Blood masih pre-alpha. Baca dokumentasi dan contoh resmi sebelum menulis kode. Jangan menebak API. Anggap benar hanya jika `blood check` dan `blood test` lolos.
- Hanya panggil CLI resmi yang sudah login (`claude -p`, `codex exec`, `agy -p`). Jangan membaca, menyalin, atau menyimpan token.
- Jangan matikan sandbox atau persetujuan bawaan CLI. Worktree bukan sandbox.
- Tidak ada merge ke branch utama tanpa persetujuan pemilik.
- Commit kecil atas nama Ov3rkill15 saja, tanpa co-author Claude. Jangan push sebelum disetujui.
- Batasi jumlah giliran dan tugas paralel agar kuota tidak cepat habis.
- Balas dalam bahasa Indonesia.

## Modul

| Modul | Tugas |
|---|---|
| adapter | Satu antarmuka untuk tiga CLI: mulai, status, batal |
| worktree | Buat, hapus, dan bandingkan branch |
| queue | Batasi proses compiler yang berjalan |
| store | Simpan riwayat tugas di SQLite |
| tui | Tampilan dan persetujuan |

Peran awal: satu agent menulis fitur, satu menulis tes, satu meninjau.

Di luar MVP: desktop (ditambahkan kemudian atas permintaan pemilik), mobile, browser bawaan, integrasi Slack atau Linear.

## Tahapan

- [x] 0. Uji kelayakan. Selesai jika program Blood bisa menjalankan satu CLI, membaca keluarannya, dan menghentikannya.
- [x] 1. Satu agent: worktree, adapter pertama, tampilan diff. Selesai jika satu tugas beres tanpa menyentuh branch utama.
- [x] 2. Tiga agent. Selesai jika tiga worktree berjalan tanpa saling menimpa.
- [x] 3. Antrean tes. Selesai jika hanya satu compiler aktif pada satu waktu.
- [x] 4. Gabung hasil: persetujuan, merge, konflik. Selesai jika tidak ada merge tanpa persetujuan.
- [x] 5. Rilis: README, tes, CI, lisensi. Selesai jika orang lain bisa memasang dan menjalankannya.

Jika tahap 0 gagal: berhenti dan tawarkan alternatif (misalnya versi Rust atau TypeScript lebih dulu).

## Cara kerja

Kerjakan tahap 0 sampai 5 berurutan tanpa menunggu di tiap tahap. Di akhir tiap tahap: jalankan `blood check` dan `blood test`, tinjau perubahan sendiri dengan skeptis (bug, API yang ditebak, tes yang tidak menguji apa pun, risiko keamanan), perbaiki, perbarui file ini, lalu commit.

Berhenti dan tanya hanya kalau: Blood tidak bisa menjalankan proses, tes tetap gagal setelah beberapa percobaan, atau ada langkah yang butuh persetujuan (push, merge ke branch utama, menghapus file, memasang sesuatu di luar proyek). Di akhir, laporkan apa yang jalan, apa yang belum, dan buktinya.

## Catatan kemajuan

- 2026-12-31, tahap 0 selesai. Blood v0.0.28 di Ubuntu 24.04 (WSL2), Claude Code 2.1.358, Codex CLI 0.180.0, Antigravity CLI 1.6.7. Ketiga CLI dijalankan lewat Crossmatch, jawabannya terbaca, dan ketiganya berhasil dihentikan setelah 4 detik tanpa proses tersisa. Tes grup proses terbukti gagal saat penghentian grup dimatikan.
- 2026-12-31, tahap 1 selesai dengan Codex sebagai adapter pertama. Codex memperbaiki bug kecil di repo uji lewat worktree sendiri; commit `main` dan folder kerja utama tidak berubah. Codex memakai sandbox `workspace-write`. Claude Code dan Antigravity masih baca saja, menunggu keputusan pemilik soal persetujuan perubahan file.
- 2026-12-31, tahap 2 selesai. Pemilik mengizinkan perubahan file otomatis: `acceptEdits` di Claude Code, `accept-edits` plus `--sandbox` di Antigravity. Claude Code, Codex, dan Antigravity berjalan bersamaan (12 detik) dan masing-masing hanya mengubah worktree sendiri. Paling banyak 3 agent sekaligus. Ctrl-C menghentikan semuanya. Riwayat disimpan di `.crossmatch/riwayat.db`.
- 2026-12-31, tahap 3 selesai. Pembungkus `blood` di PATH agent mengantre lewat `flock`; tes membuktikan tiga agent hanya menjalankan satu compiler pada satu waktu, sedangkan tanpa antrean mereka tumpang tindih. Hasil `bench/antrean.sh` (3 salinan proyek tanpa agent asli, tiap salinan `check`, `test`, `build`; 3 putaran): RAM puncak rata-rata turun dari 4.046 MiB ke 1.496 MiB (63% lebih rendah), waktu total naik dari 61 ke 87 detik (42% lebih lama). Antrean menghemat RAM dengan bayaran waktu.
- 2026-12-31, tahap 4 selesai. `crossmatch merge` hanya berjalan setelah pengguna mengetik nama tugas di terminal, dan hanya commit yang ditampilkan yang digabung. Bentrok dibatalkan tanpa mengubah folder utama.
- 2026-12-31, uji tiga CLI asli di proyek Blood kecil. Codex menjalankan `blood test` lewat antrean dan lolos. Claude Code dan Antigravity mengubah file, tetapi izin bawaan menolak perintah `blood` mereka. Jadi antrean dengan agent asli baru terbukti untuk Codex; pengukuran RAM di atas memakai tiga proses compiler, bukan tiga agent. Menambah izin `blood check` dan `blood test` menunggu keputusan pemilik.
- 2026-12-31, tahap 5 selesai di komputer lokal. Klon baru dengan folder home kosong lolos `check`, `lint`, 27 tes, dan `build`. `crossmatch tui` dicoba di terminal semu, termasuk sampai menggabungkan tugas. Alur kerja CI sudah ditulis tetapi belum pernah berjalan, karena belum ada push.
- 2026-12-31, pemilik mengizinkan Claude Code dan Antigravity menjalankan `blood check` dan `blood test`. Izinnya hanya berlaku untuk sesi yang dijalankan Crossmatch. Dengan CLI asli, keduanya menjalankan kedua perintah lewat antrean dan lolos, sedangkan perintah `python3` yang ditempelkan ke `blood check` ditolak. Codex sudah terbukti sebelumnya, tetapi tidak ikut dalam uji bersama terakhir karena kreditnya habis.
- 2026-12-31, aplikasi desktop ditambahkan atas permintaan pemilik: `crossmatch gui`, jendela asli dengan pustaka `ui` milik Blood, tampil di Windows lewat WSLg. Dicoba di repo contoh dengan agent asli: hasil Claude Code ditinjau lalu digabung dari jendela, Antigravity mengubah berkas, tombol berhenti dan menutup jendela menghentikan agent tanpa proses tersisa. Saat Antigravity ditolak menjalankan perintah shell, ia tetap keluar dengan kode 0; pesannya kini ditampilkan. Codex belum dicoba dari jendela karena kredit akunnya habis.
- 2026-12-31, atas permintaan pemilik: chat bersama dengan memori, banyak proyek, chat biasa, pilihan model dan sisa kuota, pemeriksaan kecocokan antar chat, dan peta kode. Pemeriksaan kecocokan dicoba dengan dua chat Claude Code asli: satu mengganti nama fungsi, satu lagi memakai nama lamanya. Masing-masing lolos, gabungannya ditolak compiler, dan agent membaca peringatannya di `blood check`. Setelah diminta menyesuaikan, keduanya cocok.
- 2026-12-31, pemilik mengganti nama Aorta menjadi Crossmatch. Catatan di atas ikut memakai nama baru.
- 2027-01-02, mematikan Crossmatch secara paksa kini ikut menghentikan agent beserta anaknya, dan tugasnya dicatat "terputus", bukan "berjalan" selamanya. Dibuktikan dengan `kill -9` pada program asli dan agent pengganti: di versi lama agent tetap hidup, di versi baru tidak. Giliran yang tidak selesai bisa diulang lewat "Coba lagi".
- 2027-01-02, pemeriksaan kecocokan bisa dipakai untuk semua bahasa dengan perintah pilihan pengguna per proyek. Dicoba di jendela asli dengan proyek Python kecil, `unittest`, dan agent pengganti: satu chat mengganti nama fungsi, satu lagi menambah tes dengan nama lama. Masing-masing lolos, gabungannya ditolak, dan kedua chat diberi tanda. Perintah yang gagal di branch utama dilaporkan sebagai masalah perintah, bukan ketidakcocokan. Belum dicoba dengan agent asli atau dengan Rust, Go, dan TypeScript.
