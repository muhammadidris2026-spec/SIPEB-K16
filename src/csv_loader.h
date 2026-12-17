// src/csv_loader.h
// Memuat record perjalanan dari CSV ke linked list.
#ifndef SIPEB_CSV_LOADER_H
#define SIPEB_CSV_LOADER_H

#include <string>
#include <vector>

#include "linked_list.h"

struct LaporanMuat {
    bool berhasil = false;       // false bila file tidak bisa dibuka / header salah
    int baris_data = 0;          // jumlah baris data yang dibaca (tanpa header)
    int dimuat = 0;              // record yang masuk list (semua status)
    int valid = 0;
    int data_incomplete = 0;
    int invalid = 0;
    int ditolak = 0;             // baris yang tidak dimasukkan sama sekali
    std::vector<std::string> pesan;  // "baris N: ..." untuk setiap penolakan/error
};

// Memecah satu baris CSV berdasarkan koma. Mendukung field berkutip
// ("a,b" dan "" untuk tanda kutip). false bila kutip tidak ditutup.
bool pecahCsvKetat(const std::string& baris, std::vector<std::string>& kolom);

// Versi longgar (dipakai uji lama): hasil pecah tanpa status rusak.
std::vector<std::string> pecahCsv(const std::string& baris);

// Memberi tanda kutip bila field berisi koma, kutip, baris baru, atau spasi tepi.
std::string kutipCsv(const std::string& nilai);

// Angka ke teks CSV: terpendek yang round-trip persis; NaN -> teks asli bila
// tidak kosong (mis. "abc"), selain itu "NA".
std::string angkaCsv(double v, const std::string& teksAsli);

// Memuat file CSV ke list `tujuan` (list dikosongkan dulu).
// Header wajib berisi kolom id_trip, jarak_km, volume_liter, kondisi;
// kolom lain diabaikan. Baris dengan jumlah kolom salah atau id_trip
// duplikat ditolak utuh (tidak ada record parsial) dan dilaporkan nomor
// barisnya. Baris lain dimasukkan dengan status VALID / DATA_INCOMPLETE /
// INVALID beserta alasannya.
LaporanMuat muatCsv(const std::string& path, DaftarTrip& tujuan);

// Tahap 09: simpan transaksional. Menulis ke path + ".tmp", memeriksa error
// tulis, lalu rename ke path. Bila gagal, file lama tidak berubah.
bool simpanCsv(const std::string& path, const DaftarTrip& daftar, std::string& error);

// Tahap 09: muat transaksional. Data dibaca ke list sementara; list `aktif`
// hanya diganti bila file terbuka, header benar, tidak ada baris rusak/duplikat,
// dan ada minimal 1 record. Record berstatus DATA_INCOMPLETE/INVALID tetap
// sah sebagai data (statusnya ikut dimuat). Bila gagal, `aktif` tidak berubah.
LaporanMuat muatTransaksional(const std::string& path, DaftarTrip& aktif);

#endif
