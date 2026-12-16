# Desain IPO, Pseudocode, Flowchart, dan Kompleksitas — K16

**Tahap:** 02 — Desain IPO/flowchart  
**Kasus:** K16 Pemantauan Efisiensi Bahan Bakar (simulasi UAS, fiktif)  
**Sumber aturan:** `PROJECT_SPEC.md` (terutama §5–§7, §11) dan `02_desain_ipo_flowchart.md`.  
**Batas tahap ini:** dokumen desain saja. **Tidak ada source code aplikasi** yang dibuat pada tahap 02.

## 1. Ringkasan desain

Aplikasi dirancang sebagai program console C++17 (`g++ -std=c++17`) dengan menu teks. Data utama adalah tepat 30 record sintetis fiktif (seed default `42`) yang disimpan dalam linked list manual. Perhitungan skor mengikuti bobot K16 yang tetap:

- `M1 = 0.50*skor_jarak + 0.30*skor_volume + 0.20*skor_kondisi`
- `M2 = 0.40*skor_efisiensi + 0.40*skor_konsumsi100 + 0.20*skor_deviasi`
- `S   = 0.50*M1 + 0.50*M2`

Hanya record berstatus `VALID` yang dinormalisasi, diagregasi, dan diranking. `DATA_INCOMPLETE` dan `INVALID` ditampilkan terpisah dengan alasan. Semua asumsi simulasi §6 `PROJECT_SPEC.md` diterapkan secara eksplisit.

## 2. Struktur data (rencana)

### 2.1 `Candidate` (record trip)

| Field | Tipe rencana | Keterangan |
|---|---|---|
| `id_trip` | `std::string` | Format `TRIP-001` s.d. `TRIP-030`, unik. |
| `jarak_km` | `double` | Jarak tempuh (km). Batas simulasi VALID: `0 < jarak_km <= 1000`. |
| `volume_liter` | `double` | Volume BBM (liter). Batas simulasi VALID: `0 < volume_liter <= 200`. |
| `kondisi` | `std::string` | Salah satu: `Lancar`, `sedang`, `padat`, `berat` (persis). |
| `status` | `enum`/`std::string` | `VALID`, `DATA_INCOMPLETE`, `INVALID`. |
| `alasan_status` | `std::string` | Kosong untuk VALID; alasan jelas untuk selain VALID. |
| `skor_jarak` | `double` | Skor M1 indikator jarak (DESCRIPTIVE, asumsi §6.1). |
| `skor_volume` | `double` | Skor M1 indikator volume (COST_CONDITIONAL, §6.2). |
| `skor_kondisi` | `double` | Skor M1 indikator kondisi (CATEGORY). |
| `skor_efisiensi` | `double` | Skor M2 efisiensi km/liter (BENEFIT). |
| `skor_konsumsi100` | `double` | Skor M2 konsumsi per 100 km (COST). |
| `skor_deviasi` | `double` | Skor M2 deviasi target (COST, §6.3). |
| `m1` | `double` | Agregasi M1. |
| `m2` | `double` | Agregasi M2. |
| `skor_akhir` | `double` | `S = 0.50*M1 + 0.50*M2`. |
| `ikut_ranking` | `bool` | `true` hanya jika `status == VALID`. |

Catatan: nilai numerik mentah tetap disimpan apa adanya untuk audit; field skor hanya bermakna untuk record VALID. Record non-VALID tidak diberi skor 0 palsu.

### 2.2 `Node` (linked list manual)

```text
struct Node {
    Candidate data;
    Node* next;
};
```

- `head` (`Node*`) menunjuk node pertama; `nullptr` bila list kosong.
- Operasi tambah/ubah/hapus/tampil dilakukan dengan traversal pointer manual.
- Alokasi memakai `new`; penghapusan memakai `delete`; pointer yang dihapus diset `nullptr` bila masih dipegang variabel lokal.
- **Tidak memakai `std::list`**.

### 2.3 Stack riwayat aksi (LIFO manual)

```text
struct ActionStack {
    std::string items[MAX_AKSI]; // atau kapasitas tetap yang didokumentasikan
    int top;                     // -1 jika kosong
};
```

