# Integrasi menu dan skor akhir — Tahap 08

Dokumen ini menjelaskan cara modul tahap 03–07 digabung menjadi aplikasi console `build/sipeb`.
Semua formula adalah rancangan simulasi UAS, bukan standar resmi atau bukti empiris.

## 1. Skor akhir

```
S = 0.50 × M1 + 0.50 × M2
```

- Fungsi: `hitungSkorAkhir(Candidate*)` di `src/skor_akhir.cpp`. Record diakses lewat pointer; `nullptr` ditolak.
- S hanya dihitung bila record `VALID` dan M1 serta M2 sudah ada (bukan NaN). Selain itu S tetap NaN, tidak pernah 0.
- Bobot `BOBOT_AKHIR_M1 = BOBOT_AKHIR_M2 = 0.50` adalah `constexpr` dengan `static_assert` total 1.0.
- Tidak ada pembulatan sebelum disimpan. Tampilan memakai 2 desimal.

Contoh TRIP-006 (dataset seed 42):

| Nilai | Hasil |
|---|---|
| M1 (tahap 06) | 58.7479849083 |
| M2 (tahap 07) | 75.4733851707 |
| S = 0.5·58.7479849083 + 0.5·75.4733851707 | **67.1106850395** (tampil 67.11) |

## 2. Alur hitung

`hitungSemuaSkor()` menjalankan, untuk satu skenario (data aktif):

1. `resetSkor()` — semua skor kembali NaN.
2. `hitungSemuaM1()` — normalisasi di antara record VALID.
3. `hitungSemuaM2()` — target 12.0 km/L.
4. `hitungSkorAkhir()` untuk setiap record VALID.

Normalisasi min–maks bergantung pada seluruh record VALID. Karena itu setiap tambah, ubah, hapus, atau muat
menandai skor "perlu dihitung ulang" dan mengosongkan skor lama. Menu ranking menghitung ulang otomatis bila skor
belum terkini, sehingga ranking tidak pernah memakai skor basi.

## 3. Menu

| No | Menu | Materi yang dipakai |
|---:|---|---|
| 1 | Tambah record | Linked list (`tambahBelakang`), validasi status, tolak id duplikat |
| 2 | Tampil data | Traversal linked list, header skenario, skor komponen |
| 3 | Ubah record | Linear search `cariNode`, pointer ke node, `ubah`; Enter = nilai lama dipertahankan (presisi penuh) |
| 4 | Hapus record | `hapus` dengan konfirmasi y/n |
| 5 | Hitung skor | M1, M2, S + catatan max==min / fallback stratum + daftar record yang dikecualikan |
| 6 | Ranking | Selection Sort manual (S ↓, M2 ↓, id ↑), hanya VALID, alasan record lain tidak masuk |
| 7 | Cari | Linear search id (menampilkan jumlah node diperiksa) atau kondisi |
| 8 | Riwayat aksi | Stack LIFO manual (tahap 09, lihat `docs/stack_filehandling.md`) |
| 9 | Simpan CSV | Simpan transaksional (tahap 09) |
| 10 | Muat CSV | Muat transaksional (tahap 09): data aktif hanya diganti bila seluruh file sah |
| 11 | Undo aksi | Pop stack riwayat (tahap 09) |
| 0 | Keluar | |

Aplikasi: `./build/sipeb [--jejak] [path.csv]`. Opsi `--jejak` mencetak jejak call stack, contohnya
`hitungSemuaSkor → hitungSemuaM1/hitungSemuaM2`, lalu `tampilkanRanking → bangunRanking → urutkanRanking → cariIndeksTerbaik`.

## 4. Validasi input

Semua input dibaca per baris (`std::getline`), sehingga tidak ada sisa karakter yang membuat loop.

| Kasus | Perilaku |
|---|---|
| Pilihan menu bukan angka (`abc`, `12x`) | Ditolak, diminta ulang |
| Pilihan di luar 0–11 (`42`, `-3`) | Ditolak, diminta ulang |
| String kosong pada field wajib | Ditolak; untuk data yang memang tidak diketahui ketik `NA` → `DATA_INCOMPLETE` |
| Jarak/volume bukan angka | Ditolak, diminta ulang |
| Angka di luar batas simulasi (mis. 1500 km) | Diterima sebagai record `INVALID` dengan alasan, tidak masuk ranking |
| Kondisi salah eja (`lancar`, `macet`) | Ditolak, diminta ulang |
| EOF (input habis) di menu mana pun | Program berhenti rapi dengan pesan, tanpa infinite loop |
| List kosong | Menu tampil/ubah/hapus/hitung/ranking/cari memberi pesan jelas, tidak crash |
| File muat tidak ada / header salah | Gagal dilaporkan, data aktif dipertahankan |

## 5. Bukti

- `make test08` — uji unit + end-to-end menu dengan input skrip (`std::istringstream`).
- `make e2e08` — menjalankan `build/sipeb` dengan `tests/input_tahap08_e2e.txt`, log di `tests/log_tahap08_e2e.txt`.
- `make memcheck` — termasuk uji tahap 08 dan aplikasi e2e di bawah AddressSanitizer + UBSan.

## 6. Keterbatasan

- Riwayat/undo dan simpan CSV ditambahkan pada tahap 09 (`docs/stack_filehandling.md`).
- Skor hanya bermakna di dalam satu dataset/skenario; jangan dibandingkan lintas kelompok.
- Skor jarak konstan 50 (asumsi §6.1) sehingga tidak memengaruhi urutan, hanya nilai absolut M1 dan S.
