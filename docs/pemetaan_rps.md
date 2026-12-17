# Pemetaan enam materi RPS ke kode dan bukti

| Materi | File | Fungsi / struktur | Dipakai untuk | Bukti uji |
|---|---|---|---|---|
| **Sorting manual** (Selection Sort) | `src/ranking.cpp` | `urutkanRanking()`, `cariIndeksTerbaik()`, `lebihDulu()` | Ranking record VALID: S ↓, M2 ↓, id ↑; menukar seluruh record | `tests/test_tahap05.cpp` (urutan terbalik, seri, 435 perbandingan untuk n = 30); TC-R01–R04 di `docs/hasil_uji_tahap10.md`; menu 6 |
| **Searching manual** (Linear Search) | `src/ranking.cpp`, `src/linked_list.cpp`, `src/menu.cpp` | `cariIdLinear()`, `cariKondisiLinear()`, `DaftarTrip::cariNode()`, `Aplikasi::menuCari()` | Cari id (menampilkan jumlah node diperiksa) dan kondisi; cek duplikat saat tambah/muat | `tests/test_tahap05.cpp`; TC-R07–R08, TC-L05; menu 7 |
| **Pointer** | `src/linked_list.h/.cpp`, `src/skor.cpp`, `src/skor_akhir.cpp`, `src/menu.cpp` | `Node*`, `DaftarTrip::ubah()`, `hitungSkorAkhir(Candidate*)`, `hitungSemuaM1/M2` mengubah record lewat pointer node | Ubah record di tempat; skor ditulis lewat pointer; cek `nullptr` | TC-L03 (alamat node sama setelah ubah); `hitungSkorAkhir(nullptr)` ditolak di `tests/test_tahap08.cpp` |
| **Linked List manual** | `src/linked_list.h/.cpp` | `struct Node { Candidate data; Node* next; }`, `class DaftarTrip` (head, tail, tambah, sisipkan, cari, ubah, hapus, kosongkan, ambil alih) | Penyimpanan data aktif aplikasi | `tests/test_tahap04.cpp` (82 uji: kosong, satu node, hapus awal/tengah/akhir, tail); TC-L01–L04; ASan bersih |
| **Stack LIFO manual** | `src/riwayat.h/.cpp` | `class StackAksi` (array 50: `push`, `pop`, `peek`, `isEmpty`, `isFull`), `undoAksi()` | Riwayat tambah/ubah/hapus dan undo | `tests/test_tahap09.cpp` (LIFO, overflow, underflow, undo 3 jenis); TC-K01–K03; menu 8 dan 11 |
| **Call Stack** | `src/ranking.h/.cpp`, `src/skor_akhir.cpp` | Rantai `tampilkanRanking → bangunRanking → urutkanRanking → cariIndeksTerbaik → lebihDulu` dan `hitungSemuaSkor → hitungSemuaM1 / hitungSemuaM2`; pencatat `JejakPanggilan` | Menunjukkan urutan masuk/keluar fungsi bertingkat | `tests/test_tahap05.cpp` (jejak LIFO); `./build/sipeb --jejak`; penjelasan beda stack data vs call stack di `docs/stack_filehandling.md` §3 |

Larangan pengganti (`std::sort`, `std::find`, `std::list`, `std::stack`) diperiksa otomatis dengan `make larangan`.
Demo web (`web/sipeb_core.js`) juga memakai Selection Sort, Linear Search, dan stack array manual; tidak memakai
`Array.prototype.sort`.