- `push` menambah aksi ke `top+1`; `pop` mengambil aksi terakhir dari `top` lalu menurunkan `top`.
- Stack penuh/kosong ditangani dengan pesan jelas (bukan crash).
- **Tidak memakai `std::stack`**.

### 2.4 Konstanta/desain skenario

| Konstanta | Nilai rencana | Keterangan |
|---|---:|---|
| `JUMLAH_RECORD` | 30 | Tepat 30 record. |
| `SEED_DEFAULT` | 42 | Dataset reproducible. |
| `TARGET_KM_PER_LITER` | 12.0 | Asumsi simulasi §6.3; ditampilkan di header; tidak boleh 0. |
| `BATAS_JARAK_MAX` | 1000.0 | Batas simulasi (§7), bukan standar nyata. |
| `BATAS_VOLUME_MAX` | 200.0 | Batas simulasi (§7). |
| `SKOR_NETRAL_MAX_EQ_MIN` | 50.0 | Aturan `max == min`. |
| `EPS` | kecil (mis. 1e-9) | Hanya untuk perbandingan floating point aman; tidak mengubah aturan domain. |

## 3. IPO keseluruhan

| Bagian | Isi |
|---|---|
| **Input** | Pilihan menu user; seed (default 42); target km/liter (default 12.0, eksplisit); data 30 record sintetis (id_trip, jarak_km, volume_liter, kondisi); input CRUD/pencarian (`id_trip`, field baru); penanda kosong `NA`/`DATA_INCOMPLETE` untuk kasus uji status. |
| **Proses** | Inisialisasi skenario → generate dataset 30 record (atau muat dari CSV bila fitur tahap 09 aktif) → validasi status per record → hitung nilai turunan (`v_eq`, `e`, `d`) dengan cek nol → normalisasi min–maks per indikator pada record VALID satu skenario → terapkan asumsi §6.1–§6.3 → agregasi M1, M2, S → simpan/update record lewat linked list + pointer → jalankan sorting/searching/stack sesuai menu → format output 2 desimal. |
| **Output** | Header skenario (seed, target, jumlah VALID/DATA_INCOMPLETE/INVALID); tabel data; tabel skor indikator + M1/M2/S; ranking VALID; hasil pencarian; daftar aksi stack (LIFO); pesan validasi/error; file CSV/log bila tahap implementasi terkait dijalankan. |

## 4. IPO per modul

### 4.1 IPO M1 — Pemantauan

| Bagian | Isi |
|---|---|
| **Input** | Record VALID: `jarak_km`, `volume_liter`, `kondisi`; konteks seluruh record VALID dalam skenario yang sama (untuk normalisasi volume kondisional). |
| **Proses** | (1) **Jarak tempuh (50%, DESCRIPTIVE, §6.1):** `skor_jarak = 50.0` untuk semua VALID; jarak tidak dinormalisasi min–maks dan tidak diperlakukan sebagai BENEFIT. (2) **Volume BBM (30%, COST_CONDITIONAL, §6.2):** hitung `v_eq = 100 * volume_liter / jarak_km`; tentukan stratum `G(i)=kondisi`; pilih himpunan `V` = nilai `v_eq` VALID dalam stratum jika jumlah >= 2, else seluruh VALID; jika `max(V)==min(V)` skor 50 untuk anggota V dan catat alasan; else `skor_volume = 100 * (max(V)-v_eq) / (max(V)-min(V))`; clamp ke [0,100]. (3) **Kondisi perjalanan (20%, CATEGORY):** `Lancar=100`, `sedang=75`, `padat=50`, `berat=25`; nilai lain => bukan VALID. (4) Agregasi: `M1 = 0.50*skor_jarak + 0.30*skor_volume + 0.20*skor_kondisi`. |
| **Output** | `skor_jarak`, `skor_volume`, `skor_kondisi`, `M1` (presisi internal penuh; tampil 2 desimal). |

### 4.2 IPO M2 — Efisiensi

