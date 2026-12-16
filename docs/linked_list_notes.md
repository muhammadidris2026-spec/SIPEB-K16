# Catatan Pointer dan Linked List — Tahap 04

**Kode:** `src/candidate.h`, `src/linked_list.h/.cpp`, `src/validasi.h/.cpp`, `src/csv_loader.h/.cpp`
**Uji:** `tests/test_tahap04.cpp` (`make test04`, `make memcheck`)

## 1. Struktur

```cpp
struct Node {
    Candidate data;   // satu record perjalanan
    Node* next;       // alamat node berikutnya, nullptr bila node terakhir
};

class DaftarTrip {
    Node* head_;      // alamat node pertama, nullptr bila list kosong
    Node* tail_;      // alamat node terakhir, agar tambah di akhir O(1)
    int jumlah_;      // penghitung node
};
```

Tidak memakai `std::list`. Setiap node dibuat dengan `new` dan dibebaskan dengan `delete` oleh `DaftarTrip` sendiri.

## 2. Pointer dan alamat (konseptual)

Setiap node berada di heap pada alamat tertentu. Pointer hanya menyimpan alamat itu, bukan salinan datanya.

```text
head_ ──► [TRIP-001 | next] ──► [TRIP-002 | next] ──► [TRIP-003 | next] ──► nullptr
           alamat A               alamat B               alamat C
                                                         ▲
                                                tail_ ───┘
```

- `head_` berisi alamat A. `A->next` berisi alamat B, dan seterusnya.
- `nullptr` menandai akhir list. Setiap fungsi memeriksa `p != nullptr` sebelum memakai `p->data` atau `p->next`.
- `cariNode()` mengembalikan **pointer ke node asli**, jadi `ubah()` mengganti data di alamat yang sama. Uji "node yang sama diubah (alamat node tetap)" membuktikan alamatnya tidak berubah.

## 3. Operasi CRUD

| Operasi | Fungsi | Cara kerja | Kompleksitas |
|---|---|---|---|
| Create | `tambahBelakang()` | Cek duplikat (traversal), `new Node`, sambungkan ke `tail_->next`, geser `tail_`. List kosong: `head_ = tail_ = baru`. | O(n) karena cek duplikat; penyambungan O(1) berkat `tail_` |
| Read | `cariNode()` | Traversal dari `head_` sampai id cocok atau `nullptr`. | O(n) |
| Read | `tampil()` | Traversal penuh, cetak tiap record. | O(n) |
| Update | `ubah()` | `cariNode()`, cek id baru tidak bentrok, ganti `node->data`. | O(n) |
| Delete | `hapus()` | Traversal sambil menyimpan `sebelum`. Sambungkan ulang, lalu `delete`. | O(n) |
| Count | `jumlah()` / `hitungUlang()` | Penghitung O(1); `hitungUlang()` traversal O(n) untuk mengecek konsistensi. | O(1) / O(n) |
| Clear | `kosongkan()` / destructor | Simpan `next` dulu, lalu `delete` node saat ini, sampai `nullptr`. | O(n) |

### Hapus di tiga posisi

| Posisi | Penyambungan ulang | Penyesuaian |
|---|---|---|
| Awal | `head_ = p->next` | Bila node satu-satunya: `tail_ = nullptr` |
| Tengah | `sebelum->next = p->next` | – |
| Akhir | `sebelum->next = nullptr` | `tail_ = sebelum` |

## 4. Pencegahan kesalahan memori

| Risiko | Pencegahan di kode | Bukti uji |
|---|---|---|
| Null dereference | Cek `p != nullptr` di semua traversal; `cariNode()` mengembalikan `nullptr` bila tidak ada. | Uji list kosong: cari/ubah/hapus/tampil tidak crash. |
| Dangling pointer | `next` disimpan sebelum `delete`; pointer lokal di-set `nullptr` setelah `delete`; `head_`/`tail_` diperbarui. | Hapus awal/akhir/semua lalu tambah lagi: urutan dan `tail_` benar. |
| Double free | Copy constructor dan assignment dihapus (`= delete`). `ambilAlihDari()` mengosongkan list sumber. | Uji ambil alih + AddressSanitizer. |
| Memory leak | Destructor memanggil `kosongkan()`. | `make memcheck` (ASan + LeakSanitizer): 0 error. |

## 5. Load CSV

- Header wajib memuat `id_trip`, `jarak_km`, `volume_liter`, `kondisi`. Kolom lain (mis. `data_origin`, `seed`) diabaikan.
- Baris dengan **jumlah kolom salah**, **id kosong**, atau **id duplikat** ditolak utuh dan dilaporkan dengan nomor barisnya. Tidak ada record parsial.
- Baris lain dimasukkan dengan status:
  - `DATA_INCOMPLETE` bila ada field kosong / `NA`. Nilai kosong disimpan sebagai NaN, **bukan 0**.
  - `INVALID` bila format id salah, angka tidak terbaca, di luar batas (0, 1000] km / (0, 200] liter, atau kondisi tidak dikenal.
  - `VALID` bila semua lolos.
- `muatCsv()` mengisi list baru. Penggantian data aktif secara transaksional (`ambilAlihDari()`) dipakai penuh di tahap 09.

## 6. Hasil uji

Lihat `PROGRESS.md` §9 untuk perintah dan hasil aktual.
