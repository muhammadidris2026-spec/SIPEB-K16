# Catatan Algoritma — Tahap 05 (Sorting, Searching, Call Stack)

**Kode:** `src/ranking.h`, `src/ranking.cpp`
**Uji:** `tests/test_tahap05.cpp` (`make test05`, `make memcheck`, `make larangan`)

Tidak ada `std::sort`, `std::find`, `std::list`, atau `std::stack` di `src/`. Ini dicek otomatis oleh `make larangan`.

## 1. Lokasi kode

| Materi | Fungsi | File |
|---|---|---|
| Sorting manual | `urutkanRanking()`, `cariIndeksTerbaik()`, `lebihDulu()` | `src/ranking.cpp` |
| Searching manual | `cariIdLinear()` (array), `cariKondisiLinear()` (linked list), `DaftarTrip::cariNode()` (linked list, tahap 04) | `src/ranking.cpp`, `src/linked_list.cpp` |
| Call stack | Rantai `tampilkanRanking()` → `bangunRanking()` → `urutkanRanking()` → `cariIndeksTerbaik()` → `lebihDulu()`; pencatat `JejakPanggilan` | `src/ranking.cpp` |

## 2. Selection Sort

### 2.1 Aturan urutan

Sesuai `PROJECT_SPEC.md` FR-11 dan `docs/design.md` §8:

1. `skor_akhir` menurun
2. bila seri: `m2` menurun
3. bila masih seri: `id_trip` menaik

Dua nilai dianggap seri bila selisihnya ≤ `EPS_SKOR = 1e-9`, supaya galat pembulatan desimal tidak memengaruhi urutan.

> Catatan: prompt `05_sort_search_callstack.md` memberi contoh tie-break "M1 menurun", **kecuali spesifikasi proyek menyatakan aturan berbeda**. Spesifikasi proyek K16 (FR-11) memakai M2, jadi M2 yang dipakai. Untuk mengganti ke M1 cukup ubah baris kedua di `lebihDulu()`.

### 2.2 Pseudocode

```text
FUNGSI lebihDulu(a, b)
    JIKA |a.S - b.S| > EPS   KEMBALIKAN a.S > b.S
    JIKA |a.M2 - b.M2| > EPS KEMBALIKAN a.M2 > b.M2
    KEMBALIKAN a.id < b.id

PROSEDUR urutkanRanking(data[0..n-1])
    UNTUK i = 0 SAMPAI n-2
        terbaik = cariIndeksTerbaik(data, i)
        JIKA terbaik != i
            tukar SELURUH record data[i] dan data[terbaik]

FUNGSI cariIndeksTerbaik(data, mulai)
    terbaik = mulai
    UNTUK j = mulai+1 SAMPAI n-1
        JIKA lebihDulu(data[j], data[terbaik])  terbaik = j
    KEMBALIKAN terbaik
```

`bangunRanking()` lebih dulu menyalin hanya record `VALID` dari linked list ke array, lalu mengurutkan salinan itu. Linked list asli tidak berubah, dan record `DATA_INCOMPLETE`/`INVALID` tidak pernah ikut ranking.

### 2.3 Trace contoh (skor diisi manual)

| id | S | M2 |
|---|---:|---:|
| TRIP-001 | 62.5 | 55 |
| TRIP-002 | 71.0 | 60 |
| TRIP-003 | 62.5 | 58 |
| TRIP-004 | 48.2 | 40 |
| TRIP-005 | 71.0 | 60 |

| Putaran | Indeks terbaik | Tukar? | Urutan setelah putaran |
|---|---|---|---|
| awal | – | – | 001, 002, 003, 004, 005 |
| i = 0 | 1 (TRIP-002; S 71.0, id lebih kecil dari 005) | ya | 002, 001, 003, 004, 005 |
| i = 1 | 4 (TRIP-005; S 71.0) | ya | 002, 005, 003, 004, 001 |
| i = 2 | 2 (TRIP-003; S 62.5, M2 58 > 55) | tidak | 002, 005, 003, 004, 001 |
| i = 3 | 4 (TRIP-001; S 62.5 > 48.2) | ya | 002, 005, 003, 001, 004 |

