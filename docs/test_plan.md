# Test plan — Tahap 10

## 1. Cara menjalankan

| Perintah | Isi |
|---|---|
| `make cleanbuild` | Hapus `build/`, compile semua program dan uji dengan `g++ -std=c++17 -Wall -Wextra -pedantic -Werror`. Gagal bila ada satu warning saja. |
| `make test` | Jalankan semua uji tahap 04–10 berurutan. |
| `make test10` | Jalankan test plan tahap 10 saja. Log di `tests/log_tahap10.txt`. |
| `make memcheck` | Uji tahap 04–10 dan aplikasi e2e di bawah AddressSanitizer + UBSan. |
| `make larangan` | Pastikan `src/` tidak memakai `std::sort`, `std::find`, `std::list`, `std::stack`. |

Tabel lengkap test plan (ID, tujuan, prasyarat, input, expected, **actual**, status) ditulis **otomatis** oleh program ke
[`docs/hasil_uji_tahap10.md`](hasil_uji_tahap10.md) setiap kali `make test10` dijalankan. Kolom *actual* diisi dari
nilai yang benar-benar dihitung program, jadi tidak ada PASS yang diketik tangan.

## 2. Daftar kasus tahap 10

| Kelompok | ID | Yang diuji |
|---|---|---|
| D — dataset | TC-D01–D08 | 30 record VALID; ID unik dan urut; jarak sesuai profil kondisi; kuota kondisi 10/9/6/5; volume dan efisiensi dalam batas; relasi kondisi → km/L; korelasi jarak–volume; kasus seri TRIP-006/TRIP-030 |
| V — validasi & batas | TC-V01–V19 | Jarak 1000 (sah) dan 1000.01 (tidak); jarak/volume 0; nilai positif terkecil; volume 200 dan 200.01; negatif; `NA`; field kosong; kondisi kosong; teks bukan angka; heksadesimal; spasi; `inf`/`nan`; notasi ilmiah; ejaan kondisi; format id |
| L — pointer & linked list | TC-L01–L05 | Operasi pada list kosong; tambah duplikat; ubah lewat pointer (alamat node sama); hapus tengah/ekor/kepala; cari id tidak ada |
| S — M1, M2, skor akhir | TC-S01–S07 | M1, M2, S TRIP-006 dibandingkan hitung manual (10 desimal); total bobot; 30 skor dalam [0,100]; non-VALID tetap NaN; `max == min` → 50 |
| R — sorting & searching | TC-R01–R08 | Urutan S menurun; tie-break id; data kosong/satu elemen; 435 perbandingan untuk n = 30; ranking hanya VALID; ranking kosong; linear search awal/akhir/tidak ada/kosong; cari kondisi |
| K — stack | TC-K01–K03 | LIFO; underflow; overflow kapasitas 50; undo hapus kembali ke posisi |
| F — simpan/muat | TC-F01–F04 | Round-trip; file tidak ada; id duplikat; error tulis |
| M — menu | TC-M01 | Input bukan angka, di luar menu, kosong; alur hitung → ranking → cari; EOF |

Uji tahap 04–09 (309 kasus) tetap dijalankan sebagai regresi lewat `make test`.

## 3. Pemetaan ke tugas prompt 10

| Tugas | Bukti |
|---|---|
| 1. Test plan dengan ID, tujuan, prasyarat, input, expected, actual, status | `docs/hasil_uji_tahap10.md` (dibuat program) |
| 2. CRUD, validasi, M1/M2, formula akhir, sorting, searching, pointer/list, stack, save/load | Kelompok L, V, S, R, K, F + regresi tahap 04–09 |
| 3. 30 record, ID unik, seluruh rentang & kategori, relasi antarvariabel | Kelompok D |
| 4. Normal, kosong, duplikat, tidak ditemukan, batas, invalid, incomplete, tie | V01–V19, L01–L05, R02–R07, F02–F03, S06 |
| 5. Clean build C++17 `-Wall -Wextra -pedantic` | `make cleanbuild` (ditambah `-Werror`) |
| 6. Hanya hasil aktual | Tabel ditulis otomatis; log di `tests/log_tahap10.txt` |
| 7. Perbaiki defect tanpa mengubah formula | §4 |

## 4. Defect yang ditemukan

| ID | Ditemukan oleh | Gejala | Penyebab | Perbaikan | Status |
|---|---|---|---|---|---|
| D-01 | TC-V13, TC-V14 (FAIL pada run pertama) | `"0x10"` dibaca sebagai jarak 16 km (VALID); `" 45"` dengan spasi di depan dianggap VALID | `parseAngka()` memakai `std::strtod`, yang menerima heksadesimal dan melewati spasi di depan | `parseAngka()` sekarang hanya menerima karakter desimal (`0-9 . + - e E`) dan tidak boleh diawali `e`. Formula tidak berubah. | Diperbaiki, TC-V13/V14 PASS |

Tidak ada perubahan formula, bobot, rubrik, atau target. Dataset utama tetap sama (sha256 `2340722f…`).

## 5. Hal yang ambigu (didokumentasikan, tidak diubah)

| Hal | Perilaku sekarang | Alasan |
|---|---|---|
| Notasi ilmiah (`1e2`) | Diterima sebagai 100 | Tetap angka desimal yang sah; tidak ada aturan spesifikasi yang melarang. |
| ID `TRIP-000` | Format dianggap sah | §7 hanya mensyaratkan pola `TRIP-NNN` dan unik; dataset sendiri memakai 001–030. |
| Kondisi dengan spasi tepi (`"Lancar "`) | INVALID | §7 mensyaratkan kondisi **persis** salah satu dari empat nilai. Menu sudah memangkas spasi input. |
| Spasi setelah koma di CSV (`TRIP-001, 50`) | Angka tersebut INVALID | Format CSV proyek tidak memakai spasi; file yang dibuat program juga tidak. |

## 6. Uji paritas demo web

Folder `web/` **belum ada** (dibuat di tahap 12). Uji paritas C++ vs web dan `TEST_PARITY.md`: **NOT RUN**.
