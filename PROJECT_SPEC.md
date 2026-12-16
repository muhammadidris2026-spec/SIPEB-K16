# PROJECT_SPEC — K16 Pemantauan Efisiensi Bahan Bakar

**Tahap:** 01 — Analisis kebutuhan dan spesifikasi  
**Status dokumen:** Rancangan simulasi UAS. Bukan kebijakan resmi, standar keselamatan, diagnosis, rekomendasi klinis/agronomi, atau bukti empiris.  
**Bahasa implementasi yang direncanakan:** C++17 (`g++`), aplikasi console/menu teks. Tahap ini **hanya dokumentasi**, belum ada kode aplikasi.

## 0. Sumber spesifikasi dan keterbatasan dokumen

| Item | Keterangan |
|---|---|
| Sumber utama tema/kode kelompok | `00_README.md` (K16 — Pemantauan Efisiensi Bahan Bakar), `README.md`, dan bagian **“Spesifikasi kasus K16”** pada `01_analisis_spesifikasi.md` (file prompt yang digunakan untuk tahap ini). |
| Workbook data dictionary | **TIDAK tersedia di repository.** Tidak ditemukan file `.xlsx`, `.xls`, `.csv`, atau data dictionary lain dalam daftar file yang ter-`git track`. |
| Dokumen pembagian kelompok | **TIDAK tersedia di repository.** Kode kelompok dan tema hanya dicocokkan dari tiga file di atas, bukan dari dokumen pembagian resmi. |
| Konsekuensi | Seluruh definisi indikator, bobot, rubrik, dan catatan khusus diambil **apa adanya** dari spesifikasi K16 di `01_analisis_spesifikasi.md`. Semua nilai yang tidak didefinisikan di sana (terutama rumus DESCRIPTIVE, rumus COST_CONDITIONAL, dan target km/liter) dinyatakan sebagai **asumsi simulasi eksplisit** di §6 dan harus disetujui sebelum simulasi dijalankan. |
| Verifikasi yang dilakukan | `git ls-files`, daftar isi direktori, dan pencarian pola `**/*.{xlsx,xls,csv,pdf,docx,md,txt}`. Hasil: hanya file prompt Markdown dan `README.md` yang ada; tidak ada workbook/pembagian kelompok. |

## 1. Permasalahan

Efisiensi bahan bakar tidak dapat dinilai hanya dari liter yang dipakai atau jarak yang ditempuh. Volume kecil pada jarak pendek belum tentu lebih efisien; kondisi perjalanan juga mengubah makna angka. Diperlukan aplikasi console yang:

1. membangun dataset sintetis yang dapat direproduksi (tepat 30 record, seed 42);
2. memisahkan record yang dapat dihitung dari record kosong/tidak valid;
3. menghitung skor M1 dan M2 menurut bobot yang ditetapkan tanpa mengubah bobot;
4. menghasilkan ranking yang jujur, dengan penanganan pembagian nol dan nilai `max == min`;
5. mengintegrasikan enam materi praktik secara bermakna, bukan sekadar disebut.

## 2. Tujuan

- Menghasilkan spesifikasi yang cukup jelas untuk implementasi C++17 tahap berikutnya tanpa perlu menebak bobot atau arah skor.
- Menjamin setiap angka yang tampil dapat ditelusuri ke rumus, satuan, dan status recordnya.
- Menyediakan pemetaan nyata keenam materi RPS ke fungsi aplikasi.
- Mencatat asumsi simulasi secara terbuka agar dapat disetujui atau dikoreksi dosen/kelompok.

## 3. Aktor

| Aktor | Peran |
|---|---|
| Operator / mahasiswa penguji | Menjalankan menu console, membangkitkan dataset sintetis, melihat data, mencari record, mengubah/hapus record, melihat skor dan ranking. |
| Pengembang / pemelihara | Mengimplementasikan dan menguji fungsi sesuai spesifikasi ini. |
| Dosen / reviewer | Memeriksa source C++17, bukti pengujian, konsistensi bobot, dan kejujuran status hasil. |

Tidak ada aktor pengguna nyata dengan data pribadi. Seluruh record adalah fiktif/sintetis.

## 4. Ruang lingkup

**Termasuk:**

