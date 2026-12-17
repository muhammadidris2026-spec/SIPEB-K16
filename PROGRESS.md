# PROGRESS — SIPEB-K16

**Terakhir diperbarui:** 2026-12-17 — Tahap 12 selesai: dokumentasi, audit, demo web, uji paritas, dan publikasi GitHub Pages (lihat §17).  
**Model:** Tahap 01–02: Big Pickle melalui OpenCode. karena Big Pickle dan model gratis OpenCode lain terkena limit; dasar dan kronologi di §7.  
**Lingkungan kerja:** `/workspaces/SIPEB-K16` (workspace/OpenCode). Status kuota GitHub Codespaces dan GitHub Pages **tidak diverifikasi** pada tahap ini.

## 1. Status 12 tahap

| Tahap | File prompt | Status | Bukti / catatan |
|---:|---|---|---|
| 01 | `01_analisis_spesifikasi.md` | **SELESAI** | `PROJECT_SPEC.md`, `AGENTS.md`, dan `PROGRESS.md` dibuat; tidak ada kode aplikasi. Bukti di §2–§4 lama. |
| 02 | `02_desain_ipo_flowchart.md` | **SELESAI** | `docs/design.md` dibuat (IPO keseluruhan + M1/M2, pseudocode, struktur `Candidate`/`Node`/stack, menu, validasi/error handling, aturan ranking, 6 flowchart Mermaid, analisis kompleksitas). Tidak ada source code aplikasi. Bukti di §2–§4. |
| 03 | `03_generator_30_data_cpp17.md` | **SELESAI** | `tools/generate_data.cpp`, `data/dataset_synthetic.csv` (30 record, seed 42), `data/test_fixture_invalid.csv`, `docs/data_dictionary.md`, `.gitignore`. Compile tanpa warning, 30 baris data, hasil reproducible. Bukti di §8. Dikerjakan dengan Big Pickle (lihat §7). |
| 04 | `04_pointer_linked_list_crud.md` | **SELESAI** | `struct Candidate`, `struct Node`, `DaftarTrip` (linked list manual), CRUD, validasi status, load CSV; 82 uji PASS, AddressSanitizer/UBSan 0 error. Bukti di §9.
| 05 | `05_sort_search_callstack.md` | **SELESAI** | Selection Sort manual (tukar seluruh record), Linear Search id dan kondisi, rantai call stack nyata dengan pencatat jejak; 35 uji PASS, ASan/UBSan 0 error, `make larangan` PASS. Tie-break: S ↓, M2 ↓, id ↑. Bukti di §10. Dikerjakan dengan Big Pickle (lihat §7). |
| 06 | `06_implementasi_m1.md` | **SELESAI** | Fungsi terpisah per indikator M1 (jarak 50, volume COST pada v_eq per stratum, kondisi 100/75/50/25), normalisasi BENEFIT/COST + max==min → 50, M1 presisi penuh; 42 uji PASS termasuk contoh manual TRIP-006 (M1 = 58.7479849083). Bukti di §11. Dikerjakan dengan Big Pickle (lihat §7). |
| 07 | `07_implementasi_m2.md` | **SELESAI** | Efisiensi km/L (BENEFIT), konsumsi L/100 km (COST), deviasi terhadap target 12.0 km/L (COST); penjaga bagi nol; target ≤ 0 ditolak; 36 uji PASS termasuk contoh manual TRIP-006 (M2 = 75.4733851707). Bukti di §12. Dikerjakan dengan Big Pickle (lihat §7). |
| 08 | `08_integrasi_menu_ranking.md` | **SELESAI** | Skor akhir `S = 0.50M1 + 0.50M2` hanya untuk VALID; aplikasi console `build/sipeb` dengan menu tambah/tampil/ubah/hapus/hitung/ranking/cari/riwayat/simpan/muat/keluar; validasi input nonangka, di luar menu, kosong, EOF, list kosong; 55 uji PASS (unit + e2e), e2e 30 record dicatat di `tests/log_tahap08_e2e.txt`. Menu riwayat dan simpan baru berupa pesan, implementasinya tahap 09. Bukti di §13. Dikerjakan dengan Big Pickle (lihat §7). |
| 09 | `09_stack_filehandling.md` | **SELESAI** | Stack manual array kapasitas 50 (push/pop/peek/isEmpty/isFull, overflow & underflow ditolak); riwayat TAMBAH/UBAH/HAPUS + undo LIFO (menu 8 dan 11, hapus dikembalikan ke posisi semula); simpan CSV transaksional (`.tmp` lalu rename, escaping kutip, angka round-trip persis); muat transaksional (data aktif hanya diganti bila seluruh file sah); 59 uji PASS termasuk round-trip dataset/fixture. Bukti di §14. Dikerjakan dengan Big Pickle (lihat §7). |
| 10 | `10_pengujian.md` | **SELESAI** | Test plan 55 kasus (dataset, validasi & batas, list, M1/M2/S, sort/search, stack, simpan/muat, menu) dengan tabel actual yang ditulis otomatis ke `docs/hasil_uji_tahap10.md`; `make cleanbuild` dengan `-Werror` PASS; defect D-01 (`parseAngka` menerima heksadesimal & spasi) ditemukan lalu diperbaiki tanpa mengubah formula; regresi tahap 04–09 PASS. Uji paritas web `NOT RUN` (folder `web/` belum ada). Bukti di §15. Dikerjakan dengan Big Pickle (lihat §7). |
| 11 | `11_validasi_sensitivitas.md` | **SELESAI** | Validator C++17 `tools/validator.cpp` (17 cek: header, 30 record, kolom, tipe, format desimal, origin, seed, ID unik/format, rentang, kategori, status, bagi nol, unit, batas efisiensi, skor [0,100], rekonstruksi baseline); statistik deskriptif & frekuensi; hubungan variabel ditandai karakteristik sintetis; outlier Tukey; 8 skenario WHAT-IF (bobot & target) tanpa mengubah baseline; `docs/validation_report.md` ditulis otomatis. Validator menolak fixture rusak dan file id duplikat (exit 1). Bukti di §16. Dikerjakan dengan Big Pickle (lihat §7). |
| 12 | `12_dokumentasi_demo_audit.md` | **SELESAI** | README, laporan teknis, panduan demo, pemetaan RPS, audit secret/biaya, demo web `web/` + salinan `docs/`, `TEST_PARITY.md` (7 vector, 91 baris identik), `make final` PASS. Repository public + GitHub Pages aktif setelah persetujuan eksplisit semua anggota; URL diuji tanpa login: https://muhammadidris2026-spec.github.io/SIPEB-K16/ . Bukti di §17. Dikerjakan dengan Big Pickle (lihat §7). |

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

