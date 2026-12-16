# AGENTS — Aturan kerja OpenCode di repository SIPEB-K16

Berlaku untuk semua sesi OpenCode pada repository ini. Dibuat pada tahap 01.

## 1. Urutan kerja

1. Sebelum mengerjakan apa pun, baca `00_README.md` sampai selesai.
2. Baca file prompt tahap yang sedang dijalankan (`01_...` sampai `12_...`) dan patuhi batasannya.
3. **Satu prompt = satu tahap.** Selesaikan, periksa, dan laporkan tahap tersebut sebelum membuka/mengerjakan tahap berikutnya.
4. Baca file proyek yang relevan sebelum mengubahnya. Jangan menimpa pekerjaan yang sudah ada tanpa memeriksa isinya.
5. Ubah hanya file yang diperlukan tahap tersebut. Perbarui `PROGRESS.md` dengan bukti aktual di akhir tahap.

## 2. Model, biaya, dan batas berhenti

- Model satu-satunya: **Big Pickle melalui OpenCode**. Dilarang memakai, menawarkan, mengonfigurasi, atau beralih ke provider/model lain, termasuk fallback/auto-switch.
- Gunakan hanya kuota gratis yang tersedia. Dilarang membeli API, mengaktifkan billing, memasukkan kartu kredit, upgrade berbayar, atau memakai hosting/database/domain berbayar.
- **FULL STOP** jika Big Pickle mencapai limit/rate limit, tidak tersedia, meminta upgrade/pembayaran/API key berbayar, atau status gratis tidak jelas. Jangan retry berulang, jangan ganti model, jangan buat akun/layanan baru.
- Simpan pekerjaan yang sudah selesai, catat tahap terakhir dan alasannya di `PROGRESS.md`, lalu laporkan bahwa pengguna yang memutuskan kapan melanjutkan.
- Codespaces dan GitHub Pages juga hanya boleh dipakai dalam kuota gratis. Jika kuota habis atau ada indikasi biaya: berhenti, jangan upgrade.

## 3. Implementasi (untuk tahap yang memerlukan kode)

- Bahasa utama: **C++17**, compiler `g++`, standard library. Python bukan implementasi/generator/validator utama.
- Dilarang `std::sort` menggantikan sorting manual, `std::find` menggantikan searching manual, `std::list` menggantikan linked list manual, dan `std::stack` menggantikan stack manual.
- Dataset sintetis tepat 30 record, fiktif, seed default `42`; seed + algoritma sama harus reproducible.
- Enam materi wajib terintegrasi: Sorting manual, Searching manual, Pointer, Linked List manual, Stack LIFO manual, Call Stack bertingkat.
- Simpan presisi internal; tampilkan skor 2 desimal; jangan membulatkan skor indikator sebelum agregasi.
- `DATA_INCOMPLETE` bukan skor 0. Nilai di luar rentang = `INVALID`. Hanya `VALID` yang dihitung dan diranking. Hindari pembagian nol; `max == min` → skor 50 dengan penjelasan.
- Bobot K16 tidak boleh diubah: M1 = 50/30/20, M2 = 40/40/20, `S = 0.50M1 + 0.50M2`.
- Asumsi simulasi K16 (Jarak DESCRIPTIVE = skor netral 50; Volume COST_CONDITIONAL = `v_eq` liter/100 km dengan stratum kondisi; target deviasi M2 = `12.0 km/liter`) mengikuti `PROJECT_SPEC.md` §6 dan harus ditampilkan eksplisit, bukan disembunyikan di kode.

## 4. Kejujuran hasil dan publikasi

- Catat hasil sebagai `PASS`, `FAIL`, atau `NOT RUN` berdasarkan perintah yang benar-benar dijalankan. Dilarang mengklaim build/test/demo berhasil tanpa bukti.
- Jangan menaruh token, password, API key, secret, atau data pribadi di source, konfigurasi, README, commit, atau repository.
- `git add`/`commit`/`push` dan aktivasi GitHub Pages hanya setelah mahasiswa menyetujui publikasi dan memeriksa tidak ada data sensitif. Tanpa izin: catat `PUBLISH_BLOCKED` di `PROGRESS.md`.
- `WEB_DEMO_URL.txt` hanya boleh berisi URL yang sudah diuji tanpa login. Jika belum aktif: `DEPLOY_BLOCKED` atau `NOT VERIFIED`, jangan mengarang URL.

## 5. Sumber data tahap 01

Workbook data dictionary dan dokumen pembagian kelompok **tidak ada di repository**. Sumber yang dipakai: `00_README.md`, `README.md`, dan bagian “Spesifikasi kasus K16” di `01_analisis_spesifikasi.md`. Ketiadaan sumber ini dan seluruh asumsi turunannya tercatat di `PROJECT_SPEC.md` §0 dan §6.

## 6. Batas tahap 01

Tahap 01 hanya menghasilkan `PROJECT_SPEC.md`, `AGENTS.md`, dan `PROGRESS.md`. **Jangan menulis kode aplikasi dan jangan mengerjakan tahap 02** sebelum tahap 01 dilaporkan dan diperiksa.

## 7. Pengecualian model (berlaku mulai tahap 03, 2026-12-16)

Big Pickle dan semua model gratis OpenCode terkena `Free usage limit reached` di dua akun kelompok. Berdasarkan izin dosen di grup kelas (2026-12-14: boleh memakai provider lain bila kendala limit tidak bisa diatasi), tahap 03 dikerjakan dengan Claude (Anthropic). Kronologi dan bukti ada di `PROGRESS.md` §7.

- Aturan lain tetap berlaku: tanpa biaya/billing, C++17 manual, data sintetis, kejujuran hasil, izin publikasi.
- Commit dan push hanya dilakukan anggota kelompok dengan akun GitHub masing-masing.
- Setiap tahap yang memakai provider selain Big Pickle wajib dicatat di `PROGRESS.md`.
