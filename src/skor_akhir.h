// src/skor_akhir.h
// Tahap 08: integrasi M1 + M2 menjadi skor akhir S = 0.50*M1 + 0.50*M2.
#ifndef SIPEB_SKOR_AKHIR_H
#define SIPEB_SKOR_AKHIR_H

#include <iosfwd>

#include "candidate.h"
#include "linked_list.h"
#include "skor.h"

// Bobot formula akhir K16 (PROJECT_SPEC.md §5). Jumlahnya wajib 1.0.
constexpr double BOBOT_AKHIR_M1 = 0.50;
constexpr double BOBOT_AKHIR_M2 = 0.50;
static_assert(BOBOT_AKHIR_M1 + BOBOT_AKHIR_M2 == 1.0, "Total bobot skor akhir harus 1.0");

// Seed dataset utama (dipakai di header skenario, FR-15).
const int SEED_DATASET = 42;

// Menghitung S untuk satu record lewat pointer.
// false bila c == nullptr, record bukan VALID, atau M1/M2 belum ada (NaN).
// Bila false, skor_akhir tidak diubah.
bool hitungSkorAkhir(Candidate* c);

// Mengembalikan semua skor ke NaN dan sudah_dihitung = false.
// Wajib dipanggil setelah data berubah (tambah/ubah/hapus/muat), karena
// normalisasi min-maks bergantung pada seluruh record VALID.
void resetSkor(DaftarTrip& daftar);

struct HitungStatus {
    int valid = 0;
    int data_incomplete = 0;
    int invalid = 0;
};
HitungStatus hitungStatus(const DaftarTrip& daftar);

struct LaporanSkor {
    LaporanM1 m1;
    LaporanM2 m2;
    int skor_akhir_dihitung = 0;  // record yang mendapat S
    int dilewati = 0;             // record non-VALID
};

// Reset -> M1 -> M2 -> S untuk seluruh list (satu skenario).
LaporanSkor hitungSemuaSkor(DaftarTrip& daftar, double target_km_per_liter = TARGET_KM_PER_LITER);

// Header skenario: seed, target, jumlah record per status (FR-15).
void tampilkanHeaderSkenario(const DaftarTrip& daftar, double target_km_per_liter, std::ostream& out);

// Tabel skor komponen + M1, M2, S untuk record VALID (urutan list).
void tampilkanSkorKomponen(const DaftarTrip& daftar, std::ostream& out);

// Daftar record DATA_INCOMPLETE / INVALID beserta alasan tidak masuk ranking.
// Mengembalikan jumlah record yang dicetak.
int tampilkanDitolak(const DaftarTrip& daftar, std::ostream& out);

#endif
