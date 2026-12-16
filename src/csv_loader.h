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

// Memecah satu baris CSV sederhana (tanpa tanda kutip) berdasarkan koma.
std::vector<std::string> pecahCsv(const std::string& baris);

// Memuat file CSV ke list `tujuan` (list dikosongkan dulu).
// Header wajib berisi kolom id_trip, jarak_km, volume_liter, kondisi;
// kolom lain diabaikan. Baris dengan jumlah kolom salah atau id_trip
// duplikat ditolak utuh (tidak ada record parsial) dan dilaporkan nomor
// barisnya. Baris lain dimasukkan dengan status VALID / DATA_INCOMPLETE /
// INVALID beserta alasannya.
LaporanMuat muatCsv(const std::string& path, DaftarTrip& tujuan);

#endif
