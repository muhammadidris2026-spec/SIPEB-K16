# Laporan validasi data dan sensitivitas — K16

> Dibuat otomatis oleh `tools/validator.cpp` (`make validate`) dari `data/dataset_synthetic.csv`. Semua angka di bawah
> adalah keluaran program pada run ini. Data **sintetis** (seed 42); hasil ini **bukan** bukti empiris,
> bukan klaim fairness, diagnosis, keselamatan, atau standar profesional.

## 1. Ringkasan

- Cek validasi: **17 PASS, 0 FAIL**.
- Record: 30 (VALID 30, DATA_INCOMPLETE 0, INVALID 0).
- Target efisiensi baseline: 12.0 km/L (asumsi simulasi, PROJECT_SPEC §6.3).
- Bobot baseline tidak diubah: M1 50/30/20, M2 40/40/20, S = 0.50·M1 + 0.50·M2.

## 2. Hasil cek validasi

| Cek | Status | Detail |
|---|---|---|
| Header persis | PASS | id_trip,jarak_km,volume_liter,kondisi,data_origin,seed |
| Tepat 30 record | PASS | 30 baris data |
| Jumlah kolom 6 di setiap baris | PASS | 0 baris salah |
| Tipe numerik jarak & volume | PASS | 0 baris bukan angka |
| Format desimal (jarak 1, volume 2 desimal) | PASS | 0 baris beda format |
| data_origin = SYNTHETIC | PASS | 0 baris lain |
| seed = 42 | PASS | 0 baris lain |
| ID unik | PASS | 0 duplikat di list, 0 baris ditolak loader |
| Format ID TRIP-NNN | PASS | 0 salah |
| Rentang jarak (0,1000] dan volume (0,200] | PASS | 0 di luar rentang |
| Kategori kondisi dikenal | PASS | 0 tidak dikenal |
| Status semua VALID | PASS | 30 VALID, 0 DATA_INCOMPLETE, 0 INVALID |
| Tanpa pembagian nol pada turunan | PASS | 0 record NaN |
| Konsistensi unit: km/L x L/100km = 100 | PASS | 0 record tidak konsisten |
| Efisiensi dalam batas generator [4,22] (toleransi pembulatan) | PASS | 5.49-16.27 km/L |
| Semua skor indikator dalam [0,100] | PASS | ya |
| Rekonstruksi baseline WHAT-IF = ranking aplikasi | PASS | identik |

## 3. Statistik deskriptif

| Variabel | Satuan | Min | Max | Mean | Median | SD |
|---|---|---:|---:|---:|---:|---:|
| Jarak tempuh | km | 11.50 | 178.90 | 65.35 | 51.45 | 46.61 |
| Volume bahan bakar | liter | 1.17 | 14.47 | 5.38 | 4.16 | 3.34 |
| Efisiensi (turunan) | km/L | 5.49 | 16.27 | 11.52 | 11.87 | 2.72 |
| Konsumsi per 100 km (turunan) | L/100 km | 6.15 | 18.21 | 9.25 | 8.43 | 2.65 |
| Deviasi dari target (turunan) | % | 0.42 | 54.24 | 18.00 | 15.18 | 13.93 |

Frekuensi kategori kondisi:

| Kondisi | Jumlah | Rata-rata jarak (km) | Rata-rata km/L |
|---|---:|---:|---:|
| Lancar | 10 | 96.22 | 14.19 |
| sedang | 9 | 78.53 | 11.99 |
| padat | 6 | 30.70 | 9.32 |
| berat | 5 | 21.46 | 7.99 |

Ringkasan skor (record VALID):

| Skor | Min | Max | Mean | Median | SD |
|---|---:|---:|---:|---:|---:|
| M1 | 30.00 | 75.00 | 56.18 | 57.14 | 11.13 |
| M2 | 0.00 | 86.93 | 65.56 | 75.86 | 21.59 |
| S (final) | 15.00 | 80.96 | 60.87 | 66.75 | 15.43 |

## 4. Hubungan variabel — karakteristik data sintetis

Hubungan ini **sengaja dibangun oleh generator** (`tools/generate_data.cpp`), jadi bukan temuan empiris
dan bukan hubungan sebab-akibat.

| Hubungan | Hasil | Asal di generator |
|---|---|---|
| Korelasi Pearson jarak – volume | r = 0.968 | volume = jarak / efisiensi |
| Rata-rata km/L per kondisi | Lancar 14.19, sedang 11.99, padat 9.32, berat 7.99 | efisiensi dasar 14 / 12 / 9.5 / 7.5 km/L + derau normal |
| Korelasi skor_kondisi – km/L | r = 0.871 | efisiensi dasar dipilih per kondisi |
| Korelasi skor_volume (M1) – skor_konsumsi100 (M2) | r = 0.403 | keduanya berasal dari liter/100 km (risiko di PROJECT_SPEC §6.2) |
| Korelasi M1 – M2 | r = 0.752 | akibat dua baris di atas |
| Kasus seri TRIP-006 / TRIP-030 | jarak & volume identik | disalin sengaja untuk uji tie-break |

## 5. Normalisasi, pembagian nol, outlier, unit

| Indikator | Min | Max | Jumlah = 0 | Jumlah = 100 | Di luar [0,100] |
|---|---:|---:|---:|---:|---:|
| skor_jarak | 50.00 | 50.00 | 0 | 0 | 0 |
| skor_volume | 0.00 | 100.00 | 4 | 4 | 0 |
| skor_kondisi | 25.00 | 100.00 | 0 | 10 | 0 |
| skor_efisiensi | 0.00 | 100.00 | 1 | 1 | 0 |
| skor_konsumsi100 | 0.00 | 100.00 | 1 | 1 | 0 |
| skor_deviasi | 0.00 | 100.00 | 1 | 1 | 0 |