| Bagian | Isi |
|---|---|
| **Input** | Record VALID: `jarak_km`, `volume_liter`; `TARGET_KM_PER_LITER = 12.0` (default, eksplisit); nilai min/max indikator M2 dari record VALID skenario yang sama. |
| **Proses** | (1) **Efisiensi km/liter (40%, BENEFIT):** `e = jarak_km / volume_liter`; jika `max(e)==min(e)` skor 50; else `skor_efisiensi = 100 * (e-min(e)) / (max(e)-min(e))`. (2) **Konsumsi per 100 km (40%, COST):** `k = 100 * volume_liter / jarak_km`; jika `max(k)==min(k)` skor 50; else `skor_konsumsi100 = 100 * (max(k)-k) / (max(k)-min(k))`. (3) **Deviasi target (20%, COST, §6.3):** `d = 100 * abs(e - TARGET_KM_PER_LITER) / TARGET_KM_PER_LITER`; jika `max(d)==min(d)` skor 50; else `skor_deviasi = 100 * (max(d)-d) / (max(d)-min(d))`. (4) Agregasi: `M2 = 0.40*skor_efisiensi + 0.40*skor_konsumsi100 + 0.20*skor_deviasi`. (5) Skor akhir: `S = 0.50*M1 + 0.50*M2`. |
| **Output** | `e`, `k`, `d`, `skor_efisiensi`, `skor_konsumsi100`, `skor_deviasi`, `M2`, `S` (tampil 2 desimal). |

## 5. Pseudocode

### 5.1 Alur utama

```text
MULAI
  tampilkanHeaderSkenario(seed=42, target=12.0)
  head <- NULL
  inisialisasiStack(riwayat)
  loop <- true
  SELAMA loop:
    tampilkanMenu()
    pilih <- bacaPilihan()
    JIKA pilih == 1: generateDataset(head, 30, 42); push(riwayat,"GENERATE")
    JIKA pilih == 2: tampilkanData(head)
    JIKA pilih == 3: hitungSemuaSkor(head, target); push(riwayat,"HITUNG")
    JIKA pilih == 4: tampilkanRanking(head); push(riwayat,"RANKING")
    JIKA pilih == 5: cariByIdMenu(head); push(riwayat,"SEARCH")
    JIKA pilih == 6: tambahRecord(head); push(riwayat,"TAMBAH")
    JIKA pilih == 7: ubahRecordMenu(head); push(riwayat,"UBAH")
    JIKA pilih == 8: hapusRecordMenu(head); push(riwayat,"HAPUS")
    JIKA pilih == 9: tampilkanRiwayat(riwayat); pop opsional sesuai desain menu
    JIKA pilih == 0: loop <- false
    LAINNYA: tampilkan "Pilihan tidak valid"
  hapusSemuaNode(head)
SELESAI
```

### 5.2 Validasi record

```text
FUNGSI validasiRecord(r):
  jika id_trip kosong/format salah atau duplikat: kembalikan INVALID
  jika ada field wajib kosong/NA/DATA_INCOMPLETE: kembalikan DATA_INCOMPLETE
  jika jarak_km tidak numerik atau <=0 atau >1000 atau NaN/Inf: kembalikan INVALID
  jika volume_liter tidak numerik atau <=0 atau >200 atau NaN/Inf: kembalikan INVALID
  jika kondisi bukan {Lancar, sedang, padat, berat}: kembalikan INVALID
  kembalikan VALID
```

### 5.3 Hitung skor (dengan call stack bertingkat)