### Tahap 03

| File | Aksi | Isi singkat |
|---|---|---|
| `tools/generate_data.cpp` | Dibuat | Generator C++17 (standard library): `std::mt19937` seed 42 dengan transformasi uniform/normal buatan sendiri agar reproducible lintas platform; kuota kondisi 10/9/6/5 diacak Fisher–Yates; jarak per kondisi; efisiensi = dasar kondisi + variasi normal; volume = jarak / efisiensi; validasi 30 record, id unik, rentang §7; menulis dataset dan fixture; mencetak ringkasan saja. |
| `data/dataset_synthetic.csv` | Dibuat oleh generator | Header `id_trip,jarak_km,volume_liter,kondisi,data_origin,seed` + 30 record VALID, `data_origin=SYNTHETIC`, `seed=42`. |
| `data/test_fixture_invalid.csv` | Dibuat oleh generator | 11 record uji terpisah (3 `DATA_INCOMPLETE`, 8 `INVALID`) dengan kolom `expected_status`. Bukan bagian 30 record. |
| `docs/data_dictionary.md` | Dibuat | Definisi kolom, satuan, rentang, distribusi, hubungan yang dibangun, kasus uji sengaja, seed, asumsi, keterbatasan. |
| `.gitignore` | Dibuat | Mengecualikan binary hasil compile (`generate_data`, `app`, `*.o`, dll.). |
| `AGENTS.md` | Diperbarui | Menambah §7 pengecualian model tahap 03. |
| `PROGRESS.md` | Diperbarui | Status tahap 03, §7 kendala, §8 bukti. |

### Tahap 04

| File | Aksi | Isi singkat |
|---|---|---|
| `src/candidate.h` | Dibuat | `enum class Status`, `struct Candidate` (data mentah, status, alasan, field skor untuk tahap 06–08). |
| `src/validasi.h/.cpp` | Dibuat | Aturan status §7: format id `TRIP-NNN`, nilai kosong → `DATA_INCOMPLETE` (disimpan NaN, bukan 0), angka tak terbaca / di luar (0,1000] km / (0,200] L / kondisi tak dikenal → `INVALID`. |
| `src/linked_list.h/.cpp` | Dibuat | `struct Node { Candidate data; Node* next; }` dan `DaftarTrip` dengan `head_`/`tail_`: tambah belakang (tolak duplikat), cari, ubah, hapus awal/tengah/akhir, jumlah, hitung ulang, kosongkan, tampil, ambil alih. Copy dilarang untuk mencegah double free. |
| `src/csv_loader.h/.cpp` | Dibuat | `muatCsv()`: header wajib, baris dengan jumlah kolom salah / id kosong / id duplikat ditolak utuh dengan nomor baris; baris lain dimuat dengan statusnya. |
| `tests/test_tahap04.cpp` | Dibuat | 82 uji: list kosong, satu node, banyak node, hapus semua posisi, duplikat, tidak ditemukan, ubah via pointer, validasi status, load 30 record, fixture, baris rusak, file tidak ada/kosong/header salah, ambil alih. |
| `Makefile` | Dibuat | Target `data`, `test04`, `memcheck`, `clean`; binary di `build/`. |
| `docs/linked_list_notes.md` | Dibuat | Pointer, alamat konseptual, traversal, CRUD, hapus tiga posisi, pencegahan error memori, kompleksitas. |
| `tools/generate_data.cpp`, `data/test_fixture_invalid.csv`, `docs/data_dictionary.md` | Diubah | Id fixture `FIX-xxx` → `TRIP-9xx` (agar format id sah dan status hanya ditentukan kasus uji), tambah kasus jarak `abc` dan id `TRIP-12`. **Dataset utama tidak berubah** (hash sama). |
| `.gitignore` | Diubah | Tambah `build/`. |

### Tahap 05