Catatan normalisasi dari program (max == min, fallback stratum):

- Tidak ada indikator dengan max == min pada data ini.
- `skor_jarak` bernilai 50 untuk semua record karena asumsi DESCRIPTIVE §6.1 (konstan, bukan max == min).

Pembagian nol: tidak terjadi. Validasi menolak jarak/volume ≤ 0 sebelum rumus dihitung, dan fungsi turunan mengembalikan NaN bila pembagi ≤ 0 (diuji di tahap 07 dan 10).

Konsistensi unit: km/L × L/100 km = 100 untuk 30 dari 30 record.

Outlier (aturan Tukey, di luar Q1 − 1.5·IQR sampai Q3 + 1.5·IQR):

| Variabel | Batas | Record di luar batas |
|---|---|---|
| Jarak (km) | -54.73 – 181.48 | tidak ada |
| Volume (L) | -3.97 – 14.29 | TRIP-001 (14.47) |
| Efisiensi (km/L) | 3.55 – 19.28 | tidak ada |

Outlier tidak dihapus: semuanya VALID di dalam batas simulasi §7 dan berasal dari profil kondisi yang berbeda.

## 6. Analisis sensitivitas (WHAT-IF)

Skenario dihitung pada **salinan** skor indikator. Bobot baseline di `src/skor.h` dan `src/skor_akhir.h` tidak
diubah. Ranking tiap skenario memakai Selection Sort manual yang sama (tie-break S ↓, M2 ↓, id ↑).
Spearman ρ = 1 berarti urutan sama persis dengan baseline.

Baseline top-5: TRIP-005, TRIP-003, TRIP-028, TRIP-012, TRIP-019.

| Skenario | Spearman ρ | Record berubah posisi | Geser maks | Top-3 |
|---|---:|---:|---:|---|
| W1: akhir 0.30 M1 + 0.70 M2 | 0.983 | 16 | 5 | TRIP-005, TRIP-003, TRIP-028 |
| W2: akhir 0.70 M1 + 0.30 M2 | 0.978 | 19 | 5 | TRIP-005, TRIP-003, TRIP-028 |
| W3: M1 tanpa jarak konstan (volume 60, kondisi 40) | 0.982 | 19 | 5 | TRIP-005, TRIP-003, TRIP-028 |
| W4: M1 kondisi dominan (jarak 20, volume 20, kondisi 60) | 0.924 | 23 | 8 | TRIP-005, TRIP-003, TRIP-028 |
| W5: M2 bobot rata 33.3/33.3/33.3 | 0.986 | 12 | 4 | TRIP-005, TRIP-019, TRIP-009 |
| W6: M2 deviasi dominan (20/20/60) | 0.829 | 22 | 13 | TRIP-009, TRIP-019, TRIP-014 |
| T10: target 10.0 km/L (bobot baseline) | 0.983 | 10 | 6 | TRIP-005, TRIP-003, TRIP-028 |
| T14: target 14.0 km/L (bobot baseline) | 0.987 | 9 | 5 | TRIP-005, TRIP-003, TRIP-028 |

## 7. Temuan

1. Dataset lolos 17 dari 17 cek struktur, tipe, rentang, kategori, status, dan konsistensi turunan.
2. Ranking paling peka di skenario "W6: M2 deviasi dominan (20/20/60)" (ρ = 0.829). Skenario lain memberi ρ yang lebih tinggi; lihat tabel §6.
3. Skenario W3 (bobot jarak dipindah) hanya mengubah urutan lewat volume dan kondisi, karena skor jarak konstan 50 tidak membedakan record. Bobot jarak 50% di baseline memberi tambahan tetap 25 poin pada M1.
4. skor_volume (M1) dan skor_konsumsi100 (M2) berkorelasi r = 0.403. Keduanya berasal dari liter/100 km, jadi informasi konsumsi ikut terhitung di dua modul. Korelasinya tidak mendekati 1 karena skor_volume dinormalisasi per stratum kondisi, sedangkan skor_konsumsi100 di seluruh data.
5. Pola kondisi → km/L dan jarak → volume adalah hasil rancangan generator, bukan bukti tentang kendaraan nyata.

## 8. Keterbatasan

- Data sintetis 30 record dengan satu seed; statistik tidak mewakili populasi apa pun.
- Normalisasi min–maks bergantung pada isi dataset; menambah atau menghapus satu record dapat mengubah skor record lain.
- Target 12 km/L, batas 1000 km / 200 L, skor jarak 50, dan proksi v_eq adalah asumsi simulasi (PROJECT_SPEC §6–7).
- Outlier dihitung dengan aturan Tukey pada n = 30; aturan lain dapat memberi hasil berbeda.
- Tidak ada klaim validitas empiris, fairness, diagnosis, keamanan, atau kepatuhan standar profesional.

## 9. Rekomendasi

- Pertahankan bobot baseline sesuai data dictionary; gunakan skenario WHAT-IF hanya sebagai bahan diskusi.
- Bila dosen/kelompok ingin jarak berpengaruh, rumus DESCRIPTIVE perlu disepakati dulu (asumsi §6.1), bukan diubah diam-diam.
- Dokumentasikan korelasi skor_volume – skor_konsumsi100 di laporan akhir sebagai keterbatasan rancangan indikator.
- Jalankan ulang `make validate` setiap kali dataset atau asumsi berubah.