```text
FUNGSI tampilkanRanking(head):
  hitungSkorAkhir(head)                 // call stack level 1
  urutkanRanking(head)                  // Selection Sort manual
  cetakTabelRanking(head)

FUNGSI hitungSkorAkhir(head):
  untuk tiap node VALID: hitungM1(node.data, head)   // level 2
  untuk tiap node VALID: hitungM2(node.data, head)   // level 2

FUNGSI hitungM1(r, head):
  r.skor_jarak <- 50.0                               // §6.1
  r.skor_volume <- hitungSkorVolumeKondisional(r, head) // level 3
  r.skor_kondisi <- skorKategoriKondisi(r.kondisi)
  r.m1 <- 0.50*r.skor_jarak + 0.30*r.skor_volume + 0.20*r.skor_kondisi

FUNGSI hitungM2(r, head):
  r.skor_efisiensi <- hitungIndikatorEfisiensi(r, head)   // level 3
  r.skor_konsumsi100 <- hitungIndikatorKonsumsi(r, head)   // level 3
  r.skor_deviasi <- hitungIndikatorDeviasi(r, head, 12.0)  // level 3
  r.m2 <- 0.40*r.skor_efisiensi + 0.40*r.skor_konsumsi100 + 0.20*r.skor_deviasi
  r.skor_akhir <- 0.50*r.m1 + 0.50*r.m2

FUNGSI normalisasiMinMaks(x, minV, maxV, arah):
  jika maxV == minV: kembalikan 50.0  // jelaskan
  jika arah == BENEFIT: kembalikan 100*(x-minV)/(maxV-minV)
  jika arah == COST:    kembalikan 100*(maxV-x)/(maxV-minV)
```

Jejak call stack yang direncanakan (mode demo): `main/menu -> tampilkanRanking -> hitungSkorAkhir -> hitungM2 -> hitungIndikatorEfisiensi/normalisasiMinMaks` (dan kembali berurutan).

### 5.4 Selection Sort manual (ranking)

```text
FUNGSI urutkanRanking(arrayValid, n):
  untuk i dari 0 sampai n-2:
    idxBest <- i
    untuk j dari i+1 sampai n-1:
      jika lebihBaik(arrayValid[j], arrayValid[idxBest]):
        idxBest <- j
    jika idxBest != i: tukar(arrayValid[i], arrayValid[idxBest])

FUNGSI lebihBaik(a, b): // true jika a harus mendahului b
  jika a.skor_akhir != b.skor_akhir: kembalikan a.skor_akhir > b.skor_akhir
  jika a.m2 != b.m2: kembalikan a.m2 > b.m2
  kembalikan a.id_trip < b.id_trip
```

### 5.5 Linear Search manual

```text
FUNGSI cariById(head, targetId):
  curr <- head
  SELAMA curr != NULL:
    jika curr.data.id_trip == targetId: kembalikan curr
    curr <- curr.next
  kembalikan NULL
```

### 5.6 Stack LIFO manual

```text
FUNGSI push(stack, aksi):
  jika stack.top == MAX_AKSI-1: tampilkan "Stack penuh"; return
  stack.top <- stack.top + 1
  stack.items[stack.top] <- aksi

FUNGSI pop(stack):
  jika stack.top == -1: tampilkan "Stack kosong"; return ""
  aksi <- stack.items[stack.top]
  stack.top <- stack.top - 1
  kembalikan aksi
```

## 6. Menu aplikasi (rencana)

| No | Menu | Aksi utama | Materi yang tampak |
|---:|---|---|---|
| 1 | Generate/Baca dataset 30 | Bangkitkan 30 record sintetis seed 42; isi linked list | Linked list, pointer |
| 2 | Tampilkan data | Traversal linked list, tampilkan status | Linked list, pointer |
| 3 | Hitung skor M1/M2/S | Validasi + normalisasi + agregasi | Call stack |
| 4 | Ranking VALID | Hitung lalu Selection Sort manual | Sorting manual, call stack |
| 5 | Cari id_trip | Linear Search manual | Searching manual, pointer |
| 6 | Tambah record | Tambah node (dengan validasi) | Linked list, pointer |
| 7 | Ubah record | Cari node lalu ubah lewat pointer | Pointer, searching |
| 8 | Hapus record | Hapus node dari linked list | Linked list, pointer |
| 9 | Riwayat aksi | Tampilkan/push/pop stack LIFO | Stack manual |
| 0 | Keluar | Dealokasi node, selesai | Pointer/memory hygiene |

Menu dapat disesuaikan saat implementasi, tetapi keenam materi wajib harus tetap terdemonstrasi.

## 7. Validasi dan error handling

