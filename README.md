# Aorta

Orkestrator untuk Claude Code, Codex, dan Antigravity CLI, ditulis dengan [Blood](https://github.com/anomalyco/blood). Masih dalam pengembangan; rencananya di [PLAN.md](PLAN.md).

## Lingkungan

- WSL2 dengan Ubuntu 24.04
- Clang 18
- Blood **v0.0.28** (dikunci; Blood masih pre-alpha)

## Menjalankan

```sh
blood check
blood test
blood build
./aorta ask claude 60 "Jelaskan repo ini"
./aorta run 600 codex perbaiki-login "Perbaiki bug login" claude tes-login "Tulis tes untuk login"
./aorta diff perbaiki-login
./aorta log
```

- `ask` menjalankan agent (`claude`, `codex`, atau `agy`) dalam mode baca.
- `run` menerima satu tugas atau lebih (agent, nama tugas, prompt) dan menjalankan paling banyak tiga sekaligus. Tiap tugas mendapat worktree dan branch `aorta/TUGAS` dari commit terakhir, lalu perubahannya ditampilkan. Branch utama tidak disentuh.
- `diff` menampilkan lagi perubahan sebuah tugas.
- `log` menampilkan 20 tugas terakhir.

Agent boleh mengubah file tanpa bertanya, tetapi hanya lewat mode bawaan CLI: `acceptEdits` di Claude Code, `workspace-write` di Codex, dan `accept-edits` dengan `--sandbox` di Antigravity. Mode yang melewati semua izin tidak pernah dipakai.

Angka adalah batas waktu dalam detik. Jika habis, Aorta menghentikan CLI beserta semua proses anaknya dan keluar dengan kode 124. Ctrl-C menghentikan semua agent (kode 130). Worktree disimpan di `.aorta/`, yang diabaikan git. Worktree memisahkan file, tetapi bukan sandbox.