| File | Aksi | Isi singkat |
|---|---|---|
| `src/ranking.h/.cpp` | Dibuat | `lebihDulu()` (S ↓, M2 ↓, id ↑, toleransi `EPS_SKOR`), `urutkanRanking()` + `cariIndeksTerbaik()` (Selection Sort manual, tukar seluruh record, menghitung perbandingan), `bangunRanking()` (hanya VALID, bekerja pada salinan), `tampilkanRanking()`, `cariIdLinear()`, `cariKondisiLinear()`, pencatat `JejakPanggilan`. |
| `tests/test_tahap05.cpp` | Dibuat | 35 uji: kosong, satu elemen, urutan terbalik, sudah urut, seri S, seri S+M2, selisih < EPS, tukar seluruh field, contoh trace dokumen, ranking 30 record + non-VALID, 435 perbandingan, search id/kondisi ditemukan/tidak, jejak call stack LIFO. |
| `docs/algorithm_notes.md` | Dibuat | Lokasi kode, pseudocode, trace Selection Sort, kompleksitas, Linear Search, penjelasan call stack mesin vs pencatat jejak. |
| `Makefile` | Diubah | Tambah `src/ranking.cpp`, target `test05`, `memcheck` untuk tahap 04–05, target `larangan`. |

### Tahap 06

| File | Aksi | Isi singkat |
|---|---|---|
| `src/skor.h/.cpp` | Dibuat | `normalisasiBenefit()`, `normalisasiCost()`, `batasi0sampai100()`, `skorJarak()`, `hitungVeq()`, `skorKondisi()`, `himpunanVolume()` (stratum / fallback), `skorVolume()`, `agregasiM1()`, `hitungSemuaM1()`; bobot `constexpr` + `static_assert` total 100. |
| `src/candidate.h` | Diubah | Field skor awal NaN ("belum/tidak dihitung") agar record non-VALID tidak pernah tampak bernilai 0. |
| `tests/test_tahap06.cpp` | Dibuat | 42 uji: min/maks/tengah BENEFIT & COST, rentang nol, clamp, kategori + ejaan salah, jarak 50, v_eq, bobot, stratum/fallback/max==min, setara jarak, list kosong, non-VALID tetap NaN, dataset 30, contoh manual TRIP-006. |
| `docs/m1_method.md` | Dibuat | Rumus, bobot, aturan per indikator, contoh hitung TRIP-006, rentang v_eq per stratum, presisi, asumsi, keterbatasan. |
| `Makefile` | Diubah | Tambah `src/skor.cpp`, target `test06`, `memcheck` tahap 04–06. |

### Tahap 07

| File | Aksi | Isi singkat |
|---|---|---|
| `src/skor.h/.cpp` | Diubah | Tambah `TARGET_KM_PER_LITER` (12.0, `static_assert` > 0), bobot M2 `constexpr` + `static_assert` total 100, `hitungEfisiensi()`, `hitungKonsumsi100()`, `hitungDeviasi()` (NaN bila pembagi ≤ 0), `agregasiM2()`, `hitungSemuaM2()` (dua lintasan: rentang min–maks lalu normalisasi). |
| `tests/test_tahap07.cpp` | Dibuat | 36 uji: turunan, deviasi absolut, bagi nol, input NaN, nilai ekstrem sah, bobot, normalisasi min/tengah/maks, efisiensi di atas target, list kosong, max==min, non-VALID tetap NaN, target 0/negatif ditolak, dataset 30, contoh manual TRIP-006. |
| `docs/m2_method.md` | Dibuat | Rumus, satuan, turunan dari variabel sumber, normalisasi, penjagaan data, contoh hitung TRIP-006, catatan perilaku, asumsi, keterbatasan. |
| `Makefile` | Diubah | Target `test07`, `memcheck` tahap 04–07. |

### Tahap 08

| File | Aksi | Isi singkat |
|---|---|---|
| `src/skor_akhir.h/.cpp` | Dibuat | `hitungSkorAkhir(Candidate*)` (S = 0.50·M1 + 0.50·M2, bobot `constexpr` + `static_assert`), `resetSkor()`, `hitungStatus()`, `hitungSemuaSkor()` (reset → M1 → M2 → S), header skenario (seed, target, jumlah per status), tabel skor komponen, daftar record yang tidak masuk ranking beserta alasan. |
| `src/menu.h/.cpp` | Dibuat | Pembaca input per baris (`bacaPilihan`, `bacaTeksWajib`, `bacaAngkaAtauNA`, `bacaKondisi`, `bacaYaTidak`; semua berhenti saat EOF) dan kelas `Aplikasi` dengan 10 menu + keluar. Data berubah → skor ditandai basi; ranking menghitung ulang otomatis. |
| `src/main.cpp` | Dibuat | Program utama `build/sipeb [--jejak] [path.csv]`. |
| `tests/test_tahap08.cpp` | Dibuat | 55 uji: S per pointer, nullptr/INVALID/NaN ditolak, dataset 30 (TRIP-006 S = 67.1106850395), ranking terurut, seri TRIP-006/TRIP-030, reset skor, fixture non-VALID tetap NaN, pembaca input, e2e menu (CRUD, cari, input salah, EOF, list kosong, muat gagal/fixture). |
| `tests/input_tahap08_e2e.txt`, `tests/log_tahap08_e2e.txt` | Dibuat | Input skrip dan log keluaran aplikasi nyata (`make e2e08`). |
| `docs/integrasi_menu.md` | Dibuat | Formula skor akhir, alur hitung, tabel menu ↔ materi, validasi input, bukti, keterbatasan. |
| `Makefile` | Diubah | Tambah `src/skor_akhir.cpp`, `src/menu.cpp`; target `test08`, `app`, `run`, `e2e08`; `memcheck` tahap 04–08 + aplikasi e2e. |

### Tahap 09

