// tools/validator.cpp
// Tahap 11: validator data, statistik deskriptif, cek normalisasi, dan
// analisis sensitivitas WHAT-IF untuk dataset K16.
//
// Pemakaian: ./build/validator [path.csv] [--laporan docs/validation_report.md]
//   Tanpa --laporan hanya mencetak ringkasan. Exit code 0 bila semua cek
//   validasi PASS, 1 bila ada yang FAIL.
//
// Bobot baseline TIDAK diubah. Skenario WHAT-IF dihitung pada salinan skor
// indikator dengan bobot alternatif, lalu dibandingkan dengan baseline.

#include <cmath>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

#include "candidate.h"
#include "csv_loader.h"
#include "linked_list.h"
#include "ranking.h"
#include "skor.h"
#include "skor_akhir.h"
#include "validasi.h"

namespace {

// ----------------------------- pencatat cek --------------------------------
struct Cek {
    std::string nama;
    bool lulus;
    std::string detail;
};
std::vector<Cek> g_cek;

void cek(const std::string& nama, bool lulus, const std::string& detail) {
    g_cek.push_back({nama, lulus, detail});
    std::cout << (lulus ? "[PASS] " : "[FAIL] ") << nama << " - " << detail << "\n";
}

std::string f(double v, int d = 2) {
    if (std::isnan(v)) return "NaN";
    std::ostringstream ss;
    ss << std::fixed << std::setprecision(d) << v;
    return ss.str();
}

// ------------------------------ statistik ----------------------------------
// Urutkan salinan nilai dengan insertion sort manual (n kecil, tanpa std::sort).
std::vector<double> urutNaik(std::vector<double> v) {
    for (std::size_t i = 1; i < v.size(); ++i) {
        double kunci = v[i];
        std::size_t j = i;
        while (j > 0 && v[j - 1] > kunci) {
            v[j] = v[j - 1];
            --j;
        }
        v[j] = kunci;
    }
    return v;
}

struct Ringkas {
    double min = NAN, max = NAN, mean = NAN, median = NAN, q1 = NAN, q3 = NAN, sd = NAN;
    int n = 0;
};

double kuantil(const std::vector<double>& urut, double p) {
    // Interpolasi linear (metode R-7).
    double h = (urut.size() - 1) * p;
    std::size_t lo = static_cast<std::size_t>(std::floor(h));
    std::size_t hi = lo + 1 < urut.size() ? lo + 1 : lo;
    return urut[lo] + (h - lo) * (urut[hi] - urut[lo]);
}

Ringkas ringkas(const std::vector<double>& v) {
    Ringkas r;
    r.n = static_cast<int>(v.size());
    if (v.empty()) return r;
    std::vector<double> u = urutNaik(v);
    r.min = u.front();
    r.max = u.back();
    double s = 0;
    for (double x : v) s += x;
    r.mean = s / v.size();
    double ss = 0;
    for (double x : v) ss += (x - r.mean) * (x - r.mean);
    r.sd = v.size() > 1 ? std::sqrt(ss / (v.size() - 1)) : 0.0;
    r.median = kuantil(u, 0.5);
    r.q1 = kuantil(u, 0.25);
    r.q3 = kuantil(u, 0.75);
    return r;
}

double pearson(const std::vector<double>& x, const std::vector<double>& y) {
    double n = static_cast<double>(x.size()), sx = 0, sy = 0, sxx = 0, syy = 0, sxy = 0;
    for (std::size_t i = 0; i < x.size(); ++i) {
        sx += x[i]; sy += y[i]; sxx += x[i] * x[i]; syy += y[i] * y[i]; sxy += x[i] * y[i];
    }
    double pembagi = std::sqrt((n * sxx - sx * sx) * (n * syy - sy * sy));
    return pembagi > 0 ? (n * sxy - sx * sy) / pembagi : NAN;
}

// --------------------------- skenario WHAT-IF ------------------------------
struct Bobot {
    std::string nama;
    double m1_jarak, m1_volume, m1_kondisi;      // persen, total 100
    double m2_efisiensi, m2_konsumsi, m2_deviasi; // persen, total 100
    double akhir_m1, akhir_m2;                    // total 1.0
};

struct HasilSkenario {
    std::string nama;
    std::vector<std::string> urutan;  // id dari peringkat 1
    double spearman = NAN;
    int berubah = 0;
    int geser_maks = 0;
};

std::vector<std::string> rankingDenganBobot(const std::vector<Candidate>& basis, const Bobot& b) {
    std::vector<Candidate> v = basis;  // salinan: baseline tidak disentuh
    for (Candidate& c : v) {
        c.m1 = (b.m1_jarak * c.skor_jarak + b.m1_volume * c.skor_volume + b.m1_kondisi * c.skor_kondisi) / 100.0;
        c.m2 = (b.m2_efisiensi * c.skor_efisiensi + b.m2_konsumsi * c.skor_konsumsi100 +
                b.m2_deviasi * c.skor_deviasi) / 100.0;
        c.skor_akhir = b.akhir_m1 * c.m1 + b.akhir_m2 * c.m2;
    }
    urutkanRanking(v);  // Selection Sort manual, tie-break sama dengan baseline
    std::vector<std::string> ids;
    for (const Candidate& c : v) ids.push_back(c.id_trip);
    return ids;
}

int posisi(const std::vector<std::string>& ids, const std::string& id) {
    for (std::size_t i = 0; i < ids.size(); ++i) {
        if (ids[i] == id) return static_cast<int>(i);
    }
    return -1;
}

HasilSkenario bandingkan(const std::string& nama, const std::vector<std::string>& dasar,
                         const std::vector<std::string>& alt) {
    HasilSkenario h;
    h.nama = nama;
    h.urutan = alt;
    double sumd2 = 0;
    int n = static_cast<int>(dasar.size());
    for (int i = 0; i < n; ++i) {
        int j = posisi(alt, dasar[i]);
        int d = j - i;
        if (d != 0) ++h.berubah;
        if (std::abs(d) > h.geser_maks) h.geser_maks = std::abs(d);
        sumd2 += static_cast<double>(d) * d;
    }
    h.spearman = n > 1 ? 1.0 - 6.0 * sumd2 / (static_cast<double>(n) * (static_cast<double>(n) * n - 1)) : NAN;
    return h;
}

std::string top(const std::vector<std::string>& ids, int k) {
    std::string s;
    for (int i = 0; i < k && i < static_cast<int>(ids.size()); ++i) {
        if (i) s += ", ";
        s += ids[i];
    }
    return s;
}

}  // namespace

