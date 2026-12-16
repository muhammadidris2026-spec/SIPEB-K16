// src/skor.cpp
#include "skor.h"

#include <cmath>
#include <sstream>

#include "ranking.h"  // JejakPanggilan

// ------------------------------ Normalisasi --------------------------------

double normalisasiBenefit(double x, double min, double max) {
    if (max - min <= EPS_RENTANG) {
        return SKOR_NETRAL;
    }
    return 100.0 * (x - min) / (max - min);
}

double normalisasiCost(double x, double min, double max) {
    if (max - min <= EPS_RENTANG) {
        return SKOR_NETRAL;
    }
    return 100.0 * (max - x) / (max - min);
}

double batasi0sampai100(double x) {
    if (x < 0.0) return 0.0;
    if (x > 100.0) return 100.0;
    return x;
}

// ------------------------------ Indikator M1 -------------------------------

double skorJarak(const Candidate& c) {
    (void)c;  // jarak hanya konteks; nilai tidak memengaruhi skor (asumsi §6.1)
    return SKOR_NETRAL;
}

double hitungVeq(const Candidate& c) {
    // Aman dari pembagian nol: record VALID dijamin jarak_km > 0.
    return 100.0 * c.volume_liter / c.jarak_km;
}

bool skorKondisi(const std::string& kondisi, double& skor) {
    if (kondisi == "Lancar") { skor = 100.0; return true; }
    if (kondisi == "sedang") { skor = 75.0; return true; }
    if (kondisi == "padat")  { skor = 50.0; return true; }
    if (kondisi == "berat")  { skor = 25.0; return true; }
    return false;
}

std::vector<double> himpunanVolume(const Candidate& c,
                                   const std::vector<const Candidate*>& valid,
                                   bool& pakaiStratum) {
    std::vector<double> stratum;
    for (const Candidate* v : valid) {
        if (v != nullptr && v->kondisi == c.kondisi) {
            stratum.push_back(hitungVeq(*v));
        }
    }
    if (stratum.size() >= 2) {
        pakaiStratum = true;
        return stratum;
    }
    pakaiStratum = false;
    std::vector<double> semua;
    for (const Candidate* v : valid) {
        if (v != nullptr) {
            semua.push_back(hitungVeq(*v));
        }
    }
    return semua;
}

namespace {

void minMaks(const std::vector<double>& nilai, double& mn, double& mx) {
    mn = nilai[0];
    mx = nilai[0];
    for (std::size_t i = 1; i < nilai.size(); ++i) {
        if (nilai[i] < mn) mn = nilai[i];
        if (nilai[i] > mx) mx = nilai[i];
    }
}

}  // namespace

double skorVolume(const Candidate& c, const std::vector<const Candidate*>& valid) {
    bool pakaiStratum = false;
    std::vector<double> V = himpunanVolume(c, valid, pakaiStratum);
    if (V.empty()) {
        return SKOR_NETRAL;  // tidak ada pembanding; kasus ini tidak terjadi bila c ikut di `valid`
    }
    double mn, mx;
    minMaks(V, mn, mx);
    return batasi0sampai100(normalisasiCost(hitungVeq(c), mn, mx));
}

double agregasiM1(double sJarak, double sVolume, double sKondisi) {
    return (BOBOT_M1_JARAK / 100.0) * sJarak +
           (BOBOT_M1_VOLUME / 100.0) * sVolume +
           (BOBOT_M1_KONDISI / 100.0) * sKondisi;
}

// --------------------------- Proses seluruh list ---------------------------

LaporanM1 hitungSemuaM1(DaftarTrip& daftar) {
    JejakPanggilan jejak("hitungSemuaM1");
    LaporanM1 lap;

    std::vector<const Candidate*> valid;
    for (Node* p = daftar.kepala(); p != nullptr; p = p->next) {
        if (p->data.status == Status::VALID) {
            valid.push_back(&p->data);
        } else {
            ++lap.dilewati;
        }
    }

    // Catatan stratum: fallback dan max == min (sekali per kondisi).
    const char* kategori[] = {"Lancar", "sedang", "padat", "berat"};
    for (const char* k : kategori) {
        int n = 0;
        double mn = 0.0, mx = 0.0;
        for (const Candidate* v : valid) {
            if (v->kondisi == k) {
                double e = hitungVeq(*v);
                if (n == 0 || e < mn) mn = e;
                if (n == 0 || e > mx) mx = e;
                ++n;
            }
        }
        if (n == 1) {
            lap.catatan.push_back(std::string("volume kondisi ") + k +
                                  ": stratum hanya 1 record, dibandingkan dengan semua record VALID");
        } else if (n >= 2 && mx - mn <= EPS_RENTANG) {
            lap.catatan.push_back(std::string("volume kondisi ") + k +
                                  ": semua v_eq sama (max == min), skor volume = 50");
        }
    }

    for (Node* p = daftar.kepala(); p != nullptr; p = p->next) {
        Candidate& c = p->data;
        if (c.status != Status::VALID) {
            continue;  // non-VALID tidak diberi skor
        }
        double sKondisi = 0.0;
        if (!skorKondisi(c.kondisi, sKondisi)) {
            // Tidak terjadi untuk record VALID (validasi menolak kondisi tak dikenal).
            ++lap.dilewati;
            continue;
        }
        c.skor_jarak = skorJarak(c);
        c.skor_volume = skorVolume(c, valid);
        c.skor_kondisi = sKondisi;
        c.m1 = agregasiM1(c.skor_jarak, c.skor_volume, c.skor_kondisi);
        ++lap.dihitung;
    }
    return lap;
}