- Dataset sintetis tepat 30 record, seluruhnya fiktif, random seed default `42`; seed + algoritma sama → dataset sama.
- Enam indikator (M1: 3 indikator; M2: 3 indikator) dengan bobot tetap.
- Validasi status `VALID`, `DATA_INCOMPLETE`, `INVALID`.
- Normalisasi min–maks **di antara 30 record dalam satu dataset dan satu skenario**.
- Agregasi `M1`, `M2`, dan skor akhir `S = 0.50M1 + 0.50M2`.
- Ranking hanya untuk record `VALID`, ditampilkan dengan 2 desimal.
- Sorting manual, searching manual, pointer, linked list manual, stack LIFO manual, call stack bertingkat.
- Dokumentasi, `AGENTS.md`, `PROGRESS.md`, dan bukti pengujian pada tahap yang ditentukan.

**Tidak termasuk (non-fitur):**

- Pengukuran bahan bakar riil, telemetri, sensor, GPS, atau pencatatan kendaraan/warga/pelanggan nyata.
- Login, akun pengguna, penyimpanan data pribadi, atau kredensial.
- Rekomendasi klinis/agronomi, standar keselamatan, atau klaim empiris.
- Perbandingan skor mentah lintas kelompok seolah-olah skala identik.
- Demo web, GitHub Pages, commit/push, dan publikasi (di luar tahap 01; tunduk pada izin eksplisit).
- Penggunaan `std::sort`, `std::find`, `std::list`, atau `std::stack` sebagai pengganti implementasi manual.
- Python sebagai implementasi utama, generator utama, atau validator utama.
- Layanan/hosting/database/API berbayar, kartu kredit, billing, atau model AI selain Big Pickle melalui OpenCode.

## 5. Definisi indikator (disalin dari spesifikasi K16 — bobot tidak diubah)

**Formula skor akhir:** `S = 0.50M1 + 0.50M2`

| Modul | Indikator | Bobot | Satuan | Arah | Rubrik/metode |
|---|---|---:|---|---|---|
| M1 | Jarak tempuh | 50% | km | DESCRIPTIVE | Jarak sebagai konteks; jarak lebih besar tidak otomatis lebih efisien |
| M1 | Volume bahan bakar | 30% | liter | COST_CONDITIONAL | Volume lebih rendah hanya mendapat skor lebih tinggi jika jarak/kondisi sebanding |
| M1 | Kondisi perjalanan | 20% | kategori | CATEGORY | Lancar=100; sedang=75; padat=50; berat=25 sebagai skor kemudahan kondisi |
| M2 | Efisiensi km per liter | 40% | km/liter | BENEFIT | Jarak/volume; lebih tinggi lebih efisien |
| M2 | Konsumsi per 100 km | 40% | liter/100 km | COST | Volume/jarak×100; lebih rendah lebih efisien |
| M2 | Deviasi dari target efisiensi | 20% | % | COST | Selisih absolut efisiensi aktual terhadap target simulasi; deviasi lebih kecil mendapat skor lebih tinggi |

**Catatan domain khusus (dari sumber):** Jangan membandingkan liter tanpa menyetarakan jarak/kondisi. Target km/liter adalah asumsi simulasi per skenario dan harus ditulis eksplisit. Hindari pembagian dengan nol.

**Agregasi:** untuk setiap modul, `M = Σ((bobot indikator/100) × skor indikator 0–100)`. Jumlah bobot indikator per modul harus tepat 100% (M1 = 50+30+20 = 100; M2 = 40+40+20 = 100). Formula akhir kelompok diterapkan setelah modul valid.

**Aturan konversi skor numerik (dari sumber):**

- BENEFIT: `score = 100 * (x - min) / (max - min)`.
- COST: `score = 100 * (max - x) / (max - min)`.
- URGENCY: perlakukan seperti BENEFIT untuk tingkat urgensi (nilai lebih besar = prioritas lebih tinggi). *Tidak dipakai pada kasus K16.*
- Jika `max == min`, tetapkan skor 50 untuk seluruh record indikator tersebut dan jelaskan alasannya di keluaran/laporan.
- Ordinal urgency level 0–4: 0, 25, 50, 75, 100. Ordinal cost level 0–4: 100, 75, 50, 25, 0. *Tidak dipakai pada kasus K16.*
- Normalisasi min–maks dilakukan di antara 30 record dalam satu dataset dan satu skenario yang sama. Jangan bandingkan skor lintas kelompok seolah-olah skala mentahnya identik.
- Kategori gunakan rubrik eksplisit per kelompok. Kategori yang belum didefinisikan harus dilaporkan sebagai asumsi yang disetujui sebelum simulasi, bukan diberi angka diam-diam.

