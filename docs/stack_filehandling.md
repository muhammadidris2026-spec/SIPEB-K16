# Stack, riwayat, dan file handling — Tahap 09

## 1. Stack manual

File: `src/riwayat.h/.cpp`. Kelas `StackAksi` memakai **array kapasitas tetap** (`KAPASITAS = 50`), bukan `std::stack`.

| Operasi | Perilaku | Kompleksitas |
|---|---|---|
| `push(a)` | Simpan di `data_[atas_]`, `atas_++`. Bila `atas_ == 50` → `false` (overflow), isi lama utuh. | O(1) |
| `pop(keluar)` | `atas_--`, kembalikan `data_[atas_]`. Bila kosong → `false` (underflow). | O(1) |
| `peek()` | Pointer ke `data_[atas_-1]`, atau `nullptr` bila kosong. Tidak mengubah ukuran. | O(1) |
| `isEmpty()` / `isFull()` / `size()` | Cek `atas_`. | O(1) |

## 2. Riwayat dan undo (LIFO nyata)

Setiap aksi yang mengubah data didorong ke stack:

| Aksi | Yang disimpan | Undo |
|---|---|---|
| TAMBAH | id | hapus record itu |
| UBAH | id + salinan data sebelum diubah | kembalikan data lama lewat `ubah()` |
| HAPUS | salinan record + posisinya di list | `sisipkan(posisi, record)` agar urutan sama seperti semula |

Menu 8 menampilkan isi stack dari puncak ke dasar. Menu 11 membatalkan aksi **teratas**. Contoh dari log `tests/log_tahap09_e2e.txt`:

```
push TAMBAH TRIP-031 → push UBAH TRIP-005 → push HAPUS TRIP-010
undo #1 → HAPUS TRIP-010 dibatalkan (yang terakhir masuk, pertama keluar)
sisa puncak → UBAH TRIP-005
```

Aturan tambahan:
- Bila stack penuh, aksi tetap dijalankan tetapi tidak bisa di-undo; pengguna diberi peringatan.
- Setelah **muat** file berhasil, riwayat dikosongkan karena aksi lama milik dataset sebelumnya.
- Undo yang gagal (misalnya id sudah dipakai lagi) tidak menghapus entri dari stack.
- Setiap undo menandai skor perlu dihitung ulang.

## 3. Stack data aplikasi vs call stack runtime

| | Stack data aplikasi (`StackAksi`) | Call stack runtime |
|---|---|---|
| Siapa yang mengelola | Kode kita sendiri (array + indeks `atas_`) | Compiler dan CPU, otomatis |
| Isi | Entri riwayat (`Aksi`): jenis, id, data lama | Frame fungsi: alamat kembali, parameter, variabel lokal |
| Kapan bertambah | Saat pengguna tambah/ubah/hapus | Saat fungsi dipanggil |
| Kapan berkurang | Saat undo (`pop`) | Saat fungsi selesai (`return`) |
| Umur | Selama program berjalan (sampai muat file / keluar) | Hanya selama fungsi aktif |
| Batas | 50 entri, overflow ditangani dengan `false` | Ukuran stack OS; overflow = crash (mis. rekursi tak berhenti) |
| Terlihat di program | Menu 8 | Hanya lewat pencatat `JejakPanggilan` (`--jejak`), tahap 05 |

Keduanya sama-sama LIFO, tetapi tujuannya berbeda: stack aplikasi menyimpan **data yang kita pilih** untuk fitur undo, sedangkan call stack menyimpan **keadaan eksekusi** agar fungsi bisa kembali ke pemanggilnya.

## 4. Simpan CSV

`simpanCsv(path, daftar, error)` di `src/csv_loader.cpp`:

1. Tulis ke `path + ".tmp"`.
2. Header: `id_trip,jarak_km,volume_liter,kondisi,status`.
3. Angka ditulis dengan teks terpendek yang bila dibaca kembali menghasilkan `double` yang **persis sama** (15–17 digit), misalnya `49.2`, bukan `49.200000000000003`.
4. Nilai kosong ditulis `NA`. Nilai yang tidak terbaca (mis. `abc`) ditulis apa adanya, supaya status `INVALID` tetap sama setelah dimuat ulang.
5. Escaping: field yang berisi koma, tanda kutip, baris baru, atau spasi di tepi diberi kutip ganda; tanda kutip di dalamnya digandakan (`"TRIP,X""1"`).
6. Periksa status stream setelah menulis. Bila gagal, file `.tmp` dihapus dan file lama tidak disentuh.
7. Baru setelah itu `.tmp` di-rename ke `path`.

Menu 9 memakai path default `data/data_tersimpan.csv`. Menyimpan ke `data/dataset_synthetic.csv` (dataset asli) harus dikonfirmasi `y`.

## 5. Muat transaksional

`muatTransaksional(path, aktif)`:

1. Semua baris dibaca ke **list sementara**.
2. Data aktif hanya diganti bila: file terbuka, header berisi `id_trip, jarak_km, volume_liter, kondisi`, **tidak ada satu pun** baris rusak/duplikat, dan ada minimal 1 record.
3. Bila ada satu masalah saja, list sementara dibuang dan data aktif tetap seperti sebelumnya.

Record berstatus `DATA_INCOMPLETE` atau `INVALID` bukan kerusakan file. Itu data sah dengan status, jadi tetap dimuat (contoh: fixture uji).

| Kasus | Hasil |
|---|---|
| File tidak ditemukan | Gagal, data aktif tetap |
| File kosong | Gagal, data aktif tetap |
| Header saja (0 record) | Gagal, data aktif tetap |
| Header tanpa kolom wajib | Gagal, data aktif tetap |
| Baris dengan field kurang/lebih | Gagal, nomor baris dilaporkan |
| ID duplikat | Gagal, nomor baris dilaporkan |
| Tanda kutip tidak ditutup | Gagal, nomor baris dilaporkan |
| Folder simpan tidak ada / tidak bisa ditulis | Simpan gagal, file lama tetap |

## 6. Uji round-trip

`tests/test_tahap09.cpp` menyimpan lalu memuat ulang, kemudian membandingkan setiap record (id, jarak, volume persis, kondisi, status, alasan, urutan):

- dataset 30 record → identik;
- fixture 13 record non-VALID → status dan alasan identik;
- id berisi koma dan kutip, serta angka seperti 1/3 dan 0.1+0.2 → identik;
- menyimpan ulang hasil muat menghasilkan file yang sama byte per byte.
