# Aorta

Orkestrator untuk Claude Code, Codex, dan Antigravity CLI, ditulis dengan [Blood](https://github.com/anomalyco/blood). Masih tahap uji kelayakan; rencananya ada di [PLAN.md](PLAN.md).

## Lingkungan

- WSL2 dengan Ubuntu 24.04
- Clang 18
- Blood **v0.0.28** (dikunci; Blood masih pre-alpha)

## Menjalankan

```sh
blood check
blood test
blood build
./aorta claude 60 "Balas dengan satu kata: halo"
```

Argumennya: nama agent (`claude`, `codex`, atau `agy`), batas waktu dalam detik, lalu prompt. Jika batas waktu habis, Aorta menghentikan CLI beserta semua proses anaknya dan keluar dengan kode 124.