| Kasus | Penanganan |
|---|---|
| Field wajib kosong / `NA` / `DATA_INCOMPLETE` | Status `DATA_INCOMPLETE`; tidak dihitung; tidak diranking; tampilkan alasan. |
| `jarak_km <= 0`, `> 1000`, non-numerik, NaN/Inf | Status `INVALID`; tolak dari perhitungan. |
| `volume_liter <= 0`, `> 200`, non-numerik, NaN/Inf | Status `INVALID`; mencegah pembagian nol. |
| `kondisi` di luar {Lancar, sedang, padat, berat} | Status `INVALID`. |
| `id_trip` duplikat/format salah | Status `INVALID` (atau ditolak pada input CRUD). |
| `max == min` saat normalisasi | Skor 50 untuk seluruh record indikator tersebut; tampilkan penjelasan. |
| Stratum kondisi volume hanya 1 record | Fallback ke seluruh record VALID skenario (§6.2). |
| Tidak ada record VALID | Ranking kosong; agregasi normalisasi tidak dijalankan; pesan jelas. |
| Pencarian id tidak ditemukan | Pesan "data tidak ditemukan"; tidak crash. |
| Pop stack kosong / push stack penuh | Pesan jelas; operasi dibatalkan aman. |
| Hapus id tidak ada | Pesan jelas; list tidak berubah. |
| Pointer `nullptr` | Dicek sebelum dereferensi; cabang error ditangani. |
| Input menu non-angka | Bersihkan state input, minta ulang. |
| `TARGET_KM_PER_LITER == 0` | Ditolak oleh validasi konfigurasi (tidak dipakai). |

## 8. Aturan ranking

- Hanya record dengan `status == VALID` masuk kandidat ranking.
- Kunci urut: `skor_akhir` **menurun**.
- Tie-break 1: `M2` **menurun**.
- Tie-break 2: `id_trip` **menaik** (leksikografis, format tetap `TRIP-xxx`).
- Algoritma: **Selection Sort manual** (bukan `std::sort`).
- Skor ditampilkan 2 desimal; nilai internal tidak dibulatkan sebelum agregasi.
- `DATA_INCOMPLETE` bukan 0; `INVALID` bukan 0; keduanya tidak masuk ranking.

## 9. Penggunaan pointer dan linked list

- **Linked list manual** menyimpan 30 record sebagai node dinamis (`Node* head`). Ini dipakai untuk CRUD dan traversal tampilan.
- **Pointer** dipakai untuk: `head`, `next`, pointer hasil pencarian (`Node*`), parameter fungsi yang mengubah record (`Candidate*`/`Node*`), dan traversal saat hitung/sort.
- CRUD:
  - Tambah: alokasi `new Node`, set `next`, sambungkan ke tail/head sesuai desain.
  - Ubah: cari node by id, lalu ubah field melalui pointer ke node/data.
  - Hapus: cari node target dan predecessor, sambungkan predecessor ke `target->next`, `delete target`.
  - Tampil: traversal dari `head` sampai `nullptr`.
- Semua operasi mengecek `nullptr` sebelum akses field.
- Setelah penghapusan semua node (keluar program), pointer tidak dipakai lagi.

## 10. Flowchart Mermaid

### 10.1 Alur utama program

```mermaid
flowchart TD
    A([Mulai]) --> B[Set seed=42 dan target=12.0 km per liter]
    B --> C[Inisialisasi linked list kosong dan stack kosong]
    C --> D[Tampilkan menu]
    D --> E{Pilihan menu}
    E -->|1 Generate dataset| F[Generate 30 record sintetis]
    E -->|2 Tampil data| G[Traversal linked list dan tampilkan]
    E -->|3 Hitung skor| H[Validasi dan hitung M1 M2 S]
    E -->|4 Ranking| I[Hitung skor lalu Selection Sort]
    E -->|5 Cari| J[Linear Search id_trip]
    E -->|6 Tambah| K[Input dan tambah node]
    E -->|7 Ubah| L[Cari node lalu ubah via pointer]
    E -->|8 Hapus| M[Cari node lalu hapus node]
    E -->|9 Riwayat| N[Push pop tampilkan stack LIFO]
    E -->|0 Keluar| O[Dealokasi semua node]
    E -->|Lainnya| P[Pesan pilihan tidak valid]
    F --> Q[Catat aksi ke stack]
    G --> Q
    H --> Q
    I --> Q
    J --> Q
    K --> Q
    L --> Q
    M --> Q
    N --> Q
    P --> D
    Q --> D
    O --> Z([Selesai])
```

