# SIPEB-K16 — Sistem Pemantauan Efisiensi Bahan Bakar

Proyek UAS Teori & Praktik Algoritma Pemrograman, kelompok **K16**. Aplikasi console **C++17** yang memuat 30 data
perjalanan sintetis, memvalidasi statusnya, menghitung skor **M1** (pemantauan), **M2** (efisiensi), dan skor akhir
**S = 0.50·M1 + 0.50·M2**, lalu menampilkan ranking. Semua formula adalah rancangan simulasi UAS, **bukan** standar resmi,
rekomendasi teknis, atau bukti empiris.

## 1. Untuk dosen: demo web

- **URL demo:** https://muhammadidris2026-spec.github.io/SIPEB-K16/ (juga di [https://muhammadidris2026-spec.github.io/SIPEB-K16/). Cukup buka di browser, tanpa login.
- Yang bisa dicoba:
  - melihat 30 data sintetis beserta status `VALID` / `DATA_INCOMPLETE` / `INVALID`;
  - tambah, ubah, hapus record (input `NA` → `DATA_INCOMPLETE`, nilai di luar batas → `INVALID`);
  - skor komponen, M1, M2, S (2 desimal) dan ranking hasil Selection Sort manual;
  - pencarian linear berdasarkan id atau kondisi;
  - riwayat aksi (stack LIFO) dan undo;
  - muat CSV dari file (transaksional) dan unduh CSV;
  - memuat contoh data tidak valid untuk melihat alasan record dikecualikan;
  - jejak call stack perhitungan skor dan ranking.
- **Batasan:** GitHub Pages hanya meng-host file statis. Demo berjalan dengan JavaScript di browser; ini **bukan**
  binary C++17 dan tidak ada backend. Implementasi utama tetap C++17 di folder `src/`. Rumus JavaScript
  (`web/sipeb_core.js`) mencerminkan C++17 dan diuji sama persis lewat [`TEST_PARITY.md`](TEST_PARITY.md).

## 2. Fitur aplikasi C++17

| Menu | Fungsi |
|---:|---|
| 1 | Tambah record (validasi input, tolak id duplikat) |
| 2 | Tampil data, status, dan skor komponen |
| 3 | Ubah record (Enter = nilai lama dipertahankan) |
| 4 | Hapus record (konfirmasi y/n) |
| 5 | Hitung skor M1, M2, S + catatan normalisasi |
| 6 | Ranking (Selection Sort manual; S ↓, M2 ↓, id ↑) + daftar record yang dikecualikan |
| 7 | Cari (Linear Search) berdasarkan id atau kondisi |
| 8 | Riwayat aksi (stack LIFO manual, kapasitas 50) |
| 9 | Simpan CSV (transaksional: file `.tmp` lalu rename) |
| 10 | Muat CSV (transaksional: data aktif diganti hanya bila seluruh file sah) |
| 11 | Undo aksi terakhir |
| 0 | Keluar |

Opsi `./build/sipeb --jejak` mencetak jejak call stack saat menghitung skor dan ranking.

## 3. Kebutuhan

- `g++` dengan dukungan C++17 dan `make` (sudah ada di GitHub Codespaces default).
- `node` hanya untuk uji paritas web (`make parity`) dan membuat `web/data.js` (`make web`). Tidak ada dependency berbayar.
- Tidak perlu jaringan, database, API key, atau layanan berbayar.

## 4. Build dan run di Codespaces

```bash
make data        # bangkitkan dataset sintetis seed 42 (data/dataset_synthetic.csv)
make app         # compile aplikasi console -> build/sipeb
make run         # jalankan aplikasi dengan dataset default
make test        # semua uji tahap 04-10
make validate    # validator + docs/validation_report.md
make parity      # bandingkan hasil C++17 dengan logika demo web
make final       # cek akhir: cleanbuild (-Werror) + test + validator + parity + larangan + audit
```

Aplikasi juga bisa menerima file lain: `./build/sipeb data/test_fixture_invalid.csv`.