Hasil akhir: TRIP-002, TRIP-005, TRIP-003, TRIP-001, TRIP-004 dengan 10 perbandingan. Contoh ini juga diuji di `tests/test_tahap05.cpp` ("contoh trace dokumen").

### 2.4 Kompleksitas

- Perbandingan selalu `n(n−1)/2`, apa pun urutan awalnya. Terbukti oleh uji: n = 5 → 10, n = 30 → 435.
- Waktu O(n²) untuk kasus terbaik, rata-rata, dan terburuk. Penukaran paling banyak n − 1 kali.
- Memori tambahan O(1) untuk proses sort, ditambah O(n) untuk salinan array record VALID di `bangunRanking()`.
- Selection Sort tidak stabil. Ini tidak jadi masalah karena aturan urutan selalu berakhir di `id_trip` yang unik, sehingga hasilnya tetap deterministik.

## 3. Linear Search

### 3.1 Pseudocode

```text
FUNGSI cariIdLinear(data[0..n-1], id)
    UNTUK i = 0 SAMPAI n-1
        JIKA data[i].id == id  KEMBALIKAN i     // berhenti di kecocokan pertama
    KEMBALIKAN -1                               // semua data sudah diperiksa

FUNGSI cariKondisiLinear(list, kondisi)
    hasil = []
    p = head
    SELAMA p != nullptr
        JIKA p.data.kondisi == kondisi  tambahkan p ke hasil
        p = p.next
    KEMBALIKAN hasil
```

| Fungsi | Kunci | Kondisi berhenti | Keluaran |
|---|---|---|---|
| `cariIdLinear` | `id_trip` (unik) | cocok pertama, atau akhir array | indeks, atau −1 |
| `cariKondisiLinear` | `kondisi` (tidak unik) | akhir list (semua dicek) | daftar pointer node, bisa kosong |

Pencarian peka huruf besar/kecil: `lancar` ≠ `Lancar`, sesuai aturan kategori di §7 spesifikasi.

### 3.2 Kompleksitas

- `cariIdLinear`: terbaik O(1) (di posisi pertama), rata-rata dan terburuk O(n).
- `cariKondisiLinear`: selalu O(n), karena semua node harus diperiksa untuk mengumpulkan semua yang cocok.

## 4. Call Stack

Call stack di sini adalah **call stack mesin yang sebenarnya**. Tidak ada struktur `CallStack` buatan yang menggantikannya. Setiap kali fungsi dipanggil, mesin menyimpan parameter, variabel lokal, dan alamat kembali. Saat fungsi selesai, kendali kembali ke pemanggil dalam urutan LIFO.

`JejakPanggilan` hanya **pencatat**. Objek ini dibuat di awal setiap fungsi dalam rantai: konstruktornya mencetak "masuk", destruktornya mencetak "keluar" saat fungsi berakhir. Pencatatan mati secara default, dan dinyalakan dengan `JejakPanggilan::aktifkan(&std::cout)`.

Jejak nyata dari uji (`make test05`, dua record):

```text
-> masuk tampilkanRanking
  -> masuk bangunRanking
    -> masuk urutkanRanking
      -> masuk cariIndeksTerbaik
      <- keluar cariIndeksTerbaik
    <- keluar urutkanRanking
  <- keluar bangunRanking
<- keluar tampilkanRanking
```

- Fungsi yang masuk terakhir (`cariIndeksTerbaik`) keluar pertama, jadi urutannya LIFO.
- `lebihDulu()` juga bagian dari rantai, tapi sengaja tidak dicatat, karena dipanggil n(n−1)/2 kali dan akan membuat jejak terlalu panjang.
- Mulai tahap 06–08, `hitungSkor…()` akan masuk ke rantai ini sebelum sorting, dan menu utama akan menjadi puncaknya.

## 5. Hasil uji

Lihat `PROGRESS.md` §10 untuk perintah dan hasil aktual.