**Presisi:** simpan nilai internal dengan presisi penuh; tampilkan skor 2 desimal; jangan membulatkan skor indikator sebelum agregasi.

## 6. Asumsi simulasi eksplisit (wajib disetujui sebelum simulasi)

Karena workbook data dictionary tidak tersedia dan sumber prompt tidak meresmikan tiga nilai berikut, K16 menetapkan asumsi kerja ini. Asumsi boleh diubah pada tahap berikutnya **hanya dengan catatan persetujuan**, dan bobot di §5 tidak boleh diubah.

### 6.1 Jarak tempuh — DESCRIPTIVE (M1, 50%)

- Rumus: `skor_jarak(i) = 50.0` untuk setiap record `VALID`.
- Jarak **tidak** dinormalisasi min–maks dan **tidak** diberi skor BENEFIT; jarak lebih besar tidak menaikkan skor.
- Alasan: DESCRIPTIVE hanya berperan sebagai konteks; sumber tidak memberi rumus numerik, sehingga dipakai nilai netral tengah 50, konsisten dengan konvensi `max == min → 50`. Nilai ini diperlakukan konstan agar bobot 50% tetap utuh tanpa mendiskriminasi jarak.
- Konsekuensi yang disadari: setiap M1 memperoleh kontribusi tetap `0.50 × 50 = 25.00` poin. Karena konstan untuk semua recordVALID, indikator ini tidak mengubah urutan ranking, tetapi menaikkan nilai absolut M1 dan S. Jarak tetap ditampilkan pada keluaran sebagai konteks.
- Record dengan jarak kosong/`NA`/di luar batas §7 **tidak** diberi skor 0; statusnya `DATA_INCOMPLETE` atau `INVALID`.

### 6.2 Volume bahan bakar — COST_CONDITIONAL (M1, 30%)

Volume mentah tidak dibandingkan langsung. Asumsi penyetaraan:

1. `v_eq(i) = 100 × volume_liter(i) / jarak_km(i)` → liter per 100 km (satuan yang sama dengan indikator M2 nomor 2, dipakai hanya sebagai **proksi penyetaraan jarak**).
2. `G(i)` = kategori kondisi record (`Lancar`/`sedang`/`padat`/`berat`).
3. `V` = kumpulan `v_eq` dari record `VALID` dalam stratum kondisi `G(i)` jika jumlahnya `≥ 2`; jika tidak, `V` = kumpulan `v_eq` dari semua record `VALID` dalam satu skenario.
4. Jika `max(V) > min(V)`: `skor_volume(i) = 100 × (max(V) − v_eq(i)) / (max(V) − min(V))`.
5. Jika `max(V) == min(V)`: `skor_volume(i) = 50` untuk seluruh anggota `V`, dan alasan dicatat.
6. Hasil dibatasi ke rentang `[0, 100]` (clamp) untuk menjaga definisi skor indikator.

Alasan: `v_eq` menyetarakan jarak; stratum kondisi memenuhi syarat “jika jarak/kondisi sebanding”. Kondisi **tidak** diberi tambahan bobot di sini karena sudah memiliki indikator 20% tersendiri.

Risiko yang dicatat: `v_eq` berasal dari input yang sama dengan indikator “Konsumsi per 100 km” di M2. Ini bukan penggandaan bobot, tetapi keduanya berkorelasi tinggi; hal ini harus ditunjukkan dalam laporan sensitivitas dan tidak boleh dianggap sebagai bukti empiris.

### 6.3 Target efisiensi untuk indikator deviasi M2 (20%)

- Target simulasi default: **`TARGET_KM_PER_LITER = 12.0 km/liter`**, berlaku untuk skenario utama K16. Ini adalah asumsi simulasi, **bukan** standar kendaraan atau angka resmi.
- Efisiensi aktual: `e(i) = jarak_km(i) / volume_liter(i)` (km/liter; volume > 0 dijamin oleh validasi).
- Karena satuan indikator adalah `%`, deviasi diartikan sebagai selisih absolut relatif terhadap target:
  `d(i) = 100 × |e(i) − 12.0| / 12.0` (%).