| File | Aksi | Isi singkat |
|---|---|---|
| `src/riwayat.h/.cpp` | Dibuat | `StackAksi` (array 50, `push`/`pop`/`peek`/`isEmpty`/`isFull`/`size`/`kosongkan`/`tampil`), `struct Aksi` (jenis, id, data sebelum, posisi), `undoAksi()`. |
| `src/csv_loader.h/.cpp` | Diubah | `pecahCsvKetat()` (field berkutip, deteksi kutip tidak ditutup), `kutipCsv()`, `angkaCsv()` (teks terpendek yang round-trip persis), `simpanCsv()` transaksional, `muatTransaksional()`. |
| `src/linked_list.h/.cpp` | Diubah | Tambah `posisi()` dan `sisipkan(pos, data)` untuk undo hapus. |
| `src/candidate.h`, `src/validasi.cpp` | Diubah | Field `teks_jarak`/`teks_volume` (teks asli) agar nilai tak terbaca seperti `abc` tetap `INVALID` setelah simpan-muat. |
| `src/menu.h/.cpp` | Diubah | Menu 8 riwayat, 9 simpan (default `data/data_tersimpan.csv`, konfirmasi bila menimpa dataset asli), 10 muat transaksional, 11 undo; tambah/ubah/hapus dicatat ke stack; riwayat dikosongkan setelah muat. |
| `tests/test_tahap09.cpp` | Dibuat | 59 uji: stack LIFO/overflow/underflow, undo 3 jenis, sisipkan, escaping, round-trip dataset/fixture/id aneh, 7 kasus muat gagal, error tulis, e2e menu. |
| `tests/input_tahap09_e2e.txt`, `tests/log_tahap09_e2e.txt` | Dibuat | Input skrip dan log aplikasi nyata (`make e2e09`). |
| `tests/test_tahap08.cpp`, `tests/input_tahap08_e2e.txt` | Diubah | Disesuaikan karena menu 8/9 tidak lagi berupa pesan dan menu 9 kini meminta path (baris `9` dihapus dari input e2e tahap 08). Log tahap 08 yang sudah di-commit tidak diubah. |
| `docs/stack_filehandling.md` | Dibuat | Stack manual, undo, perbedaan stack data aplikasi vs call stack runtime, format simpan, aturan muat transaksional, tabel error, round-trip. |
| `docs/integrasi_menu.md` | Diubah | Tabel menu diperbarui (menu 8–11). |
| `Makefile` | Diubah | Tambah `src/riwayat.cpp`; target `test09`, `e2e09`; `memcheck` tahap 04–09 + e2e 08 dan 09. |

### Tahap 10

| File | Aksi | Isi singkat |
|---|---|---|
| `tests/test_tahap10.cpp` | Dibuat | 55 kasus ber-ID (TC-D, TC-V, TC-L, TC-S, TC-R, TC-K, TC-F, TC-M) dengan tujuan, prasyarat, input, expected, actual; menulis `docs/hasil_uji_tahap10.md`. |
| `docs/hasil_uji_tahap10.md` | Dibuat oleh program | Tabel test plan lengkap dengan kolom actual dan status dari run nyata. |
| `tests/log_tahap10.txt` | Dibuat oleh program | Log ringkas run tahap 10. |
| `docs/test_plan.md` | Dibuat | Cara menjalankan, daftar kasus, pemetaan ke tugas prompt, defect D-01, hal ambigu, status paritas web. |
| `src/validasi.cpp`, `src/validasi.h` | Diubah | Perbaikan D-01: `parseAngka()` hanya menerima format desimal. |
| `Makefile` | Diubah | Target `test10`, `test` (semua uji), `cleanbuild` (`-Werror`); `memcheck` tahap 04–10. |

### Tahap 11

| File | Aksi | Isi singkat |
|---|---|---|
| `tools/validator.cpp` | Dibuat | Validator struktur + semantik, statistik deskriptif (min, max, mean, median, SD, frekuensi), skor M1/M2/S, korelasi, cek normalisasi, outlier Tukey, unit, 8 skenario WHAT-IF dengan Spearman ρ; menulis laporan Markdown. |
| `docs/validation_report.md` | Dibuat oleh program | Hasil aktual, temuan, keterbatasan, rekomendasi. |
| `tests/log_tahap11.txt` | Dibuat oleh program | Log ringkas validator. |
| `Makefile` | Diubah | Target `validate`, `test11` (uji positif dan negatif validator); `cleanbuild` ikut membangun validator; `memcheck` ikut validator. |

### Tahap 12

| File | Aksi | Isi singkat |
|---|---|---|
| `README.md` | Ditulis ulang | Tujuan, akses demo untuk dosen, fitur, kebutuhan, build/run Codespaces, struktur folder, dataset, troubleshooting, catatan pengerjaan. |
| `docs/laporan_teknis.md` | Dibuat | Masalah, kebutuhan, IPO + flowchart, struktur data, formula, generator, enam materi, implementasi, uji, validasi, keterbatasan, kendala/solusi/alternatif. |
| `docs/panduan_demo.md` | Dibuat | Skenario demo ± 10 menit dengan input menu yang sudah dicoba. |
| `docs/pemetaan_rps.md` | Dibuat | Enam materi RPS → file, fungsi, bukti uji. |
| `web/index.html`, `web/style.css`, `web/app.js`, `web/sipeb_core.js`, `web/data.js` | Dibuat | Demo web statis; `sipeb_core.js` = port rumus C++17; `data.js` dibuat dari `data/*.csv`. |
| `docs/index.html`, `docs/style.css`, `docs/app.js`, `docs/sipeb_core.js`, `docs/data.js`, `docs/.nojekyll` | Dibuat oleh `make web` | Salinan demo untuk GitHub Pages (folder `/docs`). |
| `tools/parity.cpp`, `tools/parity.js` | Dibuat | 7 test vector paritas C++17 vs web. |
| `tools/buat_data_js.js`, `tools/audit.sh` | Dibuat | Pembuat `web/data.js`; audit secret, data pribadi, dependency/layanan eksternal. |
| `TEST_PARITY.md`, `WEB_DEMO_URL.txt`, `tests/log_parity.txt` | Dibuat | Dokumentasi dan hasil paritas; status URL. |
| `Makefile`, `.gitignore` | Diubah | Target `parity`, `web`, `audit`, `final`; abaikan `data/data_tersimpan.csv`. |

