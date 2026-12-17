# Laporan teknis SIPEB-K16 — Pemantauan Efisiensi Bahan Bakar

Kelompok K16 · UAS Teori & Praktik Algoritma Pemrograman · Implementasi C++17 + demo web statis.
Semua data fiktif (seed 42). Formula, bobot, dan target adalah rancangan simulasi, bukan standar resmi atau bukti empiris.

## 1. Masalah

Efisiensi bahan bakar tidak bisa dinilai dari liter saja. Volume kecil pada jarak pendek belum tentu efisien, dan
kondisi jalan mengubah makna angka. Dibutuhkan aplikasi yang memisahkan data sah dari data kosong atau salah,
menghitung skor dengan bobot tetap, lalu membuat ranking yang dapat ditelusuri ke rumusnya.

## 2. Kebutuhan

Ringkasan dari `PROJECT_SPEC.md` §8–9:

- **Fungsional:** 30 record sintetis seed 42 (FR-01); status `VALID`/`DATA_INCOMPLETE`/`INVALID` (FR-02); skor enam
  indikator, M1, M2, S (FR-04–FR-10); ranking Selection Sort dengan tie-break (FR-11); Linear Search (FR-12); CRUD
  linked list (FR-13); riwayat stack (FR-14); header skenario (FR-15).
- **Nonfungsional:** C++17 `g++`; console; presisi penuh, tampil 2 desimal; deterministik; tanpa secret; gratis; hasil
  uji dicatat jujur.

## 3. Desain IPO dan alur

| Input | Proses | Output |
|---|---|---|
| CSV 30 record (`id_trip`, `jarak_km`, `volume_liter`, `kondisi`), perintah menu, target 12.0 km/L | Validasi status → turunan (v_eq, km/L, L/100 km, deviasi) → normalisasi min–maks → M1, M2, S → Selection Sort → Linear Search → CRUD / stack / simpan-muat | Header skenario, tabel skor 2 desimal, ranking VALID, daftar record yang dikecualikan beserta alasan, hasil cari, riwayat |

```mermaid
flowchart TD
  A[Mulai] --> B[Muat CSV ke linked list]
  B --> C{Status record}
  C -- VALID --> D[Hitung M1: jarak 50, volume v_eq per kondisi, kondisi 100/75/50/25]
  C -- DATA_INCOMPLETE / INVALID --> X[Tidak diberi skor, tampil alasan]
  D --> E[Hitung M2: km/L, L/100 km, deviasi dari 12 km/L]
  E --> F[S = 0.50 M1 + 0.50 M2]
  F --> G[Selection Sort: S turun, M2 turun, id naik]
  G --> H[Tampil ranking]
  H --> I{Menu berikutnya}
  I -- CRUD --> J[Ubah linked list + push riwayat] --> D
  I -- Undo --> K[Pop stack, kembalikan data] --> D
  I -- Cari --> L[Linear Search id/kondisi]
  I -- Simpan/Muat --> M[CSV transaksional] --> B
  I -- Keluar --> Z[Selesai]
```

Desain lengkap (pseudocode dan enam flowchart) ada di `docs/design.md`.

## 4. Struktur data

| Struktur | Definisi | Peran |
|---|---|---|
| `Candidate` (`src/candidate.h`) | id, jarak, volume, kondisi, teks asli, status, alasan, 6 skor indikator, M1, M2, S (awal NaN) | Satu perjalanan |
| `Node` + `DaftarTrip` (`src/linked_list.h`) | singly linked list dengan `head_`, `tail_`, `jumlah_` | Data aktif |
| `std::vector<Candidate>` salinan | hanya record VALID | Bahan Selection Sort; data asli tidak teracak |
| `StackAksi` (`src/riwayat.h`) | array `Aksi[50]` + indeks `atas_` | Riwayat dan undo |

Skor non-VALID tetap NaN sehingga tidak pernah tampak sebagai 0.

## 5. Formula

| Modul | Indikator | Bobot | Rumus (asumsi tertulis di `PROJECT_SPEC.md` §6) |
|---|---|---:|---|
| M1 | Jarak tempuh (DESCRIPTIVE) | 50 | skor tetap 50 untuk semua record VALID |
| M1 | Volume (COST_CONDITIONAL) | 30 | v_eq = 100·volume/jarak; COST min–maks di stratum kondisi yang sama (≥ 2 record), fallback semua VALID; batas [0,100] |
| M1 | Kondisi (CATEGORY) | 20 | Lancar 100, sedang 75, padat 50, berat 25 |
| M2 | Efisiensi km/L (BENEFIT) | 40 | e = jarak/volume; BENEFIT min–maks |
| M2 | Konsumsi L/100 km (COST) | 40 | 100·volume/jarak; COST min–maks |
| M2 | Deviasi dari target (COST) | 20 | d = 100·\|e − 12\|/12; COST min–maks |
| Akhir | S | — | 0.50·M1 + 0.50·M2 |

`max == min` → skor 50 dan dicatat. Pembagian nol dicegah oleh validasi (jarak dan volume > 0) dan fungsi turunan
yang mengembalikan NaN bila pembagi ≤ 0. Contoh hitung manual TRIP-006 (49.2 km, 4.16 L, sedang):
M1 = 58.7479849083, M2 = 75.4733851707, S = 67.1106850395 (`docs/m1_method.md`, `docs/m2_method.md`).

## 6. Generator data