- Skor: `skor_deviasi(i) = 100 × (max(d) − d(i)) / (max(d) − min(d))` di antara record `VALID` satu skenario; jika `max(d) == min(d)`, skor = 50 dan alasan dicatat.
- Target boleh berbeda per skenario, tetapi harus ditulis eksplisit di dokumen ini **dan** di header keluaran sebelum simulasi dijalankan. Target tidak boleh nol dan tidak boleh disembunyikan di kode.

## 7. Status record dan batas simulasi

Setiap record memiliki salah satu status berikut. Hanya `VALID` yang dihitung dan diranking.

| Status | Definisi operasional | Perlakuan |
|---|---|---|
| `VALID` | `id_trip` unik dengan format `TRIP-001`…`TRIP-030`; `jarak_km`, `volume_liter`, dan `kondisi` hadir; `0 < jarak_km ≤ 1000`; `0 < volume_liter ≤ 200`; `kondisi` persis salah satu dari `Lancar`, `sedang`, `padat`, `berat`; tidak ada nilai `NaN`/infinite. | Diikutsertakan dalam normalisasi, agregasi, dan ranking. |
| `DATA_INCOMPLETE` | Ada field wajib yang kosong, berisi penanda `NA`/`DATA_INCOMPLETE`, atau tidak terbaca; bukan diketahui nilainya. | **Tidak** diberi skor 0; dikecualikan dari perhitungan dan ranking; dicantumkan dalam laporan jumlah record. |
| `INVALID` | Nilai hadir tetapi di luar batas simulasi di atas, `id_trip` duplikat, `kondisi` tidak dikenal, atau nilai numerik tidak hingga. | Ditolak dari perhitungan dan ranking; dicantumkan dalam laporan dengan alasan. |

Batas angka `1000 km` dan `200 liter` di atas adalah **batas simulasi eksplisit** untuk menolak nilai di luar rentang, bukan standar dunia nyata; batas ini mengikuti aturan “nilai di luar rentang = `INVALID`”. Pembagian dengan nol dicegah oleh batas `volume_liter > 0` dan `jarak_km > 0` sebelum rumus apa pun dihitung. Jika seluruh record tidak `VALID`, ranking dinyatakan kosong dan program tidak boleh melakukan pembagian.

## 8. Kebutuhan fungsional

| ID | Kebutuhan |
|---|---|
| FR-01 | Membangkitkan tepat 30 record sintetis fiktif dengan seed default `42`;Seed sama + algoritma sama menghasilkan dataset identik. |
| FR-02 | Menetapkan status `VALID`/`DATA_INCOMPLETE`/`INVALID` untuk setiap record sesuai §7 dan menolak status bukan `VALID` dari ranking. |
| FR-03 | Menyimpan dan menampilkan `id_trip`, `jarak_km`, `volume_liter`, `kondisi`, status, serta skor per indikator. |
| FR-04 | Menghitung skor Jarak tempuh sesuai §6.1 (konstan netral, DESCRIPTIVE). |
| FR-05 | Menghitung skor Volume bahan bakar sesuai §6.2 (COST_CONDITIONAL, penyetaraan jarak + stratum kondisi). |
| FR-06 | Memetakan kondisi ke skor Lancar=100, sedang=75, padat=50, berat=25. |
| FR-07 | Menghitung efisiensi km/liter (BENEFIT) dan konsumsi liter/100 km (COST) dengan normalisasi min–maks satu skenario. |
| FR-08 | Menghitung deviasi terhadap target eksplisit §6.3 (COST). |
| FR-09 | Mengagregasi `M1` dan `M2` dengan bobot §5, lalu `S = 0.50M1 + 0.50M2`, tanpa pembulatan antara. |
| FR-10 | Menampilkan skor 2 desimal, menangani `max == min` → 50, dan mencegah pembagian nol. |
| FR-11 | Mengurutkan record `VALID` berdasarkan `S` menurun dengan Sorting manual; tie-break: `M2` menurun, lalu `id_trip` menaik. |
| FR-12 | Mencari record berdasarkan `id_trip` dengan Searching manual (linear). |
| FR-13 | Menyediakan operasi tambah/ubah/hapus/tampil record melalui linked list manual dan pointer. |
| FR-14 | Menyediakan riwayat aksi LIFO manual (push/pop) sebagai implementasi stack. |
| FR-15 | Menampilkan header skenario yang memuat seed, jumlah record per status, dan target km/liter yang dipakai. |

