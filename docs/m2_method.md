# Metode M2 — Efisiensi (Tahap 07)

**Kode:** `src/skor.h`, `src/skor.cpp` (bagian "Tahap 07")
**Uji:** `tests/test_tahap07.cpp` (`make test07`)
**Sumber aturan:** `PROJECT_SPEC.md` §5 (bobot) dan §6.3 (target simulasi)

## 1. Rumus dan bobot

```latex
M2 = 0.40 \cdot S_{efisiensi} + 0.40 \cdot S_{konsumsi} + 0.20 \cdot S_{deviasi}
```

| Indikator | Bobot | Satuan | Turunan dari variabel sumber | Arah | Fungsi |
|---|---:|---|---|---|---|
| Efisiensi km per liter | 40% | km/L | e = jarak_km / volume_liter | BENEFIT | `hitungEfisiensi()` |
| Konsumsi per 100 km | 40% | L/100 km | k = 100 × volume_liter / jarak_km | COST | `hitungKonsumsi100()` |
| Deviasi dari target efisiensi | 20% | % | d = 100 × \|e − 12.0\| / 12.0 | COST | `hitungDeviasi()` |

Total bobot 40 + 40 + 20 = 100. Ini dicek saat compile dengan `static_assert` dan juga oleh uji.

**Target simulasi:** `TARGET_KM_PER_LITER = 12.0` km/L. Ini asumsi simulasi K16 (`PROJECT_SPEC.md` §6.3), **bukan** standar kendaraan atau angka resmi. Target ≤ 0 ditolak: `hitungSemuaM2()` tidak menghitung apa pun, lalu mengembalikan `target_valid = false`.

## 2. Normalisasi

Normalisasi memakai fungsi yang sama dengan M1 (`normalisasiBenefit()` / `normalisasiCost()`), di antara **semua record VALID dalam satu list (satu skenario)**:

```text
S_efisiensi = BENEFIT(e)   = 100 × (e − e_min) / (e_max − e_min)
S_konsumsi  = COST(k)      = 100 × (k_max − k) / (k_max − k_min)
S_deviasi   = COST(d)      = 100 × (d_max − d) / (d_max − d_min)
bila max − min ≤ 1e−12  →  skor = 50, dan catatan penjelasan ditambahkan
```

`hitungSemuaM2()` bekerja dalam dua lintasan atas linked list. Lintasan pertama mencari rentang min–maks. Lintasan kedua menormalisasi dan mengagregasi, dengan mengubah record lewat pointer ke node.

## 3. Penjagaan data

- **Pembagian nol:** `hitungEfisiensi()` mengembalikan NaN bila volume ≤ 0, `hitungKonsumsi100()` bila jarak ≤ 0, dan `hitungDeviasi()` bila target ≤ 0. Record VALID tidak pernah mengenai kondisi ini, karena validasi tahap 04 menolak nilai ≤ 0.
- **Indikator wajib kosong / tidak valid:** record `DATA_INCOMPLETE` dan `INVALID` dilewati. Skornya tetap NaN, bukan 0.
- **Tidak ada record VALID:** tidak ada normalisasi dan tidak ada pembagian.

## 4. Contoh hitung manual — TRIP-006

Data: 49.2 km, 4.16 L. Rentang dari 30 record VALID:

| Turunan | min | maks |
|---|---:|---:|
| e (km/L) | 5.4910714286 (TRIP-023) | 16.2711864407 (TRIP-005) |
| k (L/100 km) | 6.1458333333 (TRIP-005) | 18.2113821138 (TRIP-023) |
| d (%) | 0.4206098843 (TRIP-021) | 54.2410714286 (TRIP-023) |

| Langkah | Perhitungan | Hasil |
|---|---|---|
| e | 49.2 / 4.16 | 11.8269230769 km/L |
| k | 100 × 4.16 / 49.2 | 8.4552845528 L/100 km |
| d | 100 × \|11.8269230769 − 12\| / 12 | 1.4423076923 % |
| S_efisiensi | 100 × (11.8269 − 5.4911) / (16.2712 − 5.4911) | 58.7735069731 |
| S_konsumsi | 100 × (18.2114 − 8.4553) / (18.2114 − 6.1458) | 80.8591282375 |
| S_deviasi | 100 × (54.2411 − 1.4423) / (54.2411 − 0.4206) | 98.1016554324 |
| **M2** | 0.40 × 58.7735 + 0.40 × 80.8591 + 0.20 × 98.1017 | **75.4733851707** (tampil 75.47) |

Nilai di atas dihitung terpisah dari program, lalu dicocokkan dengan hasil C++ di `tests/test_tahap07.cpp` (toleransi 1e−8).

Sebagai gambaran untuk tahap 08: dengan M1 TRIP-006 = 58.7479849083 (tahap 06), skor akhirnya S = 0.5 × 58.7480 + 0.5 × 75.4734 = 67.1106850395. Nilai ini baru dihitung program di tahap 08.

## 5. Catatan perilaku

- **Efisiensi di atas target juga mengurangi skor deviasi.** Perjalanan 18 km/L punya skor efisiensi tinggi, tetapi deviasinya 50%. Ini konsekuensi definisi "selisih absolut" di spesifikasi, dan sudah diuji ("efisiensi di atas target").
- **TRIP-023** adalah yang paling boros sekaligus terjauh dari target, sehingga ketiga skornya 0 dan M2 = 0.
- **Korelasi:** e dan k adalah kebalikan satu sama lain (k = 100 / e), jadi skor efisiensi dan konsumsi bergerak searah walaupun rumus normalisasinya berbeda (BENEFIT linear pada e, COST linear pada k). Bersama v_eq di M1 (sama dengan k), ini dibahas di analisis sensitivitas tahap 11.

## 6. Asumsi dan keterbatasan

- Target 12.0 km/L adalah asumsi simulasi satu skenario. Target lain harus ditulis eksplisit di dokumen dan di header keluaran.
- Normalisasi hanya berlaku di dalam satu dataset. Skor tidak boleh dibandingkan dengan kelompok lain.
- Volume diasumsikan sebagai bahan bakar yang benar-benar terpakai untuk perjalanan itu.

## 7. Hasil uji

Lihat `PROGRESS.md` §12.
