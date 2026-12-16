# Metode M1 — Pemantauan (Tahap 06)

**Kode:** `src/skor.h`, `src/skor.cpp`
**Uji:** `tests/test_tahap06.cpp` (`make test06`)
**Sumber aturan:** `PROJECT_SPEC.md` §5 (bobot) dan §6.1–6.2 (asumsi simulasi)

## 1. Rumus dan bobot

```latex
M1 = 0.50 \cdot S_{jarak} + 0.30 \cdot S_{volume} + 0.20 \cdot S_{kondisi}
```

| Indikator | Bobot | Arah | Fungsi | Rumus skor (0–100) |
|---|---:|---|---|---|
| Jarak tempuh (km) | 50% | DESCRIPTIVE | `skorJarak()` | 50 untuk setiap record VALID (asumsi §6.1) |
| Volume bahan bakar (L) | 30% | COST_CONDITIONAL | `hitungVeq()`, `himpunanVolume()`, `skorVolume()` | COST pada v_eq = 100 × volume / jarak, dalam stratum kondisi (asumsi §6.2), dibatasi [0, 100] |
| Kondisi perjalanan | 20% | CATEGORY | `skorKondisi()` | Lancar 100, sedang 75, padat 50, berat 25 |

Total bobot 50 + 30 + 20 = 100. Ini dicek saat compile dengan `static_assert` dan juga oleh uji.

## 2. Normalisasi

```text
BENEFIT(x) = 100 × (x − min) / (max − min)
COST(x)    = 100 × (max − x) / (max − min)
bila max − min ≤ 1e−12  →  skor = 50
```

Fungsi `normalisasiBenefit()` dan `normalisasiCost()` juga akan dipakai M2 di tahap 07.

## 3. Aturan per indikator

**Jarak (DESCRIPTIVE).** Jarak hanya menjadi konteks. Sumber tidak memberi rumus, jadi dipakai nilai netral 50. Akibatnya setiap M1 mendapat 25 poin tetap, dan jarak tidak mengubah urutan ranking (sudah dicatat sebagai risiko di `PROJECT_SPEC.md` §6.1).

**Volume (COST_CONDITIONAL).** Liter mentah tidak dibandingkan langsung. Volume disetarakan dulu ke liter per 100 km (v_eq), lalu dibandingkan dengan record VALID yang kondisi jalannya sama. Bila stratum kondisi hanya berisi 1 record, pembandingnya diganti semua record VALID. Uji "liter lebih banyak tapi jarak jauh bisa lebih baik" membuktikan bahwa liter mentah yang kecil tidak otomatis menang.

**Kondisi (CATEGORY).** Pemetaan eksplisit, peka huruf besar/kecil. Kategori lain sudah ditolak sebagai `INVALID` oleh validasi tahap 04, sehingga tidak pernah diberi angka default.

**Record non-VALID.** Tidak dihitung sama sekali. Field skornya tetap NaN ("belum/tidak dihitung"), bukan 0.

## 4. Contoh hitung manual — TRIP-006

Data: 49.2 km, 4.16 L, kondisi `sedang`.

| Langkah | Perhitungan | Hasil |
|---|---|---|
| v_eq | 100 × 4.16 / 49.2 | 8.4552845528 L/100 km |
| Stratum `sedang` | 9 record; min v_eq 7.434656 (TRIP-019), max 10.155844 (TRIP-029) | – |
| Skor volume | 100 × (10.155844 − 8.455285) / (10.155844 − 7.434656) | 62.4932830277 |
| Skor jarak | asumsi §6.1 | 50 |
| Skor kondisi | sedang | 75 |
| **M1** | 0.50 × 50 + 0.30 × 62.4932830277 + 0.20 × 75 | **58.7479849083** (tampil 58.75) |

Nilai ini dihitung terpisah dari program, lalu dicocokkan dengan hasil C++ di `tests/test_tahap06.cpp` (toleransi 1e−8). TRIP-030 punya data identik dengan TRIP-006, jadi M1-nya juga sama.

Rentang min/maks v_eq per stratum pada dataset:

| Kondisi | n | v_eq min | v_eq max |
|---|---:|---:|---:|
| Lancar | 10 | 6.145833 | 8.088317 |
| sedang | 9 | 7.434656 | 10.155844 |
| padat | 6 | 8.821429 | 13.286713 |
| berat | 5 | 10.173913 | 18.211382 |

Semua stratum punya ≥ 2 record, jadi pada dataset utama tidak ada fallback maupun kasus max == min.

## 5. Presisi

Skor indikator dan M1 disimpan dalam `double` tanpa pembulatan. Pembulatan 2 desimal hanya terjadi saat ditampilkan.

## 6. Asumsi dan keterbatasan

- Skor jarak 50 dan proksi v_eq per stratum adalah **asumsi simulasi** K16 (`PROJECT_SPEC.md` §6), bukan rumus resmi.
- v_eq memakai input yang sama dengan indikator "Konsumsi per 100 km" di M2, jadi keduanya berkorelasi tinggi. Ini dibahas lagi di analisis sensitivitas tahap 11.
- Normalisasi hanya berlaku di dalam satu dataset dan satu skenario. Skor tidak boleh dibandingkan dengan kelompok lain.
- Rentang M1 yang mungkin pada skenario ini adalah [30, 75]: 25 (jarak) + 0–30 (volume) + 5–20 (kondisi).

## 7. Hasil uji

Lihat `PROGRESS.md` §11.
