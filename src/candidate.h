// src/candidate.h
// Struktur data record perjalanan (Candidate) untuk K16.
// Sesuai docs/design.md §2.1.
#ifndef SIPEB_CANDIDATE_H
#define SIPEB_CANDIDATE_H

#include <string>

enum class Status {
    VALID,
    DATA_INCOMPLETE,
    INVALID
};

inline const char* statusKeTeks(Status s) {
    switch (s) {
        case Status::VALID: return "VALID";
        case Status::DATA_INCOMPLETE: return "DATA_INCOMPLETE";
        case Status::INVALID: return "INVALID";
    }
    return "INVALID";
}

struct Candidate {
    // Data mentah (disimpan apa adanya untuk audit).
    std::string id_trip;
    double jarak_km = 0.0;      // NaN bila kosong / bukan angka
    double volume_liter = 0.0;  // NaN bila kosong / bukan angka
    std::string kondisi;

    // Status validasi (PROJECT_SPEC.md §7).
    Status status = Status::INVALID;
    std::string alasan_status;  // kosong bila VALID

    // Skor indikator dan agregasi. Hanya bermakna untuk record VALID.
    // Diisi pada tahap 06-08; record non-VALID tidak diberi skor 0 palsu.
    double skor_jarak = 0.0;
    double skor_volume = 0.0;
    double skor_kondisi = 0.0;
    double skor_efisiensi = 0.0;
    double skor_konsumsi100 = 0.0;
    double skor_deviasi = 0.0;
    double m1 = 0.0;
    double m2 = 0.0;
    double skor_akhir = 0.0;
    bool sudah_dihitung = false;

    bool ikutRanking() const { return status == Status::VALID; }
};

#endif