## 9. Kebutuhan nonfungsional

| ID | Kebutuhan |
|---|---|
| NFR-01 | Source C++17 dikompilasi dengan `g++ -std=c++17`; std library diperbolehkan kecuali pengganti algoritma manual yang dilarang. |
| NFR-02 | Aplikasi berjalan sepenuhnya di console/menu teks; tidak memerlukan jaringan atau layanan berbayar. |
| NFR-03 | Presisi internal penuh; pembulatan hanya saat menampilkan 2 desimal. |
| NFR-04 | Deterministik: seed + algoritma sama → dataset dan skor sama. |
| NFR-05 | Tidak ada secret, token, password, API key, atau data pribadi di file maupun commit. |
| NFR-06 | Hanya Big Pickle melalui OpenCode; FULL STOP bila kuota/limit/pembayaran tidak jelas. |
| NFR-07 | Semua hasil build/test dicatat sebagai `PASS`, `FAIL`, atau `NOT RUN` sesuai bukti aktual; tidak mengarang keberhasilan. |
| NFR-08 | Satu prompt per tahap; `PROGRESS.md` diperbarui setelah setiap tahap. |
| NFR-09 | Publikasi/push hanya setelah persetujuan eksplisit dan pemeriksaan data sensitif. |

## 10. Input – Proses – Output (IPO)

| Bagian | Isi |
|---|---|
| **Input** | Seed `42`; perintah menu; 30 record sintetis dengan field `id_trip`, `jarak_km`, `volume_liter`, `kondisi`; target simulasi `12.0 km/liter`; penanda kosong `NA`/`DATA_INCOMPLETE` bila dipakai untuk menguji status. |
| **Proses** | 1) bangkitkan dataset → 2) validasi status → 3) hitung `v_eq`, `e`, `d` dengan pengecekan nol → 4) normalisasi min–maks per indikator dalam satu skenario → 5) terapkan aturan §6 dan §7 → 6) agregasi `M1`, `M2`, `S` → 7) sorting manual + searching manual + operasi linked list/stack sesuai perintah → 8) format keluaran 2 desimal. |
| **Output** | Header skenario (seed, target, hitungan status); tabel data/skor per record; daftar record `DATA_INCOMPLETE`/`INVALID` beserta alasan; tabel ranking `VALID` dengan `M1`, `M2`, `S`; hasil pencarian dan riwayat aksi; pesan error yang jelas untuk pembagian nol atau data kosong. |

## 11. Pemetaan materi RPS ke fungsi aplikasi (rencana, bukan implementasi)

| Materi | Fungsi/bagian aplikasi yang nyata | Bukti yang akan diuji pada tahap terkait |
|---|---|---|
| Sorting manual | `urutkanRanking()` — Selection Sort manual pada array/linked list berisi record `VALID`, kunci `S` menurun, tie-break `M2` lalu `id_trip`. | Urutan sebelum/sesudah sorting dengan data uji yang sudah diketahui. |
| Searching manual | `cariById()` — Linear Search manual membandingkan `id_trip` satu per satu; tidak memakai `std::find`. | Hasil ditemukan/tidak ditemukan, termasuk pencarian id kosong. |
| Pointer | `ubahRecord(Record*)` / `hitungSkorAkhir(const Record*)` — akses dan pembaruan field lewat pointer, dengan pengecekan `nullptr`. | Perubahan nilai tersasar ke record yang dimaksud; tidak ada dereferensi null. |
| Linked List manual | `Node { Record data; Node* next; }` + `tambah`, `ubah`, `hapus`, `tampil` dengan alokasi/dealokasi manual; tidak memakai `std::list`. | Jumlah node sebelum/sesudah CRUD tetap konsisten dengan 30 record awal dikurangi penghapusan. |
| Stack LIFO manual | `riwayatPush()` / `riwayatPop()` — array manual berisi aksi terakhir; urutan keluar terbalik dari urutan masuk; tidak memakai `std::stack`. | Urutan pop mengikuti LIFO; pop pada stack kosong ditolak. |
| Call Stack | Rantai pemanggilan `tampilkanRanking() → hitungSkorAkhir() → hitungM2() → hitungIndikatorEfisiensi() → normalisasiMinMaks()`; jejak pemanggilan dicetak saat mode demo. | Jejak call stack sesuai urutan fungsi dan kembali (return) berurutan. |

