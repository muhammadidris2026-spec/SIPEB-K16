// src/ranking.cpp
#include "ranking.h"

#include <cmath>
#include <iomanip>
#include <ostream>

// ---------------------------- Jejak call stack -----------------------------

std::ostream* JejakPanggilan::out_ = nullptr;
int JejakPanggilan::kedalaman_ = 0;

JejakPanggilan::JejakPanggilan(const char* namaFungsi) : nama_(namaFungsi) {
    if (out_ != nullptr) {
        *out_ << std::string(static_cast<std::size_t>(kedalaman_) * 2, ' ')
              << "-> masuk " << nama_ << "\n";
    }
    ++kedalaman_;
}

JejakPanggilan::~JejakPanggilan() {
    --kedalaman_;
    if (out_ != nullptr) {
        *out_ << std::string(static_cast<std::size_t>(kedalaman_) * 2, ' ')
              << "<- keluar " << nama_ << "\n";
    }
}

void JejakPanggilan::aktifkan(std::ostream* out) {
    out_ = out;
    kedalaman_ = 0;
}

// ------------------------------ Aturan urutan ------------------------------

bool lebihDulu(const Candidate& a, const Candidate& b) {
    if (std::fabs(a.skor_akhir - b.skor_akhir) > EPS_SKOR) {
        return a.skor_akhir > b.skor_akhir;     // 1) skor akhir menurun
    }
    if (std::fabs(a.m2 - b.m2) > EPS_SKOR) {
        return a.m2 > b.m2;                     // 2) M2 menurun
    }
    return a.id_trip < b.id_trip;               // 3) id menaik
}

// ------------------------------ Selection Sort -----------------------------

int cariIndeksTerbaik(const std::vector<Candidate>& data, int mulai, long& perbandingan) {
    JejakPanggilan jejak("cariIndeksTerbaik");
    int terbaik = mulai;
    int n = static_cast<int>(data.size());
    for (int j = mulai + 1; j < n; ++j) {
        ++perbandingan;
        if (lebihDulu(data[j], data[terbaik])) {
            terbaik = j;
        }
    }
    return terbaik;
}

long urutkanRanking(std::vector<Candidate>& data) {
    JejakPanggilan jejak("urutkanRanking");
    long perbandingan = 0;
    int n = static_cast<int>(data.size());
    for (int i = 0; i < n - 1; ++i) {
        int terbaik = cariIndeksTerbaik(data, i, perbandingan);
        if (terbaik != i) {
            // Tukar seluruh record secara manual.
            Candidate sementara = data[i];
            data[i] = data[terbaik];
            data[terbaik] = sementara;
        }
    }
    return perbandingan;
}

std::vector<Candidate> bangunRanking(const DaftarTrip& daftar) {
    JejakPanggilan jejak("bangunRanking");
    std::vector<Candidate> hasil;
    for (Node* p = daftar.kepala(); p != nullptr; p = p->next) {
        if (p->data.ikutRanking()) {
            hasil.push_back(p->data);
        }
    }
    urutkanRanking(hasil);
    return hasil;
}

void tampilkanRanking(const DaftarTrip& daftar, std::ostream& out) {
    JejakPanggilan jejak("tampilkanRanking");
    std::vector<Candidate> r = bangunRanking(daftar);
    if (r.empty()) {
        out << "Ranking kosong: tidak ada record VALID.\n";
        return;
    }
    out << std::right << std::setw(4) << "No" << "  " << std::left << std::setw(10) << "id_trip"
        << std::right << std::setw(9) << "M1" << std::setw(9) << "M2" << std::setw(9) << "S" << "\n";
    for (std::size_t i = 0; i < r.size(); ++i) {
        const Candidate& c = r[i];
        out << std::right << std::setw(4) << (i + 1) << "  " << std::left << std::setw(10) << c.id_trip
            << std::right << std::fixed << std::setprecision(2)
            << std::setw(9) << c.m1 << std::setw(9) << c.m2 << std::setw(9) << c.skor_akhir;
        if (!c.sudah_dihitung) {
            out << "  (skor belum dihitung)";
        }
        out << "\n";
    }
}

// ------------------------------ Linear Search ------------------------------

int cariIdLinear(const std::vector<Candidate>& data, const std::string& id_trip) {
    int n = static_cast<int>(data.size());
    for (int i = 0; i < n; ++i) {
        if (data[i].id_trip == id_trip) {
            return i;           // berhenti di kecocokan pertama
        }
    }
    return -1;                  // seluruh data sudah diperiksa
}

std::vector<Node*> cariKondisiLinear(const DaftarTrip& daftar, const std::string& kondisi) {
    std::vector<Node*> cocok;
    for (Node* p = daftar.kepala(); p != nullptr; p = p->next) {
        if (p->data.kondisi == kondisi) {
            cocok.push_back(p);
        }
    }
    return cocok;
}
