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
./aorta run codex perbaiki-login 600 "Perbaiki bug login"
./aorta diff perbaiki-login
```

- `ask` menjalankan agent (`claude`, `codex`, atau `agy`) dalam mode baca.
- `run` membuat worktree dan branch `aorta/TUGAS` dari commit terakhir, menjalankan agent di sana, lalu menampilkan perubahannya. Branch utama tidak disentuh. Saat ini hanya `codex` yang boleh mengubah file.
- `diff` menampilkan lagi perubahan sebuah tugas.

Angka setelah nama adalah batas waktu dalam detik. Jika habis, Aorta menghentikan CLI beserta semua proses anaknya dan keluar dengan kode 124. Worktree disimpan di `.aorta/`, yang diabaikan git. Worktree memisahkan file, tetapi bukan sandbox.