int main(int argc, char* argv[]) {
    std::string path = "data/dataset_synthetic.csv";
    std::string laporan;
    for (int i = 1; i < argc; ++i) {
        std::string a = argv[i];
        if (a == "--laporan" && i + 1 < argc) {
            laporan = argv[++i];
        } else {
            path = a;
        }
    }
    std::cout << "== Validator K16: " << path << " ==\n";

    // ===================== 1. Validasi struktur mentah =====================
    std::ifstream in(path);
    if (!in) {
        cek("File terbuka", false, "tidak bisa membuka " + path);
        return 1;
    }
    std::string baris;
    std::getline(in, baris);
    if (!baris.empty() && baris.back() == '\r') baris.pop_back();
    const std::string HEADER = "id_trip,jarak_km,volume_liter,kondisi,data_origin,seed";
    cek("Header persis", baris == HEADER, baris == HEADER ? HEADER : "ditemukan: " + baris);

    int nBaris = 0, kolomSalah = 0, originSalah = 0, seedSalah = 0, tipeSalah = 0, desimalSalah = 0;
    std::vector<std::vector<std::string>> mentah;
    while (std::getline(in, baris)) {
        if (!baris.empty() && baris.back() == '\r') baris.pop_back();
        if (baris.empty()) continue;
        ++nBaris;
        std::vector<std::string> k;
        if (!pecahCsvKetat(baris, k) || k.size() != 6) {
            ++kolomSalah;
            continue;
        }
        mentah.push_back(k);
        double x;
        if (!parseAngka(k[1], x) || !parseAngka(k[2], x)) ++tipeSalah;
        if (k[4] != "SYNTHETIC") ++originSalah;
        if (k[5] != "42") ++seedSalah;
        // Format desimal sesuai generator: jarak 1 desimal, volume 2 desimal.
        std::size_t t1 = k[1].find('.'), t2 = k[2].find('.');
        if (t1 == std::string::npos || k[1].size() - t1 - 1 != 1 || t2 == std::string::npos ||
            k[2].size() - t2 - 1 != 2) {
            ++desimalSalah;
        }
    }
    cek("Tepat 30 record", nBaris == 30, std::to_string(nBaris) + " baris data");
    cek("Jumlah kolom 6 di setiap baris", kolomSalah == 0, std::to_string(kolomSalah) + " baris salah");
    cek("Tipe numerik jarak & volume", tipeSalah == 0, std::to_string(tipeSalah) + " baris bukan angka");
    cek("Format desimal (jarak 1, volume 2 desimal)", desimalSalah == 0, std::to_string(desimalSalah) + " baris beda format");
    cek("data_origin = SYNTHETIC", originSalah == 0, std::to_string(originSalah) + " baris lain");
    cek("seed = 42", seedSalah == 0, std::to_string(seedSalah) + " baris lain");

    // ===================== 2. Validasi semantik lewat modul proyek =====================
    DaftarTrip d;
    LaporanMuat lm = muatCsv(path, d);
    int unikSalah = 0, formatSalah = 0;
    for (Node* p = d.kepala(); p != nullptr; p = p->next) {
        if (!formatIdValid(p->data.id_trip)) ++formatSalah;
        for (Node* q = p->next; q != nullptr; q = q->next) {
            if (q->data.id_trip == p->data.id_trip) ++unikSalah;
        }
    }
    cek("ID unik", unikSalah == 0 && lm.ditolak == 0,
        std::to_string(unikSalah) + " duplikat di list, " + std::to_string(lm.ditolak) + " baris ditolak loader");
    cek("Format ID TRIP-NNN", formatSalah == 0, std::to_string(formatSalah) + " salah");
    int diluar = 0, katSalah = 0;
    for (Node* p = d.kepala(); p != nullptr; p = p->next) {
        const Candidate& c = p->data;
        if (!(c.jarak_km > 0 && c.jarak_km <= BATAS_JARAK_MAX && c.volume_liter > 0 && c.volume_liter <= BATAS_VOLUME_MAX)) {
            ++diluar;
        }
        if (!kondisiDikenal(c.kondisi)) ++katSalah;
    }
    cek("Rentang jarak (0,1000] dan volume (0,200]", diluar == 0, std::to_string(diluar) + " di luar rentang");
    cek("Kategori kondisi dikenal", katSalah == 0, std::to_string(katSalah) + " tidak dikenal");
    cek("Status semua VALID", lm.valid == d.jumlah() && d.jumlah() > 0,
        std::to_string(lm.valid) + " VALID, " + std::to_string(lm.data_incomplete) + " DATA_INCOMPLETE, " +
            std::to_string(lm.invalid) + " INVALID");

    if (lm.valid < 2) {
        std::cout << "Kurang dari 2 record VALID; statistik dan WHAT-IF dilewati.\n";
        return 1;
    }

    // ===================== 3. Konsistensi turunan & unit =====================
    LaporanSkor ls = hitungSemuaSkor(d);
    std::vector<double> jarak, volume, efis, kons, dev, m1, m2, s, sKondisi, sVolume, sKonsumsi;
    int unitSalah = 0, nolPembagi = 0;
    for (Node* p = d.kepala(); p != nullptr; p = p->next) {
        const Candidate& c = p->data;
        if (c.status != Status::VALID) continue;
        double e = hitungEfisiensi(c.jarak_km, c.volume_liter);
        double k = hitungKonsumsi100(c.jarak_km, c.volume_liter);
        double dv = hitungDeviasi(e, TARGET_KM_PER_LITER);
        if (!std::isfinite(e) || !std::isfinite(k)) ++nolPembagi;
        // e (km/L) x k (L/100 km) harus tepat 100: memastikan dua turunan memakai unit yang sama.
        if (std::fabs(e * k - 100.0) > 1e-9) ++unitSalah;
        jarak.push_back(c.jarak_km);
        volume.push_back(c.volume_liter);
        efis.push_back(e);
        kons.push_back(k);
        dev.push_back(dv);
        m1.push_back(c.m1);
        m2.push_back(c.m2);
        s.push_back(c.skor_akhir);
        sKondisi.push_back(c.skor_kondisi);
        sVolume.push_back(c.skor_volume);
        sKonsumsi.push_back(c.skor_konsumsi100);
    }
    cek("Tanpa pembagian nol pada turunan", nolPembagi == 0, std::to_string(nolPembagi) + " record NaN");
    cek("Konsistensi unit: km/L x L/100km = 100", unitSalah == 0, std::to_string(unitSalah) + " record tidak konsisten");
    Ringkas rE = ringkas(efis);
    cek("Efisiensi dalam batas generator [4,22] (toleransi pembulatan)", rE.min >= 3.9 && rE.max <= 22.5,
        f(rE.min) + "-" + f(rE.max) + " km/L");

    // ===================== 4. Normalisasi =====================
    struct Ind { const char* nama; double Candidate::*f; };
    const Ind ind[] = {{"skor_jarak", &Candidate::skor_jarak},       {"skor_volume", &Candidate::skor_volume},
                       {"skor_kondisi", &Candidate::skor_kondisi},   {"skor_efisiensi", &Candidate::skor_efisiensi},
                       {"skor_konsumsi100", &Candidate::skor_konsumsi100}, {"skor_deviasi", &Candidate::skor_deviasi}};
    std::ostringstream tabelNorm;
    bool semuaRentang = true;
    for (const Ind& x : ind) {
        int n0 = 0, n100 = 0, luar = 0;
        double mn = 1e9, mx = -1e9;
        for (Node* p = d.kepala(); p != nullptr; p = p->next) {
            double v = p->data.*(x.f);
            if (v < mn) mn = v;
            if (v > mx) mx = v;
            if (std::fabs(v) < 1e-9) ++n0;
            if (std::fabs(v - 100) < 1e-9) ++n100;
            if (v < -1e-9 || v > 100 + 1e-9) ++luar;
        }
        if (luar) semuaRentang = false;
        tabelNorm << "| " << x.nama << " | " << f(mn) << " | " << f(mx) << " | " << n0 << " | " << n100 << " | " << luar
                  << " |\n";
    }
    cek("Semua skor indikator dalam [0,100]", semuaRentang, semuaRentang ? "ya" : "ada di luar rentang");
    std::vector<std::string> catatanNorm = ls.m1.catatan;
    for (const std::string& c : ls.m2.catatan) catatanNorm.push_back(c);

    // ===================== 5. Outlier (aturan Tukey 1.5 IQR) =====================
    auto outlier = [&](const std::vector<double>& v, const Ringkas& r) {
        double lo = r.q1 - 1.5 * (r.q3 - r.q1), hi = r.q3 + 1.5 * (r.q3 - r.q1);
        std::string ids;
        std::size_t i = 0;
        for (Node* p = d.kepala(); p != nullptr && i < v.size(); p = p->next) {
            if (p->data.status != Status::VALID) continue;  // vektor statistik hanya berisi VALID
            if (v[i] < lo || v[i] > hi) {
                if (!ids.empty()) ids += ", ";
                ids += p->data.id_trip + " (" + f(v[i]) + ")";
            }
            ++i;
        }
        return std::make_pair(f(lo) + " – " + f(hi), ids.empty() ? std::string("tidak ada") : ids);
    };
    Ringkas rJ = ringkas(jarak), rV = ringkas(volume), rK = ringkas(kons), rD = ringkas(dev);
    Ringkas rM1 = ringkas(m1), rM2 = ringkas(m2), rS = ringkas(s);
    auto oJ = outlier(jarak, rJ), oV = outlier(volume, rV), oE = outlier(efis, rE);

    // ===================== 6. Hubungan variabel (karakteristik sintetis) =====================
    const char* namaK[] = {"Lancar", "sedang", "padat", "berat"};
    int frek[4] = {0, 0, 0, 0};
    double rataE[4] = {0, 0, 0, 0}, rataJ[4] = {0, 0, 0, 0};
    for (Node* p = d.kepala(); p != nullptr; p = p->next) {
        for (int k = 0; k < 4; ++k) {
            if (p->data.kondisi == namaK[k]) {
                ++frek[k];
                rataE[k] += p->data.jarak_km / p->data.volume_liter;
                rataJ[k] += p->data.jarak_km;
            }
        }
    }
    for (int k = 0; k < 4; ++k) {
        if (frek[k]) {
            rataE[k] /= frek[k];
            rataJ[k] /= frek[k];
        }
    }
    double rJV = pearson(jarak, volume);
    double rKondisiE = pearson(sKondisi, efis);
    double rVolKons = pearson(sVolume, sKonsumsi);
    double rM1M2 = pearson(m1, m2);

    // ===================== 7. Sensitivitas WHAT-IF =====================
    std::vector<Candidate> basis;
    for (Node* p = d.kepala(); p != nullptr; p = p->next) {
        if (p->data.status == Status::VALID) basis.push_back(p->data);  // WHAT-IF hanya untuk record VALID
    }
    const Bobot BASELINE = {"Baseline (data dictionary)", 50, 30, 20, 40, 40, 20, 0.5, 0.5};
    std::vector<std::string> dasar = rankingDenganBobot(basis, BASELINE);
    // Cek: ranking hasil bobot baseline di sini harus sama dengan ranking resmi aplikasi.
    std::vector<Candidate> resmi = bangunRanking(d);
    bool samaResmi = resmi.size() == dasar.size();
    for (std::size_t i = 0; samaResmi && i < resmi.size(); ++i) samaResmi = resmi[i].id_trip == dasar[i];
    cek("Rekonstruksi baseline WHAT-IF = ranking aplikasi", samaResmi, samaResmi ? "identik" : "berbeda");

    const Bobot skenario[] = {
        {"W1: akhir 0.30 M1 + 0.70 M2", 50, 30, 20, 40, 40, 20, 0.3, 0.7},
        {"W2: akhir 0.70 M1 + 0.30 M2", 50, 30, 20, 40, 40, 20, 0.7, 0.3},
        {"W3: M1 tanpa jarak konstan (volume 60, kondisi 40)", 0, 60, 40, 40, 40, 20, 0.5, 0.5},
        {"W4: M1 kondisi dominan (jarak 20, volume 20, kondisi 60)", 20, 20, 60, 40, 40, 20, 0.5, 0.5},
        {"W5: M2 bobot rata 33.3/33.3/33.3", 50, 30, 20, 100.0 / 3, 100.0 / 3, 100.0 / 3, 0.5, 0.5},
        {"W6: M2 deviasi dominan (20/20/60)", 50, 30, 20, 20, 20, 60, 0.5, 0.5},
    };
    std::vector<HasilSkenario> hasil;
    for (const Bobot& b : skenario) hasil.push_back(bandingkan(b.nama, dasar, rankingDenganBobot(basis, b)));

    // Skenario target km/L (asumsi §6.3) dihitung ulang pada list terpisah.
    const double targetAlt[] = {10.0, 14.0};
    for (double t : targetAlt) {
        DaftarTrip dt;
        muatCsv(path, dt);
        hitungSemuaM1(dt);
        hitungSemuaM2(dt, t);
        std::vector<Candidate> v;
        for (Node* p = dt.kepala(); p != nullptr; p = p->next) {
            if (p->data.status != Status::VALID) continue;
            p->data.skor_akhir = 0.5 * p->data.m1 + 0.5 * p->data.m2;
            p->data.sudah_dihitung = true;
            v.push_back(p->data);
        }
        urutkanRanking(v);
        std::vector<std::string> ids;
        for (const Candidate& c : v) ids.push_back(c.id_trip);
        hasil.push_back(bandingkan("T" + f(t, 0) + ": target " + f(t, 1) + " km/L (bobot baseline)", dasar, ids));
    }
    double rhoMin = 1.0;
    std::string rhoMinNama;
    for (const HasilSkenario& h : hasil) {
        std::cout << "[WHAT-IF] " << h.nama << " | Spearman " << f(h.spearman, 3) << " | " << h.berubah
                  << " berubah | geser maks " << h.geser_maks << " | top3 " << top(h.urutan, 3) << "\n";
        if (h.spearman < rhoMin) {
            rhoMin = h.spearman;
            rhoMinNama = h.nama;
        }
    }

    int lulus = 0;
    for (const Cek& c : g_cek) {
        if (c.lulus) ++lulus;
    }
    int gagal = static_cast<int>(g_cek.size()) - lulus;
    std::cout << "\nRingkasan validasi: " << lulus << " PASS, " << gagal << " FAIL\n";

    // ===================== 8. Laporan =====================
    if (!laporan.empty()) {
        std::ofstream md(laporan);
        auto barisStat = [&](const char* nama, const char* satuan, const Ringkas& r, int dd) {
            md << "| " << nama << " | " << satuan << " | " << f(r.min, dd) << " | " << f(r.max, dd) << " | "
               << f(r.mean, dd) << " | " << f(r.median, dd) << " | " << f(r.sd, dd) << " |\n";
        };
        md << "# Laporan validasi data dan sensitivitas — K16\n\n"
           << "> Dibuat otomatis oleh `tools/validator.cpp` (`make validate`) dari `" << path << "`. Semua angka di bawah\n"
           << "> adalah keluaran program pada run ini. Data **sintetis** (seed 42); hasil ini **bukan** bukti empiris,\n"
           << "> bukan klaim fairness, diagnosis, keselamatan, atau standar profesional.\n\n"
           << "## 1. Ringkasan\n\n"
           << "- Cek validasi: **" << lulus << " PASS, " << gagal << " FAIL**.\n"
           << "- Record: " << d.jumlah() << " (VALID " << lm.valid << ", DATA_INCOMPLETE " << lm.data_incomplete
           << ", INVALID " << lm.invalid << ").\n"
           << "- Target efisiensi baseline: " << f(TARGET_KM_PER_LITER, 1) << " km/L (asumsi simulasi, PROJECT_SPEC §6.3).\n"
           << "- Bobot baseline tidak diubah: M1 50/30/20, M2 40/40/20, S = 0.50·M1 + 0.50·M2.\n\n"
           << "## 2. Hasil cek validasi\n\n| Cek | Status | Detail |\n|---|---|---|\n";
        for (const Cek& c : g_cek) {
            md << "| " << c.nama << " | " << (c.lulus ? "PASS" : "**FAIL**") << " | " << c.detail << " |\n";
        }
        md << "\n## 3. Statistik deskriptif\n\n| Variabel | Satuan | Min | Max | Mean | Median | SD |\n|---|---|---:|---:|---:|---:|---:|\n";
        barisStat("Jarak tempuh", "km", rJ, 2);
        barisStat("Volume bahan bakar", "liter", rV, 2);
        barisStat("Efisiensi (turunan)", "km/L", rE, 2);
        barisStat("Konsumsi per 100 km (turunan)", "L/100 km", rK, 2);
        barisStat("Deviasi dari target (turunan)", "%", rD, 2);
        md << "\nFrekuensi kategori kondisi:\n\n| Kondisi | Jumlah | Rata-rata jarak (km) | Rata-rata km/L |\n|---|---:|---:|---:|\n";
        for (int k = 0; k < 4; ++k) {
            md << "| " << namaK[k] << " | " << frek[k] << " | " << f(rataJ[k]) << " | " << f(rataE[k]) << " |\n";
        }
        md << "\nRingkasan skor (record VALID):\n\n| Skor | Min | Max | Mean | Median | SD |\n|---|---:|---:|---:|---:|---:|\n"
           << "| M1 | " << f(rM1.min) << " | " << f(rM1.max) << " | " << f(rM1.mean) << " | " << f(rM1.median) << " | " << f(rM1.sd) << " |\n"
           << "| M2 | " << f(rM2.min) << " | " << f(rM2.max) << " | " << f(rM2.mean) << " | " << f(rM2.median) << " | " << f(rM2.sd) << " |\n"
           << "| S (final) | " << f(rS.min) << " | " << f(rS.max) << " | " << f(rS.mean) << " | " << f(rS.median) << " | " << f(rS.sd) << " |\n";

        md << "\n## 4. Hubungan variabel — karakteristik data sintetis\n\n"
           << "Hubungan ini **sengaja dibangun oleh generator** (`tools/generate_data.cpp`), jadi bukan temuan empiris\n"
           << "dan bukan hubungan sebab-akibat.\n\n| Hubungan | Hasil | Asal di generator |\n|---|---|---|\n"
           << "| Korelasi Pearson jarak – volume | r = " << f(rJV, 3)
           << " | volume = jarak / efisiensi |\n"
           << "| Rata-rata km/L per kondisi | Lancar " << f(rataE[0]) << ", sedang " << f(rataE[1]) << ", padat " << f(rataE[2])
           << ", berat " << f(rataE[3]) << " | efisiensi dasar 14 / 12 / 9.5 / 7.5 km/L + derau normal |\n"
           << "| Korelasi skor_kondisi – km/L | r = " << f(rKondisiE, 3) << " | efisiensi dasar dipilih per kondisi |\n"
           << "| Korelasi skor_volume (M1) – skor_konsumsi100 (M2) | r = " << f(rVolKons, 3)
           << " | keduanya berasal dari liter/100 km (risiko di PROJECT_SPEC §6.2) |\n"
           << "| Korelasi M1 – M2 | r = " << f(rM1M2, 3) << " | akibat dua baris di atas |\n"
           << "| Kasus seri TRIP-006 / TRIP-030 | jarak & volume identik | disalin sengaja untuk uji tie-break |\n";

        md << "\n## 5. Normalisasi, pembagian nol, outlier, unit\n\n"
           << "| Indikator | Min | Max | Jumlah = 0 | Jumlah = 100 | Di luar [0,100] |\n|---|---:|---:|---:|---:|---:|\n"
           << tabelNorm.str()
           << "\nCatatan normalisasi dari program (max == min, fallback stratum):\n\n";
        if (catatanNorm.empty()) {
            md << "- Tidak ada indikator dengan max == min pada data ini.\n";
        }
        for (const std::string& c : catatanNorm) md << "- " << c << "\n";
        md << "- `skor_jarak` bernilai 50 untuk semua record karena asumsi DESCRIPTIVE §6.1 (konstan, bukan max == min).\n"
           << "\nPembagian nol: " << (nolPembagi == 0 ? "tidak terjadi" : std::to_string(nolPembagi) + " record")
           << ". Validasi menolak jarak/volume ≤ 0 sebelum rumus dihitung, dan fungsi turunan mengembalikan NaN bila pembagi ≤ 0 (diuji di tahap 07 dan 10).\n\n"
           << "Konsistensi unit: km/L × L/100 km = 100 untuk " << (static_cast<int>(efis.size()) - unitSalah) << " dari "
           << efis.size() << " record.\n\n"
           << "Outlier (aturan Tukey, di luar Q1 − 1.5·IQR sampai Q3 + 1.5·IQR):\n\n| Variabel | Batas | Record di luar batas |\n|---|---|---|\n"
           << "| Jarak (km) | " << oJ.first << " | " << oJ.second << " |\n"
           << "| Volume (L) | " << oV.first << " | " << oV.second << " |\n"
           << "| Efisiensi (km/L) | " << oE.first << " | " << oE.second << " |\n"
           << "\nOutlier tidak dihapus: semuanya VALID di dalam batas simulasi §7 dan berasal dari profil kondisi yang berbeda.\n";

        md << "\n## 6. Analisis sensitivitas (WHAT-IF)\n\n"
           << "Skenario dihitung pada **salinan** skor indikator. Bobot baseline di `src/skor.h` dan `src/skor_akhir.h` tidak\n"
           << "diubah. Ranking tiap skenario memakai Selection Sort manual yang sama (tie-break S ↓, M2 ↓, id ↑).\n"
           << "Spearman ρ = 1 berarti urutan sama persis dengan baseline.\n\n"
           << "Baseline top-5: " << top(dasar, 5) << ".\n\n"
           << "| Skenario | Spearman ρ | Record berubah posisi | Geser maks | Top-3 |\n|---|---:|---:|---:|---|\n";
        for (const HasilSkenario& h : hasil) {
            md << "| " << h.nama << " | " << f(h.spearman, 3) << " | " << h.berubah << " | " << h.geser_maks << " | "
               << top(h.urutan, 3) << " |\n";
        }

        md << "\n## 7. Temuan\n\n"
           << "1. Dataset lolos " << lulus << " dari " << g_cek.size() << " cek struktur, tipe, rentang, kategori, status, dan konsistensi turunan.\n"
           << "2. Ranking paling peka di skenario \"" << rhoMinNama << "\" (ρ = " << f(rhoMin, 3)
           << "). Skenario lain memberi ρ yang lebih tinggi; lihat tabel §6.\n"
           << "3. Skenario W3 (bobot jarak dipindah) hanya mengubah urutan lewat volume dan kondisi, karena skor jarak konstan 50 "
           << "tidak membedakan record. Bobot jarak 50% di baseline memberi tambahan tetap 25 poin pada M1.\n"
           << "4. skor_volume (M1) dan skor_konsumsi100 (M2) berkorelasi r = " << f(rVolKons, 3)
           << ". Keduanya berasal dari liter/100 km, jadi informasi konsumsi ikut terhitung di dua modul. Korelasinya "
           << "tidak mendekati 1 karena skor_volume dinormalisasi per stratum kondisi, sedangkan skor_konsumsi100 di seluruh data.\n"
           << "5. Pola kondisi → km/L dan jarak → volume adalah hasil rancangan generator, bukan bukti tentang kendaraan nyata.\n";

        md << "\n## 8. Keterbatasan\n\n"
           << "- Data sintetis 30 record dengan satu seed; statistik tidak mewakili populasi apa pun.\n"
           << "- Normalisasi min–maks bergantung pada isi dataset; menambah atau menghapus satu record dapat mengubah skor record lain.\n"
           << "- Target 12 km/L, batas 1000 km / 200 L, skor jarak 50, dan proksi v_eq adalah asumsi simulasi (PROJECT_SPEC §6–7).\n"
           << "- Outlier dihitung dengan aturan Tukey pada n = 30; aturan lain dapat memberi hasil berbeda.\n"
           << "- Tidak ada klaim validitas empiris, fairness, diagnosis, keamanan, atau kepatuhan standar profesional.\n";

        md << "\n## 9. Rekomendasi\n\n"
           << "- Pertahankan bobot baseline sesuai data dictionary; gunakan skenario WHAT-IF hanya sebagai bahan diskusi.\n"
           << "- Bila dosen/kelompok ingin jarak berpengaruh, rumus DESCRIPTIVE perlu disepakati dulu (asumsi §6.1), bukan diubah diam-diam.\n"
           << "- Dokumentasikan korelasi skor_volume – skor_konsumsi100 di laporan akhir sebagai keterbatasan rancangan indikator.\n"
           << "- Jalankan ulang `make validate` setiap kali dataset atau asumsi berubah.\n";
        md.close();
        std::cout << "Laporan ditulis: " << laporan << "\n";
    }
    return gagal == 0 ? 0 : 1;
}
