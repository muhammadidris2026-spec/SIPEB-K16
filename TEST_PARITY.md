# TEST_PARITY — C++17 vs demo web

Tujuan: memastikan logika JavaScript demo (`web/sipeb_core.js`) memberi hasil **sama persis** dengan implementasi
utama C++17 untuk input yang sama. Demo web bukan pengganti C++17.

## Cara menguji

```bash
make parity
```

- `tools/parity.cpp` (dikompilasi dengan source C++17 `src/`) mencetak hasil 7 test vector ke `build/parity_cpp.txt`.
- `tools/parity.js` (Node.js, memakai `web/sipeb_core.js` yang sama dengan yang dibuka browser) mencetak hasil vector yang
  sama ke `build/parity_js.txt`.
- Kedua file dibandingkan dengan `diff`. Angka ditulis 10 desimal, jadi perbedaan pembulatan kecil pun akan terlihat.
  Ringkasan hasil disimpan di `tests/log_parity.txt`.

## Test vector

| ID | Isi | Yang dibandingkan | Jumlah baris |
|---|---|---|---:|
| V1 | Dataset utama 30 record (`data/dataset_synthetic.csv`) | Status, M1, M2, S tiap record; urutan ranking; jumlah perbandingan Selection Sort | 31 |
| V2 | Fixture 13 record (`data/test_fixture_invalid.csv`) | Status dan alasan `DATA_INCOMPLETE`/`INVALID`; S NaN untuk non-VALID; ranking hanya VALID | 14 |
| V3 | 7 record kecil: seri S, stratum kondisi 1 record (fallback), `NA`, ejaan kondisi salah | Skor, tie-break id, status | 8 |
| V4 | 2 record identik (`max == min` di semua indikator) | Skor indikator 50, M1 55, M2 50, S 52.5 | 3 |
| V5 | 16 input mentah: batas 1000 km / 200 L, 0, negatif, `NA`, kosong, `abc`, `0x10`, spasi, `1e2`, `1e-400`, `inf`/`nan`, `lancar`, id salah | Status dan teks alasan | 16 |
| V6 | Linear search pada ranking dataset dan pencarian kondisi | Indeks id (awal, tengah, seri, akhir, tidak ada, kosong); jumlah per kondisi | 11 |
| V7 | Simpan CSV data V3 | Isi file CSV hasil simpan, baris per baris (format angka, `NA`, status) | 8 |

Total 91 baris.

Contoh nilai (sama di kedua implementasi):

| Vector | Record | M1 | M2 | S |
|---|---|---:|---:|---:|
| V1 | TRIP-005 (peringkat 1) | 75.0000000000 | 86.9296511232 | 80.9648255616 |
| V1 | TRIP-006 | 58.7479849083 | 75.4733851707 | 67.1106850395 |
| V2 | TRIP-001 (satu-satunya VALID) | 60.0000000000 | 50.0000000000 | 55.0000000000 |
| V3 | TRIP-101 = TRIP-102 (seri) | 45.0000000000 | 89.7500000000 | 67.3750000000 |
| V4 | TRIP-201 | 55.0000000000 | 50.0000000000 | 52.5000000000 |

## Hasil

| Uji | Lingkungan | Hasil |
|---|---|---|
| `make parity` (C++17 vs Node.js, 91 baris) | Lingkungan kerja Claude (g++ 13, Node 22) | **PASS** — identik |
| `make parity` | Codespace `fantastic spork` | **PASS** — identik (`tests/log_parity.txt`) |
| Fungsi UI di browser (Chromium headless, file lokal): 30 data, ranking TRIP-005 80.96 … TRIP-023 15.00, 435 perbandingan, cari TRIP-006 (S 67.11), tambah VALID, tambah `NA` → DATA_INCOMPLETE, tolak `abc`, hapus, undo LIFO, muat fixture (ranking 1 record), jejak call stack, 0 error console | Lingkungan kerja Claude | **PASS** |
| Fungsi UI di URL GitHub Pages tanpa login (https://muhammadidris2026-spec.github.io/SIPEB-K16/): 4 file lokal saja (tanpa CDN), muat 30 data, ranking TRIP-005 80.96 … TRIP-023 15.00, 435 perbandingan, cari TRIP-006 (S 67.11), tolak `abc`, tambah TRIP-099, undo, muat fixture | Browser + WebFetch tanpa sesi login | **PASS** |
