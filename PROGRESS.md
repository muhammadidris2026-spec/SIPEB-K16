# PROGRESS — SIPEB-K16

**Terakhir diperbarui:** 2026-12-16 — Tahap 02 selesai (desain IPO/flowchart); tidak melanjutkan ke tahap 03.  
**Model:** Big Pickle melalui OpenCode (satu-satunya model yang digunakan).  
**Lingkungan kerja:** `/workspaces/SIPEB-K16` (workspace/OpenCode). Status kuota GitHub Codespaces dan GitHub Pages **tidak diverifikasi** pada tahap ini.

## 1. Status 12 tahap

| Tahap | File prompt | Status | Bukti / catatan |
|---:|---|---|---|
| 01 | `01_analisis_spesifikasi.md` | **SELESAI** | `PROJECT_SPEC.md`, `AGENTS.md`, dan `PROGRESS.md` dibuat; tidak ada kode aplikasi. Bukti di §2–§4 lama. |
| 02 | `02_desain_ipo_flowchart.md` | **SELESAI** | `docs/design.md` dibuat (IPO keseluruhan + M1/M2, pseudocode, struktur `Candidate`/`Node`/stack, menu, validasi/error handling, aturan ranking, 6 flowchart Mermaid, analisis kompleksitas). Tidak ada source code aplikasi. Bukti di §2–§4. |
| 03 | `03_generator_30_data_cpp17.md` | BELUM DIMULAI | `NOT RUN`. |
| 04 | `04_pointer_linked_list_crud.md` | BELUM DIMULAI | `NOT RUN`. |
| 05 | `05_sort_search_callstack.md` | BELUM DIMULAI | `NOT RUN`. |
| 06 | `06_implementasi_m1.md` | BELUM DIMULAI | `NOT RUN`. |
| 07 | `07_implementasi_m2.md` | BELUM DIMULAI | `NOT RUN`. |
| 08 | `08_integrasi_menu_ranking.md` | BELUM DIMULAI | `NOT RUN`. |
| 09 | `09_stack_filehandling.md` | BELUM DIMULAI | `NOT RUN`. |
| 10 | `10_pengujian.md` | BELUM DIMULAI | `NOT RUN`. |
| 11 | `11_validasi_sensitivitas.md` | BELUM DIMULAI | `NOT RUN`. |
| 12 | `12_dokumentasi_demo_audit.md` | BELUM DIMULAI | `NOT RUN`. `WEB_DEMO_URL.txt` belum dibuat; tidak ada URL yang diklaim aktif. |

## 2. File dibuat / diubah

### Tahap 01

| File | Aksi | Isi singkat |
|---|---|---|
| `PROJECT_SPEC.md` | Dibuat (228 baris saat diverifikasi) | Masalah, tujuan, aktor, ruang lingkup/non-fitur, FR-01…FR-15, NFR-01…NFR-09, IPO, tabel indikator K16 utuh, asumsi §6, status record §7, peta 6 materi RPS, risiko, AC-01…AC-10. |
| `AGENTS.md` | Dibuat (45 baris saat diverifikasi) | Aturan urutan prompt, Big Pickle + FULL STOP, larangan biaya, aturan C++17/manual, kejujuran hasil, izin publikasi, batas tahap 01. |
| `PROGRESS.md` | Dibuat | Catatan status 12 tahap, bukti aktual, hasil, dan masalah terbuka. |

### Tahap 02

| File | Aksi | Isi singkat |
|---|---|---|
| `docs/design.md` | Dibuat | IPO keseluruhan + IPO M1/M2; struktur `Candidate`/`Node`/ActionStack; pseudocode alur utama, validasi, hitung skor/call stack, Selection Sort, Linear Search, stack LIFO; menu; validasi/error handling; aturan ranking; 6 flowchart Mermaid (alur utama, validasi, hitung skor, sorting, searching, penyimpanan/riwayat); analisis kompleksitas; catatan asumsi §6. |
| `PROGRESS.md` | Diperbarui | Menambahkan status/bukti tahap 02. |

Tidak ada file `.cpp`, `.h`, `.js`, `.html`, `.css`, `.csv`, atau dataset yang dibuat/diubah pada tahap 01–02. Tidak ada commit atau push.

## 3. Perintah yang dijalankan dan hasil aktual

