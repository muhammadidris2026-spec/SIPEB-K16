# Panduan demo (± 10 menit)

Jalankan di GitHub Codespaces, dari root repository. Teks `>` adalah input yang diketik di aplikasi.

| Menit | Bagian | Yang dilakukan | Yang ditunjukkan |
|---|---|---|---|
| 0:00–1:00 | Pembuka | Buka `README.md` dan `PROJECT_SPEC.md` §5. | Tujuan, formula S = 0.50·M1 + 0.50·M2, data sintetis seed 42. |
| 1:00–2:00 | Build | `make cleanbuild` lalu `make data` | Compile C++17 `-Wall -Wextra -pedantic -Werror` tanpa warning; dataset 30 record dibuat ulang (hash sama). |
| 2:00–2:30 | Load 30 data | `./build/sipeb --jejak` | Pesan `Dimuat ... 30 record (VALID 30 ...)`. Linked list terisi. |
| 2:30–3:30 | Tampil & hitung skor | `> 2`, lalu `> 5` | Tabel data dan skor komponen; M1, M2, S 2 desimal; jejak `hitungSemuaSkor → hitungSemuaM1/M2`. |
| 3:30–4:30 | Ranking & sorting | `> 6` | Selection Sort: TRIP-005 di posisi 1 (80.96), TRIP-023 terakhir (15.00); TRIP-006 tepat di atas TRIP-030 (seri, tie-break id). Jejak `tampilkanRanking → bangunRanking → urutkanRanking → cariIndeksTerbaik` (call stack). |
| 4:30–5:15 | Search | `> 7`, `> 1`, `> TRIP-006`; lalu `> 7`, `> 2`, `> berat` | Linear search: "Ditemukan setelah 6 node", S 67.11; kondisi berat = 5 record. |
| 5:15–6:30 | CRUD + pointer + linked list | `> 1` `TRIP-031` `85` `7.2` `Lancar`; `> 1` `TRIP-032` `NA` `3` `sedang`; `> 3` `TRIP-005` Enter `12` `padat`; `> 4` `TRIP-010` `y` | Tambah VALID; `NA` → DATA_INCOMPLETE (bukan 0); ubah record lewat pointer node; hapus node tengah. Jumlah node berubah. |
| 6:30–7:30 | Stack & undo | `> 8`, lalu `> 11` dua kali, `> 8` | Riwayat LIFO: HAPUS di puncak, di-undo lebih dulu; TRIP-010 kembali ke posisi semula. |
| 7:30–8:30 | Save/load | `> 9` Enter (simpan ke `data/data_tersimpan.csv`); `> 10` `tidak_ada.csv`; `> 10` `data/test_fixture_invalid.csv`; `> 6` | Simpan transaksional; muat file tidak ada → data lama tetap; fixture → ranking hanya 1 record, alasan INVALID/DATA_INCOMPLETE tampil. |
| 8:30–9:15 | Validasi input | `> abc`, `> 42`, Enter, `> 0` | Input salah ditolak tanpa crash; keluar normal. |
| 9:15–10:00 | Uji & validasi | `make final` | Semua uji 0 FAIL, validator 17 PASS, paritas web PASS, larangan PASS, audit PASS. |
| 10:00–11:00 | Demo web (opsional) | Buka URL di `WEB_DEMO_URL.txt` | Data, ranking, cari, tambah/undo, muat contoh data tidak valid; jelaskan batas: JavaScript statis, bukan binary C++17. |

Cadangan bila waktu sempit: lewati bagian validasi input dan demo web (total ± 8 menit).
File simpan demo `data/data_tersimpan.csv` sudah diabaikan git (`.gitignore`).