Nama fungsi di atas adalah **rencana desain**. Tahap 01 tidak membuat file `.cpp`, `.h`, atau kode aplikasi apa pun.

## 12. Risiko dan batasan

| Risiko/batasan | Mitigasi |
|---|---|
| Workbook data dictionary dan dokumen pembagian kelompok tidak ada. | Pakai spesifikasi K16 di file prompt sebagai sumber tunggal; catat asumsi di §6 dan minta persetujuan sebelum simulasi. |
| DESCRIPTIVE tidak punya rumus baku. | Skor netral 50 konstan; efek pada bobot dijelaskan eksplisit (§6.1). |
| COST_CONDITIONAL bisa disalahartikan sebagai COST liter mentah. | Gunakan `v_eq` liter/100 km + stratum kondisi; diformulasikan di §6.2. |
| Target km/liter tidak diberikan sumber. | Nilai `12.0` dinyatakan sebagai asumsi simulasi per skenario (§6.3), ditampilkan di header. |
| `v_eq` berkorelasi dengan indikator M2. | Dicatat sebagai risiko; laporan sensitivitas tahap 11 harus membahasnya. |
| Pembagian nol / `max == min`. | Validasi `> 0` dan aturan skor 50 diterapkan sebelum normalisasi. |
| Stratum kondisi berisi satu record. | Fallback ke normalisasi seluruh record `VALID` satu skenario (§6.2). |
| Data kosong diberi angka 0 secara tidak sengaja. | Status `DATA_INCOMPLETE` dipisah dari skor; hanya `VALID` yang dihitung. |
| Kuota gratis AI/Codespaces, izin publikasi, atauPages belum diverifikasi. | Tidak ada push/publikasi; catat `PUBLISH_BLOCKED`/`NOT VERIFIED` bila belum ada izin; FULL STOP bila ada indikasi biaya. |
| Tahap ini dilarang coding. | Hanya `PROJECT_SPEC.md`, `AGENTS.md`, dan `PROGRESS.md` yang dibuat. |

## 13. Acceptance criteria

| ID | Kriteria | Status pada tahap 01 |
|---|---|---|
| AC-01 | `PROJECT_SPEC.md` memuat masalah, tujuan, aktor, ruang lingkup, non-fitur, fungsi/nonfungsi, IPO, status data, risiko, dan batasan. | Terpenuhi (dokumen ini). |
| AC-02 | Definisi indikator, satuan, bobot, arah, formula, dan catatan khusus K16 disalin utuh; bobot tidak diubah. | Terpenuhi (§5). |
| AC-03 | Rumus Jarak tempuh DESCRIPTIVE, rumus Volume COST_CONDITIONAL, dan target km/liter untuk deviasi M2 ditulis eksplisit sebagai asumsi. | Terpenuhi (§6.1–6.3). |
| AC-04 | Ketiadaan workbook dan dokumen pembagian kelompok dicatat sebagai sumber terbatas. | Terpenuhi (§0). |
| AC-05 | Peta keenam materi RPS ke fungsi aplikasi nyata tersedia. | Terpenuhi (§11). |
| AC-06 | Status `VALID`, `DATA_INCOMPLETE`, `INVALID` didefinisikan; hanya `VALID` diranking. | Terpenuhi (§7). |
| AC-07 | `AGENTS.md` dan `PROGRESS.md` (12 tahap) dibuat. | Terpenuhi (file terpisah). |
| AC-08 | Tidak ada kode aplikasi yang dibuat pada tahap 01. | Terpenuhi; tidak ada file `.cpp`/`.h`/`.js` baru. |
| AC-09 | Implementasi, kompilasi, dan pengujian fungsional dicatat `NOT RUN` sampai tahap terkait; tidak ada klaim sukses palsu. | `NOT RUN` pada tahap 01; akan dibuktikan di tahap 03–11. |
| AC-10 | Total bobot per modul 100% dan skor akhir `0.50M1 + 0.50M2` konsisten di seluruh dokumen. | Terpenuhi (§5). |