Tidak ada file `.cpp`, `.h`, `.js`, `.html`, `.css`, `.csv`, atau dataset yang dibuat/diubah pada tahap 01–02. Tidak ada commit atau push oleh AI; commit dan push dilakukan anggota kelompok.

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
6. **Publikasi tahap 12 selesai:** repository public dan GitHub Pages aktif setelah persetujuan eksplisit semua anggota. Diperlukan instruksi eksplisit dari pengguna untuk melanjutkan.
7. **Konsistensi tie-break:** `05_sort_search_callstack.md` menyebut tie-break `M1` menurun "kecuali spesifikasi resmi proyek menyatakan aturan berbeda"; `PROJECT_SPEC.md` FR-11 dan `docs/design.md` §8 memakai `M2` menurun. **Diputuskan di tahap 05:** dipakai `M2` menurun, karena prompt 05 sendiri mengizinkan aturan dari spesifikasi proyek dan FR-11 serta `docs/design.md` §8 sudah menetapkan M2. Alasan dicatat di `docs/algorithm_notes.md` §2.1.
8. **Menu riwayat (8) dan simpan (9)** sudah ada di menu tahap 08 tetapi baru menampilkan pesan "belum tersedia"; stack LIFO manual dan simpan CSV transaksional dikerjakan di tahap 09. **Selesai di tahap 09.**

## 6. Langkah berikutnya

Hentikan pekerjaan di tahap 01. Lanjutkan hanya jika pengguna secara eksplisit meminta tahap 02 dan akses Big Pickle gratis masih tersedia. Sebelum simulasi, minta persetujuan atas asumsi di `PROJECT_SPEC.md` §6.

## 7. Kendala, solusi, dan alternatif

| Tanggal | Kendala | Tindakan / solusi | Hasil |
|---|---|---|---|
| 2026-12-16 | Saat memulai tahap 03, Big Pickle (OpenCode 2.5.1, akun `muhammadidris2026-spec`) membalas `Error: Free usage limit reached.` | FULL STOP sesuai `00_README.md`; tidak retry berulang. | Tidak ada file berubah. |
| 2026-12-16 | Mengikuti saran di grup kelas (ganti akun bila limit), dicoba Codespace dari akun anggota kedua (`Midore76`) dengan OpenCode 1.19.6. | Satu kali percobaan tahap 03. Log OpenCode berisi `Free usage limit reached`; proses dihentikan karena OpenCode 1.x mencoba ulang otomatis. | Limit ikut berlaku. Tidak ada file berubah. |
| 2026-12-16 | Mencoba model gratis lain di OpenCode (`opencode/deepseek-v4.1-flash-free`). | Satu kali percobaan. | `Free usage limit reached` (limit berlaku untuk semua model gratis OpenCode). |
| 2026-12-16 | Batas waktu pengumpulan Kamis 17-12-2026 pukul 24.00; reset limit tidak diumumkan (perkiraan 5–8 jam per siklus), tidak cukup untuk tahap 03–12. | Memakai izin dosen di grup kelas tanggal 2026-12-14: "Jika kendala tersebut tidak bisa diatasi, daripada stuck hanya fokus itu saja, gunakan akun lain saja juga boleh." | Tahap 03 dikerjakan dengan akun github lain. Tidak ada biaya, billing, kartu, atau API key yang ditambahkan ke repository. |

Pembagian peran tahap 03: Bick Pickle menjalankan compile dan validasi di Codespace. Anggota kelompok memeriksa hasil dan menjalankan sendiri `git add`, `git commit`, dan `git push` dengan akun GitHub masing-masing. Semua aturan lain di `00_README.md` dan `AGENTS.md` tetap berlaku.

## 8. Bukti tahap 03 (dijalankan di Codespace `fantastic spork`)

| Perintah | Hasil aktual |
|---|---|
| `g++ -std=c++17 -Wall -Wextra -pedantic tools/generate_data.cpp -o generate_data` | **PASS** — exit 0, tanpa warning. |
| `./generate_data` | **PASS** — exit 0; `Validasi: PASS (30 record, id unik, rentang dan kategori sah)`; jarak 11.50–178.90 km; volume 1.17–14.47 L; km/L 5.49–16.27 (rata-rata 11.52); kondisi Lancar=10, sedang=9, padat=6, berat=5. |
| `wc -l data/dataset_synthetic.csv` | **PASS** — 31 baris (1 header + 30 data). |
| `sha256sum data/dataset_synthetic.csv` (dua kali menjalankan generator) | **PASS** — sama: `2340722f71ffe42e899d42820b8448034d60c43188f77fc924f4088e7e2b3549`. Hash yang sama juga diperoleh saat diuji di lingkungan lain dengan g++ 13.3. |
| `sha256sum data/test_fixture_invalid.csv` | `e7ff539fd7ade329a495150f859d95023ead2273b1e9b073181f0d665be11e4c` |
| `./generate_data 7 <file lain>` | **PASS** — seed berbeda menghasilkan isi berbeda. |
| Cek id unik, rentang, kategori | **PASS** — divalidasi di dalam generator sebelum file ditulis; 0 id duplikat. |
| `git status --short` | Hanya file baru tahap 03; binary `generate_data` tidak muncul (tercakup `.gitignore`). |

