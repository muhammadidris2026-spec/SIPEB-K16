# Hasil uji tahap 10 (dibuat otomatis oleh `make test10`)

File ini ditulis oleh `tests/test_tahap10.cpp` saat dijalankan. Kolom *Actual* adalah keluaran program, bukan ketikan manual.

Ringkasan: **55 PASS, 0 FAIL** dari 55 kasus.

| ID | Tujuan | Prasyarat | Input | Expected | Actual | Status |
|---|---|---|---|---|---|---|
| TC-D01 | Dataset berisi tepat 30 record VALID | make data | data/dataset_synthetic.csv | 30 record, 30 VALID | 30 record, 30 VALID | PASS |
| TC-D02 | ID unik dan berurutan TRIP-001..TRIP-030 | dataset seed 42 dimuat | kolom id_trip | 30 ID unik, urut | unik, urut | PASS |
| TC-D03 | Jarak tiap record sesuai rentang profil kondisinya | dataset seed 42 dimuat | Lancar 40-180, sedang 20-120, padat 8-60, berat 5-40 km | semua dalam rentang | semua dalam rentang | PASS |
| TC-D04 | Semua kategori kondisi muncul sesuai kuota | dataset seed 42 dimuat | kolom kondisi | 10/9/6/5 | 10/9/6/5 | PASS |
| TC-D05 | Volume dalam (0,200] dan efisiensi turunan dalam batas generator | dataset seed 42 dimuat | e = jarak/volume | volume sah, e dalam [4,22] (toleransi pembulatan) | e 5.49-16.27, volume sah | PASS |
| TC-D06 | Relasi sintetis: kondisi makin berat -> rata-rata km/L makin rendah | dataset seed 42 dimuat | rata-rata e per kondisi | Lancar > sedang > padat > berat | 14.19 > 11.99 > 9.32 > 7.99 | PASS |
| TC-D07 | Relasi sintetis: volume naik seiring jarak | dataset seed 42 dimuat | korelasi Pearson jarak-volume | r > 0.8 | r = 0.968 | PASS |
| TC-D08 | Kasus seri sengaja: TRIP-030 sama dengan TRIP-006 | dataset seed 42 dimuat | TRIP-006, TRIP-030 | jarak, volume, kondisi identik | identik (49.2 km, 4.16 L, sedang) | PASS |
| TC-V01 | Batas atas jarak 1000 km masih VALID | - | jarak="1000" volume="50" kondisi="Lancar" | VALID | VALID | PASS |
| TC-V02 | Jarak sedikit di atas 1000 km -> INVALID | - | jarak="1000.01" volume="50" kondisi="Lancar" | INVALID | INVALID | PASS |
| TC-V03 | Jarak 0 -> INVALID (cegah bagi nol) | - | jarak="0" volume="5" kondisi="sedang" | INVALID | INVALID | PASS |
| TC-V04 | Jarak positif terkecil -> VALID | - | jarak="0.001" volume="0.001" kondisi="sedang" | VALID | VALID | PASS |
| TC-V05 | Batas atas volume 200 L masih VALID | - | jarak="900" volume="200" kondisi="padat" | VALID | VALID | PASS |
| TC-V06 | Volume sedikit di atas 200 L -> INVALID | - | jarak="900" volume="200.01" kondisi="padat" | INVALID | INVALID | PASS |
| TC-V07 | Volume 0 -> INVALID (cegah bagi nol) | - | jarak="50" volume="0" kondisi="berat" | INVALID | INVALID | PASS |
| TC-V08 | Jarak negatif -> INVALID | - | jarak="-12" volume="1.5" kondisi="padat" | INVALID | INVALID | PASS |
| TC-V09 | Penanda NA -> DATA_INCOMPLETE, bukan 0 | - | jarak="NA" volume="5" kondisi="sedang" | DATA_INCOMPLETE | DATA_INCOMPLETE | PASS |
| TC-V10 | Field kosong -> DATA_INCOMPLETE | - | jarak="45" volume="" kondisi="Lancar" | DATA_INCOMPLETE | DATA_INCOMPLETE | PASS |
| TC-V11 | Kondisi kosong -> DATA_INCOMPLETE | - | jarak="45" volume="3" kondisi="" | DATA_INCOMPLETE | DATA_INCOMPLETE | PASS |
| TC-V12 | Teks bukan angka -> INVALID | - | jarak="abc" volume="3.5" kondisi="sedang" | INVALID | INVALID | PASS |
| TC-V13 | Angka heksadesimal ditolak -> INVALID | - | jarak="0x10" volume="2" kondisi="sedang" | INVALID | INVALID | PASS |
| TC-V14 | Spasi di depan angka ditolak -> INVALID | - | jarak=" 45" volume="3" kondisi="sedang" | INVALID | INVALID | PASS |
| TC-V15 | Teks inf/nan -> INVALID | - | jarak="inf" volume="nan" kondisi="sedang" | INVALID | INVALID | PASS |
| TC-V16 | Notasi ilmiah desimal diterima | - | jarak="1e2" volume="8" kondisi="sedang" | VALID | VALID | PASS |
| TC-V17 | Kondisi huruf kecil salah (lancar) -> INVALID | - | jarak="40" volume="3.5" kondisi="lancar" | INVALID | INVALID | PASS |
| TC-V18 | Kondisi tak dikenal (macet) -> INVALID | - | jarak="40" volume="3.5" kondisi="macet" | INVALID | INVALID | PASS |
| TC-V19 | Format id salah -> INVALID | - | TRIP-12, trip-001 | INVALID, INVALID | INVALID, INVALID | PASS |
| TC-L01 | Operasi pada list kosong tidak crash | list baru | cari/hapus/ubah TRIP-001 | semua gagal dengan aman, jumlah 0 | aman, jumlah 0 | PASS |
| TC-L02 | Tambah id duplikat ditolak, data lama utuh | 3 node | tambah TRIP-002 lagi | ditolak, jarak TRIP-002 tetap 60 | ditolak, tetap 60 | PASS |
| TC-L03 | Ubah lewat pointer: node sama, nilai baru | 3 node | ubah TRIP-002 jarak 65 | alamat node sama, jarak 65 | alamat sama, jarak 65 | PASS |
| TC-L04 | Hapus tengah, ekor, lalu kepala | 3 node | hapus 002, 003, 001 | urutan & tail benar, list kosong | benar, list kosong | PASS |
| TC-L05 | Cari id tidak ada -> nullptr | dataset seed 42 dimuat | TRIP-999 | nullptr | nullptr | PASS |
| TC-S01 | M1 TRIP-006 sesuai hitung manual | dataset seed 42 dimuat, skor dihitung | TRIP-006 | 58.7479849083 | 58.7479849083 | PASS |
| TC-S02 | M2 TRIP-006 sesuai hitung manual | skor dihitung | TRIP-006 | 75.4733851707 | 75.4733851707 | PASS |
| TC-S03 | S = 0.50*M1 + 0.50*M2 untuk TRIP-006 | skor dihitung | TRIP-006 | 67.1106850395 | 67.1106850395 | PASS |
| TC-S04 | Total bobot M1, M2, dan skor akhir | - | konstanta bobot | 100, 100, 1.0 | 100, 100, 1.0 | PASS |
| TC-S05 | 30 record mendapat S dalam [0,100] | skor dihitung | 30 record | 30 skor dalam [0,100] | 30 skor, semua dalam rentang | PASS |
| TC-S06 | Record INVALID/DATA_INCOMPLETE tidak diberi skor (tetap NaN, bukan 0) | fixture dimuat | data/test_fixture_invalid.csv | 12 dilewati, skornya NaN | 12 dilewati, NaN | PASS |
| TC-S07 | max == min -> skor indikator 50 tanpa bagi nol | 2 record identik | 60 km, 5 L, sedang | indikator 50, M1 55.00, M2 50.00 | M1 55.00, M2 50.00 | PASS |
| TC-R01 | Ranking Selection Sort: S menurun | skor dihitung | 30 record VALID | S tidak naik dari atas ke bawah; no.1 TRIP-005, terakhir TRIP-023 | menurun; TRIP-005 80.96 ... TRIP-023 15.00 | PASS |
| TC-R02 | Tie-break: S dan M2 sama -> id menaik | skor dihitung | TRIP-006 vs TRIP-030 | TRIP-006 tepat di atas TRIP-030 | posisi 14 dan 15 | PASS |
| TC-R03 | Sorting data kosong dan satu elemen | - | 0 dan 1 elemen | 0 perbandingan, tidak crash | 0 dan 0 perbandingan | PASS |
| TC-R04 | Jumlah perbandingan Selection Sort n=30 | ranking 30 | 30 record | n(n-1)/2 = 435 | 435 | PASS |
| TC-R05 | Ranking hanya berisi record VALID | fixture dimuat | data/test_fixture_invalid.csv | 1 record (TRIP-001) | 1 record (TRIP-001) | PASS |
| TC-R06 | Ranking list kosong memberi pesan | list kosong | - | pesan ranking kosong | Ranking kosong: tidak ada record VALID. | PASS |
| TC-R07 | Linear Search: awal, akhir, tidak ada, id kosong | ranking 30 | 4 kunci | 0, 29, -1, -1 | 0, 29, -1, -1 | PASS |
| TC-R08 | Linear Search kondisi | dataset seed 42 dimuat | berat, macet | 5, 0 | 5, 0 | PASS |
| TC-K01 | Stack LIFO dan underflow | stack kosong | push A,B,C lalu pop semua | pop kosong ditolak; CBA | ditolak; CBA | PASS |
| TC-K02 | Stack overflow pada kapasitas tetap | stack kosong | push 60 kali | 50 diterima, sisanya ditolak | 50 diterima | PASS |
| TC-K03 | Undo hapus mengembalikan record ke posisi semula | 3 node | hapus TRIP-002 lalu undo | TRIP-001 TRIP-002 TRIP-003 | TRIP-001 TRIP-002 TRIP-003 | PASS |
| TC-F01 | Round-trip simpan lalu muat | dataset seed 42 dimuat | build/t10_rt.csv | 30 record identik | 30 record identik | PASS |
| TC-F02 | Muat file tidak ada: data aktif tetap | 30 record aktif | build/tidak_ada_t10.csv | gagal, tetap 30 record | gagal, 30 | PASS |
| TC-F03 | Muat file dengan id duplikat ditolak utuh | 30 record aktif | 2 baris TRIP-001 | gagal, tetap 30 record | gagal, 30 | PASS |
| TC-F04 | Error tulis dilaporkan | dataset seed 42 dimuat | folder tidak ada | simpan gagal dengan pesan | gagal: tidak bisa menulis build/folder_tidak_ada_t10/x.csv.tmp | PASS |
| TC-M01 | Menu: input salah ditolak, alur hitung-ranking-cari, EOF keluar rapi | aplikasi + dataset | abc, 99, kosong, 5, 6, 7/1/TRIP-005, EOF | 3 perintah jalan, pesan error, keluar EOF | 3 perintah, sesuai | PASS |