### 10.2 Input dan validasi record

```mermaid
flowchart TD
    A([Mulai validasi]) --> B{Field wajib lengkap dan bukan NA}
    B -->|Tidak| C[Set status DATA_INCOMPLETE]
    B -->|Ya| D{Jarak > 0 dan <= 1000 dan numerik}
    D -->|Tidak| E[Set status INVALID]
    D -->|Ya| F{Volume > 0 dan <= 200 dan numerik}
    F -->|Tidak| E
    F -->|Ya| G{Kondisi valid}
    G -->|Tidak| E
    G -->|Ya| H{ID unik dan format benar}
    H -->|Tidak| E
    H -->|Ya| I[Set status VALID]
    C --> J([Selesai])
    E --> J
    I --> J
```

### 10.3 Perhitungan skor M1, M2, dan S

```mermaid
flowchart TD
    A([Mulai hitung skor]) --> B[Ambil record VALID dari linked list]
    B --> C{Ada record VALID}
    C -->|Tidak| D[Tampilkan pesan ranking kosong]
    C -->|Ya| E[Hitung M1 per record]
    E --> E1[Jarak DESCRIPTIVE = 50]
    E1 --> E2[Volume COST_CONDITIONAL pakai v_eq dan stratum kondisi]
    E2 --> E3[Kondisi CATEGORY Lancar sedang padat berat]
    E3 --> E4[M1 = 0.50 jarak + 0.30 volume + 0.20 kondisi]
    E4 --> F[Hitung M2 per record]
    F --> F1[Efisiensi km per liter BENEFIT]
    F1 --> F2[Konsumsi per 100 km COST]
    F2 --> F3[Deviasi target COST dengan target 12.0]
    F3 --> F4[M2 = 0.40 efisiensi + 0.40 konsumsi + 0.20 deviasi]
    F4 --> G[S = 0.50 M1 + 0.50 M2]
    G --> H[Simpan skor internal penuh]
    H --> I([Selesai])
    D --> I
```

### 10.4 Sorting ranking (Selection Sort manual)

```mermaid
flowchart TD
    A([Mulai ranking]) --> B[Kumpulkan hanya record VALID]
    B --> C{n > 1}
    C -->|Tidak| G[Tampilkan ranking]
    C -->|Ya| D[i = 0]
    D --> E{ i < n-1 }
    E -->|Tidak| G
    E -->|Ya| H[idxBest = i; j = i+1]
    H --> I{j < n}
    I -->|Ya| J{Skor j lebih baik dari idxBest}
    J -->|Ya| K[idxBest = j]
    J -->|Tidak| L[j = j+1]
    K --> L
    L --> I
    I -->|Tidak| M{idxBest != i}
    M -->|Ya| N[Tukar elemen i dan idxBest]
    M -->|Tidak| O[i = i+1]
    N --> O
    O --> E
    G --> Z([Selesai])
```

### 10.5 Searching (Linear Search manual)

```mermaid
flowchart TD
    A([Mulai cari]) --> B[Input id_trip target]
    B --> C[curr = head]
    C --> D{curr == NULL}
    D -->|Ya| E[Tampilkan data tidak ditemukan]
    D -->|Tidak| F{curr.data.id_trip == target}
    F -->|Ya| G[Tampilkan record ditemukan]
    F -->|Tidak| H[curr = curr.next]
    H --> D
    E --> Z([Selesai])
    G --> Z
```

### 10.6 Penyimpanan/riwayat (stack + file CSV rencana)