`tools/generate_data.cpp`: `std::mt19937` seed 42 dengan transformasi uniform/normal buatan sendiri agar sama di semua
platform. Kuota kondisi 10/9/6/5 diacak Fisher–Yates. Jarak diambil dari rentang per kondisi; efisiensi = dasar kondisi
(14/12/9.5/7.5 km/L) + 1.2·N(0,1), dikurangi 0.8 bila jarak < 15 km, dibatasi [4, 22]; volume = jarak/efisiensi.
TRIP-030 disalin dari TRIP-006 untuk menguji tie-break. Hash dataset `2340722f…` sama setiap kali dibuat ulang.
Fixture terpisah berisi 13 kasus salah untuk uji status. Detail: `docs/data_dictionary.md`.

## 7. Enam materi RPS

Tabel lengkap file, fungsi, dan bukti ada di `docs/pemetaan_rps.md`. Ringkasnya: Selection Sort (`urutkanRanking`),
Linear Search (`cariIdLinear`, `cariNode`), pointer (`Node*`, `hitungSkorAkhir(Candidate*)`), linked list (`DaftarTrip`),
stack LIFO (`StackAksi`), dan call stack (rantai `tampilkanRanking → … → lebihDulu` dengan pencatat `JejakPanggilan`).

## 8. Implementasi

| Tahap | Hasil |
|---|---|
| 03 | Generator dan dataset |
| 04 | `Candidate`, validasi, linked list, CRUD, muat CSV |
| 05 | Selection Sort, Linear Search, jejak call stack |
| 06 | M1 |
| 07 | M2 |
| 08 | Skor akhir dan menu console 0–10 |
| 09 | Stack riwayat, undo (menu 11), simpan/muat CSV transaksional |
| 10 | Test plan, perbaikan defect D-01 (parser angka) |
| 11 | Validator, statistik, sensitivitas |
| 12 | Dokumentasi, audit, demo web, uji paritas |

## 9. Pengujian

| Uji | Kasus | Hasil terakhir |
|---|---:|---|
| `test_tahap04` … `test_tahap10` | 82 + 35 + 42 + 36 + 55 + 59 + 55 = 364 | 0 FAIL |
| `make memcheck` (ASan + UBSan) | uji 04–10, aplikasi e2e, validator | tanpa laporan error/leak |
| `make cleanbuild` | semua program, `-Werror` | 0 warning |
| `make test11` | validator pada data benar dan rusak | data benar diterima, data rusak ditolak |
| `make parity` | 7 vector, 91 baris | identik C++17 vs web |

Test plan ber-ID dengan kolom actual yang ditulis program: `docs/hasil_uji_tahap10.md`. Defect D-01 (`"0x10"` dan
`" 45"` diterima sebagai angka) ditemukan oleh uji dan diperbaiki tanpa mengubah formula.

## 10. Validasi dan sensitivitas

Dari `docs/validation_report.md`: 17 cek validasi PASS; S min 15.00, max 80.96, median 66.75; korelasi jarak–volume
0.968 dan urutan km/L Lancar > sedang > padat > berat adalah **karakteristik generator**, bukan temuan empiris. Delapan
skenario WHAT-IF (bobot dan target) memberi Spearman ρ 0.829–0.987 terhadap baseline; paling peka bila bobot deviasi M2
dibuat dominan. Bobot baseline tidak diubah.

## 11. Keterbatasan

- Data sintetis 30 record satu seed; tidak mewakili kendaraan nyata.
- Skor jarak konstan 50 tidak membedakan record; bobot 50% hanya menambah 25 poin tetap ke M1.
- skor_volume (M1) dan skor_konsumsi100 (M2) sama-sama berasal dari liter/100 km.
- Normalisasi min–maks bergantung isi dataset; menambah satu record bisa mengubah skor record lain.
- Target 12 km/L dan batas 1000 km / 200 L adalah asumsi simulasi.
- Demo web adalah port JavaScript; kebenarannya dijaga lewat uji paritas, bukan dengan menjalankan binary C++17.

## 12. Kendala, solusi, dan alternatif

| Kendala | Solusi / alternatif yang diambil |
|---|---|
| Big Pickle (OpenCode) membalas `Free usage limit reached` saat tahap 03 pada akun utama | FULL STOP sesuai aturan; tidak retry berulang. |
| Saran ganti akun (akun anggota kedua) dan model gratis lain di OpenCode juga terkena limit | Dicoba masing-masing satu kali, lalu dihentikan. |
| Reset limit tidak pasti (perkiraan 5–8 jam), tidak cukup untuk tahap 03–12 sebelum batas Kamis 17-12-2026 24.00 | Dosen di grup kelas (2026-12-14) mengizinkan memakai provider lain bila kendala tidak teratasi. Tahap 03–12 dikerjakan dengan Claude (Anthropic) tanpa biaya, kartu, atau API key di repository. |
| Kebijakan kelompok: commit harus atas nama anggota | Claude menulis kode dan menjalankan uji di Codespace; anggota memeriksa lalu menjalankan sendiri `git add`, `git commit`, `git push`. |
| Satu kali browser kerja terlogin ke akun lain sehingga codespace tidak terlihat | Pengguna login ulang ke akun pemilik; pekerjaan dilanjutkan di codespace yang sama. |
| Defect parser angka (D-01) | Ditemukan oleh test plan tahap 10, diperbaiki, diuji ulang. |
| GitHub Pages butuh repository publik | Menunggu persetujuan eksplisit semua anggota; status dicatat jujur di `WEB_DEMO_URL.txt` dan `PROGRESS.md`. |

Kronologi rinci: `PROGRESS.md` §7.