Seluruh data tidak dicetak ke terminal. Pengujian parsing dataset oleh program utama: `NOT RUN` (tahap 04).

## 9. Bukti tahap 04 (dijalankan di Codespace `fantastic spork`)

| Perintah | Hasil aktual |
|---|---|
| `rm -rf build && make test04` | **PASS** — compile `-std=c++17 -Wall -Wextra -pedantic` tanpa warning; `Ringkasan: 82 PASS, 0 FAIL`. |
| `make memcheck` (`-fsanitize=address,undefined`, `detect_leaks=1`) | **PASS** — 82 PASS, 0 FAIL; tidak ada laporan AddressSanitizer, LeakSanitizer, atau UBSan; exit 0. |
| `make data` lalu `sha256sum data/*.csv` | Dataset utama tetap `2340722f71ffe42e899d42820b8448034d60c43188f77fc924f4088e7e2b3549`; fixture baru `6c8ba0871041a10cb56972b58640fa4fd2286d41f3192438f7f2669ec3134c5c`. |

Cakupan uji yang diminta prompt 04:

| Kasus | Hasil |
|---|---|
| List kosong (cari/ubah/hapus/tampil/kosongkan) | PASS |
| Satu node (head == tail, hapus → kosong) | PASS |
| Banyak node, hapus awal/tengah/akhir/semua, `tail_` diperbarui | PASS |
| Id duplikat ditolak, data lama tidak tertimpa | PASS |
| Id tidak ditemukan (cari/ubah/hapus) | PASS |
| Ubah lewat pointer: alamat node sama, nilai baru tersimpan | PASS |
| Load 30 record: 30 VALID, urutan file dipertahankan | PASS |
| Fixture: 13 record, status sesuai `expected_status` (3 DATA_INCOMPLETE, 9 INVALID, TRIP-001 VALID bila sendirian) | PASS |
| Baris rusak (kolom kurang/lebih, id kosong, duplikat) ditolak utuh dengan nomor baris | PASS |
| File tidak ada / kosong / header salah → gagal, list kosong | PASS |

Catatan: uji memakai folder `build/` untuk berkas sementara; jalankan lewat `make test04` dari root repo. Program menu utama: `NOT RUN` (tahap 08).

## 10. Bukti tahap 05 (dijalankan di Codespace `fantastic spork`)

| Perintah | Hasil aktual |
|---|---|
| `rm -rf build && make test05` | **PASS** — compile tanpa warning; `Ringkasan: 35 PASS, 0 FAIL`. |
| `make test04` (regresi) | **PASS** — 82 PASS, 0 FAIL. |
| `make memcheck` | **PASS** — tahap 04: 82 PASS, tahap 05: 35 PASS; tidak ada laporan ASan/LeakSanitizer/UBSan. |
| `make larangan` | **PASS** — tidak ada `std::sort`/`std::find`/`std::list`/`std::stack` di `src/` (baris komentar diabaikan; pemakaian nyata terbukti tertangkap saat diuji). |

| Kasus yang diminta prompt 05 | Hasil |
|---|---|
| Data kosong | PASS (0 perbandingan; ranking kosong dengan pesan) |
| Satu elemen | PASS |
| Urutan terbalik | PASS (10 perbandingan untuk n = 5) |
| Skor seri | PASS (S seri → M2 ↓; S+M2 seri → id ↑; TRIP-006 di atas TRIP-030) |
| Target ditemukan / tidak ditemukan | PASS (awal/tengah/akhir/tidak ada/id kosong; kondisi 10/9/6/5, kondisi tak dikenal → kosong) |
| Call stack | PASS (jejak masuk/keluar LIFO: tampilkanRanking → bangunRanking → urutkanRanking → cariIndeksTerbaik) |

Skor M1/M2/S pada uji tahap 05 diisi manual. Perhitungan skor sebenarnya: `NOT RUN` (tahap 06–08).

## 11. Bukti tahap 06 (dijalankan di Codespace `fantastic spork`)

| Perintah | Hasil aktual |
|---|---|
| `rm -rf build && make test06` | **PASS** — compile tanpa warning; `Ringkasan: 42 PASS, 0 FAIL`. |
| `make test04`, `make test05` (regresi) | **PASS** — 82 PASS dan 35 PASS. |
| `make memcheck` | **PASS** — tahap 04/05/06: 82/35/42 PASS; tidak ada laporan ASan/LeakSanitizer/UBSan. |
| `make larangan` | **PASS** |

| Kasus yang diminta prompt 06 | Hasil |
|---|---|
| Nilai minimum / maksimum / tengah | PASS (BENEFIT 0/100/50, COST 100/0/25) |
| Batas kategori | PASS (4 kategori; `macet`, `lancar`, kosong → tidak diberi angka) |
| Data kosong | PASS (list kosong; record NA tetap NaN, tidak 0) |
| Rentang nol (max == min) | PASS (skor 50, tanpa pembagian nol, dicatat) |
| Contoh hitung manual | PASS (TRIP-006: v_eq 8.4552845528, volume 62.4932830277, M1 58.7479849083; dihitung terpisah lalu dicocokkan) |
| Total bobot M1 = 100% | PASS (`static_assert` + uji) |

M2 dan skor akhir S: `NOT RUN` (tahap 07–08).

## 12. Bukti tahap 07 (dijalankan di Codespace `fantastic spork`)