| Perintah / pemeriksaan | Hasil aktual |
|---|---|
| `git status --short --branch` | `## main...origin/main` (bersih pada awal sesi). |
| `git remote -v` | `origin https://github.com/muhammadidris2026-spec/SIPEB-K16 (fetch)` dan `(push)`. |
| `git status --short` (setelah penulisan dua file pertama) | Hanya `?? AGENTS.md` dan `?? PROJECT_SPEC.md`. `PROGRESS.md` dibuat setelah pemeriksaan ini. Tidak ada file kode baru. |
| `git ls-files && git log -1 --format='%h %s'` | 15 file ter-track: `00_README.md`…`12_dokumentasi_demo_audit.md` dan `README.md`. Commit terakhir `666a963 Add files via upload`. **Tidak ada** workbook `.xlsx`/`.xls`/`.csv`, dokumen pembagian kelompok, atau data dictionary. |
| Pencarian path `**/*.{xlsx,xls,csv,pdf,docx,md,txt}` | Hanya file prompt Markdown dan `README.md`; mengonfirmasi ketiadaan workbook dan dokumen pembagian kelompok. |
| `grep -nE 'skor_jarak\|v_eq\|TARGET_KM_PER_LITER\|TIDAK tersedia\|COST_CONDITIONAL\|DESCRIPTIVE\|12\.0 km/liter' PROJECT_SPEC.md` | Ditemukan di baris 12–14 (sumber tidak tersedia), 74–75 (tabel indikator), 101–128 (asumsi §6.1–§6.3), 152–153 (FR), 183–184 (IPO), 205–208 (risiko), 221 (AC-03). |
| `wc -l PROJECT_SPEC.md AGENTS.md` | `228 PROJECT_SPEC.md`, `45 AGENTS.md`, `273 total`. |
| Pembacaan file (tool read) | `00_README.md` 95 baris, `01_analisis_spesifikasi.md` 75 baris, `README.md` 2 baris, daftar direktori 15 entri. File prompt 02–12 **tidak dibaca**. |

## 4. Hasil aktual

- **PASS — dokumentasi:** tiga file tahap 01 terbuat dan berisi bagian yang diminta prompt 01.
- **PASS — sumber:** ketiadaan workbook dan dokumen pembagian kelompok tercatat eksplisit di `PROJECT_SPEC.md` §0 dan `AGENTS.md` §5.
- **PASS — bobot:** tabel indikator disalin utuh; M1 `50+30+20=100`, M2 `40+40+20=100`, `S = 0.50M1 + 0.50M2`; tidak ada bobot yang diubah.
- **PASS — asumsi eksplisit:** `PROJECT_SPEC.md` §6 memuat rumus Jarak DESCRIPTIVE (`skor_jarak = 50.0`), rumus Volume COST_CONDITIONAL (`v_eq` liter/100 km, normalisasi COST per stratum kondisi, fallback seluruh record, `max==min → 50`), dan target deviasi M2 `12.0 km/liter` (`d = 100×|e−12.0|/12.0`).
- **PASS — batas tahap:** tidak ada kode aplikasi, tidak ada tahap 02, tidak ada push/publikasi.
- **NOT RUN — kompilasi `g++`:** belum ada source C++17 pada tahap ini; tidak ada klaim build sukses.
- **NOT RUN — pengujian, demo web, GitHub Pages:** tidak dijalankan dan tidak diklaim berhasil.

## 5. Masalah belum selesai

1. **SUMBER_TERBATAS:** workbook data dictionary dan dokumen pembagian kelompok tidak ada di repo. Kode kelompok/tema hanya dicocokkan dari `00_README.md`, `README.md`, dan `01_analisis_spesifikasi.md`. Perlu konfirmasi dosen/kelompok bila dokumen resmi tersedia.
2. **ASUMSI_PERLU_PERSETUJUAN:** tiga asumsi di `PROJECT_SPEC.md` §6 (skor Jarak netral 50, proksi `v_eq` + stratum kondisi, target `12.0 km/liter`) harus disetujui sebelum simulasi; efek konstan 25 poin pada M1 dan korelasi `v_eq` dengan M2 sudah dicatat sebagai risiko.
3. **Batas simulasi buatan:** `jarak ≤ 1000 km` dan `volume ≤ 200 L` ditetapkan sebagai asumsi untuk aturan `INVALID`, bukan standar nyata; perlu tinjauan pada tahap validasi.
4. **PUBLISH_BLOCKED:** belum ada persetujuan eksplisit untuk repository publik/GitHub Pages; tidak ada push atau aktivasi Pages.
5. **NOT VERIFIED:** kuota Codespaces gratis dan status akses gratis tidak diperiksa secara terpisah; tidak ada tindakan berbayar. Tidak ada indikasi limit Big Pickle pada sesi ini, dan tidak ada model/fallback lain yang dipakai.
6. **Tahap 02–12 belum dimulai** sesuai perintah. Diperlukan instruksi eksplisit dari pengguna untuk melanjutkan.

## 6. Langkah berikutnya

Hentikan pekerjaan di tahap 01. Lanjutkan hanya jika pengguna secara eksplisit meminta tahap 02 dan akses Big Pickle gratis masih tersedia. Sebelum simulasi, minta persetujuan atas asumsi di `PROJECT_SPEC.md` §6.
