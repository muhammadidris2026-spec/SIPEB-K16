# Data Dictionary — Dataset Sintetis K16

**Tahap:** 03 — Generator 30 data sintetis C++17
**File data:** `data/dataset_synthetic.csv`
**Generator:** `tools/generate_data.cpp`
**Asal data:** `SYNTHETIC` (fiktif). Bukan data kendaraan, pengemudi, warga, atau pelanggan nyata.
**Seed default:** `42`

## 1. Cara membangkitkan ulang

```bash
g++ -std=c++17 -Wall -Wextra -pedantic tools/generate_data.cpp -o generate_data
./generate_data            # seed 42 -> data/dataset_synthetic.csv
./generate_data 7 out.csv  # seed lain, file lain (opsional)
```

Seed sama + algoritma sama → isi file sama persis. Generator memakai `std::mt19937`
(urutan bilangannya dijamin sama di semua platform) dan mengubahnya sendiri menjadi
bilangan uniform/normal. `std::uniform_real_distribution` dan `std::normal_distribution`
sengaja tidak dipakai, karena hasilnya boleh berbeda antar-implementasi library.

## 2. Kolom

| Kolom | Tipe | Satuan | Rentang di dataset | Batas VALID (PROJECT_SPEC §7) | Keterangan |
|---|---|---|---|---|---|
| `id_trip` | teks | – | `TRIP-001` … `TRIP-030` | unik, format `TRIP-NNN` | ID perjalanan fiktif. |
| `jarak_km` | desimal (1 angka) | km | 11.5 – 178.9 | `0 < x ≤ 1000` | Jarak tempuh satu perjalanan. |
| `volume_liter` | desimal (2 angka) | liter | 1.17 – 14.47 | `0 < x ≤ 200` | Bahan bakar terpakai untuk perjalanan itu. |
| `kondisi` | kategori | – | `Lancar`, `sedang`, `padat`, `berat` | ejaan persis | Kondisi perjalanan (CATEGORY, M1). |
| `data_origin` | teks | – | `SYNTHETIC` | – | Penanda data fiktif. |
| `seed` | bilangan bulat | – | `42` | – | Seed yang dipakai saat file dibuat. |

File berisi 1 baris header + tepat 30 baris data (31 baris total). Ke-30 record utama
semuanya `VALID`.

## 3. Distribusi dan hubungan yang dibangun

Kondisi dibagi dengan kuota tetap, lalu urutannya diacak (Fisher–Yates dengan seed):

| Kondisi | Jumlah | Rentang jarak dibangkitkan (km) | Efisiensi dasar (km/liter) | Rata-rata km/liter di file |
|---|---:|---|---:|---:|
| `Lancar` | 10 | 40 – 180 | 14.0 | 14.19 |
| `sedang` | 9 | 20 – 120 | 12.0 | 11.99 |
| `padat` | 6 | 8 – 60 | 9.5 | 9.32 |
| `berat` | 5 | 5 – 40 | 7.5 | 7.99 |

Langkah per record:

1. `jarak_km` = uniform dalam rentang kondisinya, dibulatkan 1 desimal.
2. `efisiensi` = efisiensi dasar kondisi + `1.2 × N(0,1)` (variasi kendaraan/pengemudi).
3. Jika `jarak_km < 15`, efisiensi dikurangi `0.8` (perjalanan sangat pendek dibuat lebih boros).
4. Efisiensi dibatasi ke `[4, 22]` km/liter.
5. `volume_liter = jarak_km / efisiensi`, dibulatkan 2 desimal (minimal `0.01`).

Akibatnya: kondisi `padat`/`berat` cenderung berjarak pendek dan km/liter rendah;
`Lancar` cenderung berjarak jauh dan km/liter tinggi. Variasi normal membuat hubungan
ini **tidak sempurna**, sehingga ada record yang menyimpang dari pola kondisinya.

Ini adalah **karakteristik data sintetis**, bukan bukti empiris atau hubungan sebab-akibat.

## 4. Kasus uji yang sengaja ada

| Kasus | Record | Tujuan |
|---|---|---|
| Nilai seri | `TRIP-006` dan `TRIP-030` (49.2 km, 4.16 liter, `sedang`) | Skor akhir dan M2 sama → menguji tie-break `id_trip` menaik. |
| Perjalanan pendek (< 15 km) | `TRIP-007`, `TRIP-018`, `TRIP-023`, `TRIP-024` | Menguji penalti jarak pendek dan nilai batas bawah. |
| Efisiensi tertinggi | `TRIP-005` (± 16.27 km/liter) | Batas atas normalisasi BENEFIT. |
| Setiap stratum kondisi ≥ 5 record | semua | Normalisasi volume per stratum (PROJECT_SPEC §6.2) tidak perlu fallback. |

## 5. Fixture uji terpisah (bukan bagian 30 record)

`data/test_fixture_invalid.csv` berisi 13 record yang **sengaja** tidak lengkap atau
tidak valid. File ini tidak dicampur dengan dataset utama, dan kolom `expected_status`
menyatakan status yang seharusnya. Id memakai `TRIP-9xx` agar formatnya sah dan
statusnya hanya ditentukan oleh kasus yang diuji.

| Kasus | Status yang diharapkan |
|---|---|
| jarak `NA`, volume kosong, kondisi kosong (`TRIP-901`–`903`) | `DATA_INCOMPLETE` |
| jarak 0, volume 0, jarak negatif | `INVALID` |
| jarak > 1000 km, volume > 200 liter | `INVALID` |
| kondisi `macet`, kondisi `lancar` (huruf kecil) | `INVALID` |
| jarak `abc` (bukan angka) | `INVALID` |
| id `TRIP-12` (format salah) | `INVALID` |
| `TRIP-001` duplikat bila digabung dengan dataset utama (sendirian: `VALID`) | `INVALID` / ditolak |

Fixture diperbarui di tahap 04 (id `FIX-xxx` diganti `TRIP-9xx`, ditambah 2 kasus).
Dataset utama tidak berubah.

Data kosong tidak pernah diganti dengan angka 0.

## 6. Asumsi dan keterbatasan

- Rentang jarak, efisiensi dasar, sd 1.2, dan penalti 0.8 adalah **asumsi simulasi**,
  bukan angka dari standar kendaraan atau pengukuran nyata.
- Target efisiensi `12.0 km/liter` (PROJECT_SPEC §6.3) dekat dengan rata-rata dataset
  (± 11.5 km/liter), sehingga deviasi tersebar di kedua sisi target.
- `volume_liter` diasumsikan sama dengan bahan bakar yang benar-benar terpakai untuk
  perjalanan itu.
- Satu skenario saja (seed 42, target 12.0). Skor tidak boleh dibandingkan dengan
  kelompok lain seolah skalanya sama.
- Pembulatan (1 desimal jarak, 2 desimal volume) terjadi saat data dibangkitkan.
  Perhitungan skor di tahap berikutnya tetap memakai presisi penuh dari nilai di file.