| Perintah | Hasil aktual |
|---|---|
| `rm -rf build && make test07` | **PASS** — compile tanpa warning; `Ringkasan: 36 PASS, 0 FAIL`. |
| `make test04`, `test05`, `test06` (regresi) | **PASS** — 82, 35, 42 PASS. |
| `make memcheck` | **PASS** — tahap 04–07 semua PASS; tidak ada laporan ASan/LeakSanitizer/UBSan. |
| `make larangan` | **PASS** |

| Kasus yang diminta prompt 07 | Hasil |
|---|---|
| Turunan dari variabel sumber yang tepat | PASS (e = jarak/volume, k = 100·volume/jarak, d = 100·\|e − 12\|/12) |
| Batas (min/tengah/maks) | PASS (BENEFIT 0/50/100, COST 0/60/100 pada data kecil) |
| Kasus max == min | PASS (skor 50 + 3 catatan) |
| Nilai ekstrem yang sah | PASS (1000 km / 0.01 L tetap terhitung) |
| Pembagian nol | PASS (volume 0, jarak 0, target 0 → NaN, tidak crash) |
| Indikator wajib kosong / tidak valid | PASS (tidak dihitung, tetap NaN) |
| Contoh manual | PASS (TRIP-006: efisiensi 58.7735069731, konsumsi 80.8591282375, deviasi 98.1016554324, M2 75.4733851707; dihitung terpisah lalu dicocokkan) |
| Total bobot M2 = 100% | PASS (`static_assert` + uji) |

Skor akhir S dan menu utama: `NOT RUN` (tahap 08).

## 13. Bukti tahap 08 (dijalankan di Codespace `fantastic spork`)

| Perintah | Hasil aktual |
|---|---|
| `rm -rf build && make build/test_tahap04 … build/test_tahap08 build/sipeb` | **PASS** — compile tanpa warning/error. |
| `make test08` | **PASS** — `Ringkasan: 55 PASS, 0 FAIL`. |
| `make test04`, `test05`, `test06`, `test07` (regresi) | **PASS** — 82, 35, 42, 36 PASS. |
| `make e2e08` | **PASS** — aplikasi berjalan sampai menu 0 tanpa crash; log 334 baris di `tests/log_tahap08_e2e.txt`. |
| `make memcheck` | **PASS** — tahap 04–08 dan aplikasi e2e di bawah ASan/UBSan; tidak ada laporan error/leak. |
| `make larangan` | **PASS** |

| Kasus yang diminta prompt 08 | Hasil |
|---|---|
| Skor akhir sesuai formula K16 | PASS (S = 0.50·M1 + 0.50·M2; TRIP-006 S = 67.1106850395, dihitung terpisah lalu dicocokkan) |
| Hanya VALID diberi S dan masuk ranking | PASS (fixture: 1 dari 13 record; non-VALID tetap NaN, bukan 0) |
| Tampil skor komponen, skor akhir, urutan, alasan dikecualikan | PASS (menu 5 dan 6) |
| Menu tambah/tampil/ubah/hapus/hitung/ranking/cari/muat/keluar | PASS |
| Menu riwayat/simpan | Tersedia sebagai pesan; fungsi `NOT RUN` (tahap 09) |
| Input nonangka, di luar menu, string kosong | PASS (ditolak dan diminta ulang) |
| EOF di menu utama dan di tengah sub-menu | PASS (keluar rapi, tanpa infinite loop) |
| List kosong | PASS (pesan jelas di semua menu) |
| End-to-end 30 record | PASS (hitung 30 VALID; ranking 1 = TRIP-005 S 80.96, terakhir = TRIP-023 S 15.00; tambah 3, ubah 1, hapus 1) |

## 14. Bukti tahap 09 (dijalankan di Codespace `fantastic spork`)

| Perintah | Hasil aktual |
|---|---|
| `rm -rf build && make build/test_tahap04 … build/test_tahap09 build/sipeb` | **PASS** — compile tanpa warning/error. |
| `make test09` | **PASS** — `Ringkasan: 59 PASS, 0 FAIL`. |
| `make test04` … `test08` (regresi) | **PASS** — 82, 35, 42, 36, 55 PASS. |
| `make e2e09` | **PASS** — aplikasi berjalan sampai menu 0; log 164 baris di `tests/log_tahap09_e2e.txt`. |
| `make memcheck` | **PASS** — tahap 04–09 + aplikasi e2e 08 dan 09 di bawah ASan/UBSan; tidak ada laporan error/leak. |
| `make larangan` | **PASS** — tidak ada `std::stack` dan larangan lain di `src/`. |

| Kasus yang diminta prompt 09 | Hasil |
|---|---|
| Stack manual push/pop/peek/isEmpty + overflow | PASS (kapasitas 50; push ke-51 ditolak, isi utuh; pop kosong ditolak) |
| Riwayat/undo dengan LIFO nyata | PASS (TAMBAH → UBAH → HAPUS di-undo dengan urutan HAPUS → UBAH → TAMBAH; hapus kembali ke posisi semula) |
| Save/load CSV dengan escaping konsisten | PASS (koma dan kutip dalam field; header tetap; angka round-trip persis) |
| Load transactional | PASS (struktur sementara; data aktif diganti hanya bila seluruh file sah) |
| File tidak ditemukan, kosong, rusak, field kurang, ID duplikat | PASS (7 kasus; data aktif 30 record tidak berubah; nomor baris dilaporkan) |
| Error tulis | PASS (folder tidak ada → error, file lama tetap; `.tmp` tidak tertinggal) |
| Round-trip save/load | PASS (dataset 30, fixture 13, record khusus; simpan ulang = file identik) |
| Penjelasan stack data vs call stack | `docs/stack_filehandling.md` §3 |