## 5. Struktur folder

| Path | Isi |
|---|---|
| `src/` | Source C++17: `candidate.h`, `validasi`, `linked_list`, `csv_loader`, `ranking`, `skor`, `skor_akhir`, `riwayat`, `menu`, `main.cpp` |
| `tools/` | `generate_data.cpp` (generator seed 42), `validator.cpp`, `parity.cpp`/`parity.js`, `buat_data_js.js`, `audit.sh` |
| `tests/` | Uji per tahap (`test_tahap04.cpp` … `test_tahap10.cpp`), input e2e, dan log hasil |
| `data/` | `dataset_synthetic.csv` (30 record) dan `test_fixture_invalid.csv` (13 record uji) |
| `web/` | Source demo web statis (`index.html`, `style.css`, `app.js`, `sipeb_core.js`, `data.js`) |
| `docs/` | Dokumentasi + salinan demo web untuk GitHub Pages |
| `PROJECT_SPEC.md`, `AGENTS.md`, `PROGRESS.md` | Spesifikasi, aturan kerja, dan catatan kemajuan per tahap |

Dokumen utama: [`docs/laporan_teknis.md`](docs/laporan_teknis.md), [`docs/panduan_demo.md`](docs/panduan_demo.md),
[`docs/pemetaan_rps.md`](docs/pemetaan_rps.md), [`docs/design.md`](docs/design.md),
[`docs/test_plan.md`](docs/test_plan.md), [`docs/validation_report.md`](docs/validation_report.md).

## 6. Dataset

- `data/dataset_synthetic.csv`: header `id_trip,jarak_km,volume_liter,kondisi,data_origin,seed`, 30 record fiktif
  `TRIP-001`…`TRIP-030`, seed 42. Dibuat ulang dengan `make data`; hasilnya identik (sha256 `2340722f…`).
- `data/test_fixture_invalid.csv`: 13 record uji (3 `DATA_INCOMPLETE`, 9 `INVALID`, 1 `VALID`) untuk menunjukkan
  penanganan data salah. Bukan bagian dari 30 record.
- Format kolom dan aturan status: [`docs/data_dictionary.md`](docs/data_dictionary.md) dan `PROJECT_SPEC.md` §7.

## 7. Troubleshooting

| Masalah | Penyebab / solusi |
|---|---|
| `make: g++: not found` | Buka repository di GitHub Codespaces, atau pasang `g++` versi yang mendukung C++17. |
| Aplikasi memulai dengan data kosong | `data/dataset_synthetic.csv` belum ada. Jalankan `make data`, atau menu 10 untuk memuat file lain. |
| `make parity` gagal `node: not found` | Node.js tidak terpasang. Uji paritas dicatat `NOT RUN`; program C++17 tetap bisa diuji. |
| Menu tidak menerima input | Masukkan nomor 0–11. Teks, angka di luar rentang, dan baris kosong ditolak dan diminta ulang. |
| Muat CSV ditolak | Lihat pesan nomor baris: header salah, kolom kurang/lebih, id duplikat, atau kutip tidak ditutup. Data aktif tidak berubah. |
| Demo web tidak berubah setelah edit | Jalankan `make web` agar file di `docs/` disalin ulang dari `web/`. |
| Codespaces/Pages meminta upgrade atau billing | Berhenti. Jangan aktifkan pembayaran (lihat `AGENTS.md`). |

## 8. Catatan pengerjaan

Tahap 01–02 dikerjakan dengan Big Pickle melalui OpenCode. Mulai tahap 03, Big Pickle dan model gratis lain di OpenCode
terkena batas pemakaian. Berdasarkan izin dosen di grup kelas, tahap 03–12 dikerjakan dengan Claude (Anthropic).
Commit dan push dilakukan sendiri oleh anggota kelompok. Kronologi lengkap ada di `PROGRESS.md` §7 dan
`docs/laporan_teknis.md` §12.