```mermaid
flowchart TD
    A([Mulai aksi simpan/riwayat]) --> B{Jenis aksi}
    B -->|Aksi CRUD/hitung/ranking/search| C[push aksi ke stack LIFO]
    B -->|Lihat riwayat| D[Tampilkan isi stack dari top ke bawah]
    B -->|Undo/ambil aksi terakhir| E{Stack kosong}
    E -->|Ya| F[Tampilkan stack kosong]
    E -->|Tidak| G[pop satu aksi dan tampilkan]
    B -->|Simpan CSV| H[Buka file output CSV]
    H --> I{File bisa dibuka}
    I -->|Tidak| J[Tampilkan error file]
    I -->|Ya| K[Tulis header dan traversal linked list]
    K --> L[Tutup file]
    C --> Z([Selesai])
    D --> Z
    F --> Z
    G --> Z
    J --> Z
    L --> Z
```

## 11. Analisis kompleksitas

Notasi `n` = jumlah record dalam list (target 30). `k` = jumlah record VALID. `m` = jumlah item stack.

| Operasi | Algoritma/struktur | Kompleksitas waktu | Kompleksitas ruang | Keterangan |
|---|---|---:|---:|---|
| Generate 30 record | loop pembangkitan | O(n) | O(n) | Membuat node/data untuk 30 record. |
| Validasi satu record | cek field | O(1) | O(1) | Jumlah field tetap. |
| Validasi semua record | loop | O(n) | O(1) tambahan | Duplikasi ID bisa O(n^2) jika cek naif; n kecil (30), masih aman dan sederhana. |
| Traversal/tampil linked list | traversal node | O(n) | O(1) tambahan | Kunjungi tiap node sekali. |
| Tambah node (tail diketahui/tidak) | traversal + sisip | O(n) atau O(1) jika simpan tail | O(1) | Implementasi sederhana boleh O(n). |
| Ubah/hapus node by id | cari + operasi pointer | O(n) | O(1) | Didominasi pencarian node. |
| Linear Search | bandingkan id satu per satu | O(n) worst/average, O(1) best | O(1) | Sesuai materi searching manual. |
| Selection Sort ranking | dua loop bersarang | O(n^2) (best/avg/worst) | O(1) tambahan | Jumlah perbandingan ~ n(n-1)/2; swap maksimal n-1. |
| Normalisasi min–maks per indikator | scan nilai VALID | O(k) | O(1) | Per indikator; total beberapa pass tetap linear terhadap k. |
| Hitung seluruh skor | beberapa pass atas VALID | O(k) | O(1) tambahan | k <= n. |
| Push stack | tulis ke top+1 | O(1) | O(1) | Jika kapasitas tersedia. |
| Pop stack | baca top lalu turun | O(1) | O(1) | LIFO. |
| Peek/top stack | baca top | O(1) | O(1) | Tidak menghapus. |
| Simpan CSV | traversal + tulis file | O(n) | O(1) tambahan | I/O file linear terhadap jumlah record. |

Catatan: untuk n=30, seluruh operasi di atas ringan; fokus desain adalah kebenaran materi dan keterlacakan, bukan optimasi.

## 12. Catatan konsistensi asumsi §6

- Jarak (DESCRIPTIVE) memakai skor netral konstan 50 untuk record VALID (§6.1); tidak dinormalisasi BENEFIT.
- Volume (COST_CONDITIONAL) memakai `v_eq = 100*volume_liter/jarak_km` dan normalisasi COST dalam stratum kondisi, fallback semua VALID bila stratum < 2, `max==min => 50` (§6.2).
- Deviasi M2 memakai target simulasi eksplisit `TARGET_KM_PER_LITER = 12.0` dan `d = 100*abs(e-12.0)/12.0` (§6.3).
- Semua pembagian menolak penyebut nol; record bermasalah menjadi `INVALID`/`DATA_INCOMPLETE` sesuai §7.
- Ranking hanya record VALID; output skor 2 desimal; presisi internal penuh.

## 13. Batas tahap 02

- Dokumen ini adalah desain; belum ada implementasi C++17, belum ada build/test, belum ada demo web.
- Nama fungsi/struct adalah rencana dan boleh disesuaikan kecil saat implementasi selama tidak melanggar `PROJECT_SPEC.md` dan larangan algoritma manual.
- Tahap berikutnya (03) baru boleh dikerjakan setelah pengguna meminta secara eksplisit.