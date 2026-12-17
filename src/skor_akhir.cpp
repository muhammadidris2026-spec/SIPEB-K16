// src/skor_akhir.cpp
#include "skor_akhir.h"

#include <cmath>
#include <iomanip>
#include <limits>
#include <ostream>

#include "ranking.h"

bool hitungSkorAkhir(Candidate* c) {
    if (c == nullptr) {
        return false;
    }
    if (c->status != Status::VALID) {
        return false;
    }
    if (!std::isfinite(c->m1) || !std::isfinite(c->m2)) {
        return false;
    }
    c->skor_akhir = BOBOT_AKHIR_M1 * c->m1 + BOBOT_AKHIR_M2 * c->m2;
    c->sudah_dihitung = true;
    return true;
}

void resetSkor(DaftarTrip& daftar) {
    const double nan = std::numeric_limits<double>::quiet_NaN();
    for (Node* p = daftar.kepala(); p != nullptr; p = p->next) {
        Candidate* c = &p->data;
        c->skor_jarak = nan;
        c->skor_volume = nan;
        c->skor_kondisi = nan;
        c->skor_efisiensi = nan;
        c->skor_konsumsi100 = nan;
        c->skor_deviasi = nan;
        c->m1 = nan;
        c->m2 = nan;
        c->skor_akhir = nan;
        c->sudah_dihitung = false;
    }
}

HitungStatus hitungStatus(const DaftarTrip& daftar) {
    HitungStatus h;
    for (Node* p = daftar.kepala(); p != nullptr; p = p->next) {
        switch (p->data.status) {
            case Status::VALID: ++h.valid; break;
            case Status::DATA_INCOMPLETE: ++h.data_incomplete; break;
            case Status::INVALID: ++h.invalid; break;
        }
    }
    return h;
}

LaporanSkor hitungSemuaSkor(DaftarTrip& daftar, double target_km_per_liter) {
    JejakPanggilan jejak("hitungSemuaSkor");
    LaporanSkor lap;
    resetSkor(daftar);
    lap.m1 = hitungSemuaM1(daftar);
    lap.m2 = hitungSemuaM2(daftar, target_km_per_liter);
    for (Node* p = daftar.kepala(); p != nullptr; p = p->next) {
        if (p->data.status != Status::VALID) {
            ++lap.dilewati;
            continue;
        }
        if (hitungSkorAkhir(&p->data)) {
            ++lap.skor_akhir_dihitung;
        }
    }
    return lap;
}

void tampilkanHeaderSkenario(const DaftarTrip& daftar, double target_km_per_liter, std::ostream& out) {
    HitungStatus h = hitungStatus(daftar);
    out << "Skenario K16 | seed " << SEED_DATASET << " | target " << std::fixed << std::setprecision(1)
        << target_km_per_liter << " km/L (asumsi simulasi)\n"
        << "Record: " << daftar.jumlah() << " (VALID " << h.valid << ", DATA_INCOMPLETE "
        << h.data_incomplete << ", INVALID " << h.invalid << ")\n"
        << "Formula: S = 0.50*M1 + 0.50*M2 | M1 = 50% jarak + 30% volume + 20% kondisi"
        << " | M2 = 40% efisiensi + 40% konsumsi + 20% deviasi\n";
}

void tampilkanSkorKomponen(const DaftarTrip& daftar, std::ostream& out) {
    bool ada = false;
    for (Node* p = daftar.kepala(); p != nullptr; p = p->next) {
        const Candidate& c = p->data;
        if (c.status != Status::VALID || !c.sudah_dihitung) {
            continue;
        }
        if (!ada) {
            out << std::left << std::setw(10) << "id_trip" << std::right
                << std::setw(8) << "Jarak" << std::setw(8) << "Volume" << std::setw(8) << "Kondisi"
                << std::setw(8) << "Efis" << std::setw(8) << "Kons" << std::setw(8) << "Dev"
                << std::setw(8) << "M1" << std::setw(8) << "M2" << std::setw(8) << "S" << "\n";
            ada = true;
        }
        out << std::left << std::setw(10) << c.id_trip << std::right << std::fixed << std::setprecision(2)
            << std::setw(8) << c.skor_jarak << std::setw(8) << c.skor_volume << std::setw(8) << c.skor_kondisi
            << std::setw(8) << c.skor_efisiensi << std::setw(8) << c.skor_konsumsi100
            << std::setw(8) << c.skor_deviasi << std::setw(8) << c.m1 << std::setw(8) << c.m2
            << std::setw(8) << c.skor_akhir << "\n";
    }
    if (!ada) {
        out << "Belum ada skor: tidak ada record VALID yang sudah dihitung.\n";
    }
}

int tampilkanDitolak(const DaftarTrip& daftar, std::ostream& out) {
    int n = 0;
    for (Node* p = daftar.kepala(); p != nullptr; p = p->next) {
        const Candidate& c = p->data;
        if (c.status == Status::VALID) {
            continue;
        }
        if (n == 0) {
            out << "Tidak masuk ranking (tidak diberi skor):\n";
        }
        ++n;
        out << "  " << std::left << std::setw(10) << c.id_trip << std::setw(17) << statusKeTeks(c.status)
            << c.alasan_status << std::right << "\n";
    }
    if (n == 0) {
        out << "Semua record VALID; tidak ada yang dikecualikan.\n";
    }
    return n;
}
