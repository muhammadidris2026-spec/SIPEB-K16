// src/candidate.h
// Struktur data record perjalanan (Candidate) untuk K16.
// Sesuai docs/design.md §2.1.
#ifndef SIPEB_CANDIDATE_H
#define SIPEB_CANDIDATE_H

#include <limits>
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
    // Teks asli jarak/volume dari CSV/menu (Tahap 09). Dipakai saat simpan bila
    // nilainya tidak terbaca (mis. "abc"), agar status INVALID tetap sama
    // setelah simpan-muat. Kosong bila record dibuat langsung dari angka.
    std::string teks_jarak;
    std::string teks_volume;

    // Status validasi (PROJECT_SPEC.md §7).
    Status status = Status::INVALID;
    std::string alasan_status;  // kosong bila VALID

    // Skor indikator dan agregasi. Hanya bermakna untuk record VALID.
    // Nilai awal NaN = "belum/tidak dihitung". Record non-VALID tetap NaN,
    // tidak pernah diberi skor 0 palsu.
    double skor_jarak = std::numeric_limits<double>::quiet_NaN();
    double skor_volume = std::numeric_limits<double>::quiet_NaN();
    double skor_kondisi = std::numeric_limits<double>::quiet_NaN();
    double skor_efisiensi = std::numeric_limits<double>::quiet_NaN();
    double skor_konsumsi100 = std::numeric_limits<double>::quiet_NaN();
    double skor_deviasi = std::numeric_limits<double>::quiet_NaN();
    double m1 = std::numeric_limits<double>::quiet_NaN();
    double m2 = std::numeric_limits<double>::quiet_NaN();
    double skor_akhir = std::numeric_limits<double>::quiet_NaN();
    bool sudah_dihitung = false;

    bool ikutRanking() const { return status == Status::VALID; }
};

#endif