## 15. Bukti tahap 10 (dijalankan di Codespace `fantastic spork`)

| Perintah | Hasil aktual |
|---|---|
| `make cleanbuild` | **PASS** — `rm -rf build` lalu compile semua uji, aplikasi, dan generator dengan `-std=c++17 -Wall -Wextra -pedantic -Werror`; 0 warning. |
| `make test` | **PASS** — tahap 04: 82, 05: 35, 06: 42, 07: 36, 08: 55, 09: 59, 10: 55 PASS; 0 FAIL. |
| `make memcheck` | **PASS** — tahap 04–10 + aplikasi e2e 08/09 di bawah ASan/UBSan; tidak ada laporan error/leak. |
| `make larangan` | **PASS** |
| `sha256sum data/dataset_synthetic.csv` | Tetap `2340722f71ffe42e…` (dataset tidak berubah). |

| Kasus yang diminta prompt 10 | Hasil |
|---|---|
| Test plan ber-ID dengan actual | PASS — `docs/hasil_uji_tahap10.md`, 55 baris |
| 30 record, ID unik, rentang, kategori, relasi | PASS — TC-D01–D08 (rata-rata km/L Lancar > sedang > padat > berat; korelasi jarak–volume > 0.8) |
| Batas, invalid, incomplete | PASS — TC-V01–V19 |
| Kosong, duplikat, tidak ditemukan, tie | PASS — TC-L01, L02, L05, R02, R03, R06, R07, F02, F03 |
| Formula akhir | PASS — TC-S01–S07 |
| Defect | D-01 ditemukan (TC-V13/V14 FAIL pada run pertama), diperbaiki, lalu PASS |
| Paritas web | `NOT RUN` — `web/` belum dibuat |

## 16. Bukti tahap 11 (dijalankan di Codespace `fantastic spork`)

| Perintah | Hasil aktual |
|---|---|
| `make cleanbuild` | **PASS** — termasuk `build/validator`, `-Werror`, 0 warning. |
| `make validate` | **PASS** — `Ringkasan validasi: 17 PASS, 0 FAIL`; laporan `docs/validation_report.md` ditulis. |
| `make test11` | **PASS** — dataset utama diterima (exit 0); fixture rusak dan file id duplikat ditolak (exit 1). |
| `make test` | **PASS** — tahap 04–10 tetap 0 FAIL. |
| `make memcheck` | **PASS** — termasuk validator pada dataset dan fixture; tidak ada laporan ASan/UBSan. |
| `make larangan` | **PASS** |

| Kasus yang diminta prompt 11 | Hasil |
|---|---|
| Validator 30 record, ID unik, header, tipe, rentang, kategori, status, konsistensi turunan | PASS — 17 cek |
| Statistik deskriptif & ringkasan skor | `docs/validation_report.md` §3 (S: min 15.00, max 80.96, mean 60.87, median 66.75) |
| Hubungan variabel ditandai sintetis | §4 (jarak–volume r 0.968; km/L Lancar 14.19 > sedang 11.99 > padat 9.32 > berat 7.99) |
| Normalisasi, max=min, bagi nol, outlier, unit | §5 (semua skor dalam [0,100]; tidak ada max=min; 0 bagi nol; outlier volume TRIP-001; unit konsisten 30/30) |
| Sensitivitas WHAT-IF terpisah | §6 (8 skenario, ρ 0.829–0.987; paling peka: M2 deviasi dominan) |
| Tidak ada klaim empiris | Dinyatakan di kepala laporan dan §8 |

## 17. Bukti tahap 12 (dijalankan di Codespace `fantastic spork`)

| Perintah | Hasil aktual |
|---|---|
| `make web` | **PASS** — `web/data.js` dibuat dari CSV; 5 file demo disalin ke `docs/` dan identik (`cmp`). |
| `make final` | **PASS** — cleanbuild `-Werror` 0 warning; uji 04–10 0 FAIL; validator data benar diterima dan data rusak ditolak; paritas identik; larangan PASS; audit PASS. |
| `make parity` | **PASS** — C++17 91 baris, web JS 91 baris, identik. |
| `make audit` | **PASS** — tidak ada token GitHub, kunci cloud/AI, private key, penugasan password/secret, email pribadi, file kredensial; demo web tanpa CDN/API eksternal; tanpa package.json/Dockerfile. |
| `git remote -v` | `origin https://github.com/muhammadidris2026-spec/SIPEB-K16` |

| Gerbang publikasi | Status |
|---|---|
| Autentikasi Git | Push tahap 01–11 berhasil dari Codespace dengan akun pemilik (`muhammadidris2026-spec`). Tidak ada token yang diminta atau disimpan. |
| Persetujuan eksplisit publikasi (semua anggota) | **Ada** — kalimat persetujuan Prompt 12 ditulis oleh Idris (chat), bilqiss, dan fannn (grup WhatsApp), 17-12-2026. |
| Repository public | Ya — diubah oleh pemilik repo lewat Settings → General. |
| GitHub Pages | Aktif — `main` `/docs`; workflow `pages-build-deployment` #1 sukses. |
| `WEB_DEMO_URL.txt` | https://muhammadidris2026-spec.github.io/SIPEB-K16/ |
| Uji UI demo | PASS pada Chromium headless terhadap file lokal (lihat `TEST_PARITY.md`); uji URL publik tanpa login: **PASS** (muat data, ranking, cari, tambah, tolak input salah, undo, fixture; hanya memuat 4 file dari domain Pages). |
