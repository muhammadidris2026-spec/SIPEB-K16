// tools/generate_data.cpp
// Generator dataset sintetis K16 - Pemantauan Efisiensi Bahan Bakar.
// C++17, hanya standard library.
//
// Kompilasi : g++ -std=c++17 -Wall -Wextra -pedantic tools/generate_data.cpp -o generate_data
// Jalankan  : ./generate_data [seed] [file_output]
//             default seed = 42, default output = data/dataset_synthetic.csv
//
// Semua data FIKTIF (data_origin=SYNTHETIC). Hubungan antarvariabel dibangun
// sebagai skenario simulasi, bukan bukti empiris atau kausal.

#include <cmath>
#include <cstdint>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <random>
#include <sstream>
#include <string>
#include <vector>

namespace {

const int JUMLAH_RECORD = 30;
const std::uint32_t SEED_DEFAULT = 42;
const double BATAS_JARAK_MAX = 1000.0;   // batas simulasi PROJECT_SPEC.md §7
const double BATAS_VOLUME_MAX = 200.0;   // batas simulasi PROJECT_SPEC.md §7
const std::string DATA_ORIGIN = "SYNTHETIC";

// Profil skenario per kondisi perjalanan (asumsi simulasi, bukan data nyata).
struct ProfilKondisi {
    std::string nama;      // ejaan persis sesuai PROJECT_SPEC.md §7
    int kuota;             // jumlah record dengan kondisi ini (total 30)
    double jarak_min;      // km
    double jarak_max;      // km
    double efisiensi_dasar; // km/liter rata-rata skenario
};

const ProfilKondisi PROFIL[] = {
    {"Lancar", 10, 40.0, 180.0, 14.0},
    {"sedang", 9, 20.0, 120.0, 12.0},
    {"padat", 6, 8.0, 60.0, 9.5},
    {"berat", 5, 5.0, 40.0, 7.5},
};
const int JUMLAH_PROFIL = 4;

struct Record {
    std::string id_trip;
    double jarak_km;
    double volume_liter;
    std::string kondisi;
};

// Uniform [0,1) dari keluaran mentah mt19937.
// Tidak memakai std::uniform_real_distribution karena hasilnya bisa berbeda
// antar-implementasi library; mt19937 sendiri dijamin sama di semua platform.
double uniform01(std::mt19937& gen) {
    return static_cast<double>(gen()) / 4294967296.0;  // 2^32
}

double uniformAntara(std::mt19937& gen, double a, double b) {
    return a + (b - a) * uniform01(gen);
}

// Normal baku dengan metode Box-Muller (deterministik untuk seed yang sama).
double normalBaku(std::mt19937& gen) {
    double u1 = uniform01(gen);
    double u2 = uniform01(gen);
    if (u1 < 1e-12) {
        u1 = 1e-12;  // hindari log(0)
    }
    const double PI = 3.14159265358979323846;
    return std::sqrt(-2.0 * std::log(u1)) * std::cos(2.0 * PI * u2);
}

double bulatkan(double x, int desimal) {
    double f = std::pow(10.0, desimal);
    return std::round(x * f) / f;
}

double batasi(double x, double lo, double hi) {
    if (x < lo) return lo;
    if (x > hi) return hi;
    return x;
}

std::string buatId(int nomor) {
    std::ostringstream os;
    os << "TRIP-" << std::setw(3) << std::setfill('0') << nomor;
    return os.str();
}

// Membangun 30 record sintetis.
std::vector<Record> bangkitkanData(std::uint32_t seed) {
    std::mt19937 gen(seed);

    // 1) Daftar kondisi berdasarkan kuota tetap, lalu diacak (Fisher-Yates manual)
    //    agar keempat kategori pasti muncul dan urutannya bervariasi.
    std::vector<int> indeksProfil;
    for (int p = 0; p < JUMLAH_PROFIL; ++p) {
        for (int k = 0; k < PROFIL[p].kuota; ++k) {
            indeksProfil.push_back(p);
        }
    }
    for (int i = static_cast<int>(indeksProfil.size()) - 1; i > 0; --i) {
        int j = static_cast<int>(gen() % static_cast<std::uint32_t>(i + 1));
        int tmp = indeksProfil[i];
        indeksProfil[i] = indeksProfil[j];
        indeksProfil[j] = tmp;
    }

    // 2) Bangkitkan jarak dan efisiensi; volume diturunkan dari keduanya.
    std::vector<Record> data;
    for (int i = 0; i < JUMLAH_RECORD; ++i) {
        const ProfilKondisi& pr = PROFIL[indeksProfil[i]];
        double jarak = bulatkan(uniformAntara(gen, pr.jarak_min, pr.jarak_max), 1);

        // Efisiensi = dasar kondisi + variasi kendaraan/pengemudi (normal, sd 1.2).
        double efisiensi = pr.efisiensi_dasar + 1.2 * normalBaku(gen);
        // Perjalanan sangat pendek cenderung lebih boros (skenario simulasi).
        if (jarak < 15.0) {
            efisiensi -= 0.8;
        }
        efisiensi = batasi(efisiensi, 4.0, 22.0);

        double volume = bulatkan(jarak / efisiensi, 2);
        if (volume < 0.01) {
            volume = 0.01;  // tidak boleh nol (cegah pembagian nol di tahap berikutnya)
        }

        Record r;
        r.id_trip = buatId(i + 1);
        r.jarak_km = jarak;
        r.volume_liter = volume;
        r.kondisi = pr.nama;
        data.push_back(r);
    }

    // 3) Kasus seri yang disengaja untuk menguji tie-break ranking:
    //    TRIP-030 diberi jarak dan volume identik dengan record pertama yang
    //    kondisinya sama, sehingga skor akhirnya seri tetapi id berbeda.
    //    Kondisi TRIP-030 tidak diubah agar kuota kategori tetap.
    for (int j = 0; j < JUMLAH_RECORD - 1; ++j) {
        if (data[j].kondisi == data[JUMLAH_RECORD - 1].kondisi) {
            data[JUMLAH_RECORD - 1].jarak_km = data[j].jarak_km;
            data[JUMLAH_RECORD - 1].volume_liter = data[j].volume_liter;
            break;
        }
    }

    return data;
}

bool kondisiDikenal(const std::string& k) {
    for (int p = 0; p < JUMLAH_PROFIL; ++p) {
        if (PROFIL[p].nama == k) return true;
    }
    return false;
}

// Validasi dataset utama sebelum ditulis. Mengembalikan jumlah pelanggaran.
int validasi(const std::vector<Record>& data) {
    int salah = 0;
    if (static_cast<int>(data.size()) != JUMLAH_RECORD) {
        std::cerr << "[FAIL] jumlah record " << data.size() << ", harus " << JUMLAH_RECORD << "\n";
        ++salah;
    }
    for (std::size_t i = 0; i < data.size(); ++i) {
        const Record& r = data[i];
        for (std::size_t j = i + 1; j < data.size(); ++j) {
            if (data[j].id_trip == r.id_trip) {
                std::cerr << "[FAIL] id duplikat: " << r.id_trip << "\n";
                ++salah;
            }
        }
        if (!std::isfinite(r.jarak_km) || r.jarak_km <= 0.0 || r.jarak_km > BATAS_JARAK_MAX) {
            std::cerr << "[FAIL] jarak di luar batas: " << r.id_trip << "\n";
            ++salah;
        }
        if (!std::isfinite(r.volume_liter) || r.volume_liter <= 0.0 || r.volume_liter > BATAS_VOLUME_MAX) {
            std::cerr << "[FAIL] volume di luar batas: " << r.id_trip << "\n";
            ++salah;
        }
        if (!kondisiDikenal(r.kondisi)) {
            std::cerr << "[FAIL] kondisi tidak dikenal: " << r.id_trip << "\n";
            ++salah;
        }
    }
    return salah;
}

bool tulisCsv(const std::string& path, const std::vector<Record>& data, std::uint32_t seed) {
    std::filesystem::path p(path);
    if (p.has_parent_path()) {
        std::error_code ec;
        std::filesystem::create_directories(p.parent_path(), ec);
    }
    std::ofstream out(path);
    if (!out) {
        return false;
    }
    out << "id_trip,jarak_km,volume_liter,kondisi,data_origin,seed\n";
    out << std::fixed;
    for (const Record& r : data) {
        out << r.id_trip << ','
            << std::setprecision(1) << r.jarak_km << ','
            << std::setprecision(2) << r.volume_liter << ','
            << r.kondisi << ','
            << DATA_ORIGIN << ','
            << seed << '\n';
    }
    return static_cast<bool>(out);
}

// Fixture uji terpisah: record sengaja tidak lengkap/tidak valid.
// TIDAK termasuk 30 record utama. Dipakai untuk menguji validasi status di tahap 04+.
bool tulisFixture(const std::string& path) {
    std::ofstream out(path);
    if (!out) {
        return false;
    }
    out << "id_trip,jarak_km,volume_liter,kondisi,data_origin,expected_status,catatan\n";
    out << "TRIP-901,NA,5.20,sedang,SYNTHETIC_FIXTURE,DATA_INCOMPLETE,jarak kosong (NA)\n";
    out << "TRIP-902,45.0,,Lancar,SYNTHETIC_FIXTURE,DATA_INCOMPLETE,volume kosong\n";
    out << "TRIP-903,30.0,3.10,,SYNTHETIC_FIXTURE,DATA_INCOMPLETE,kondisi kosong\n";
    out << "TRIP-904,0.0,2.00,padat,SYNTHETIC_FIXTURE,INVALID,jarak nol\n";
    out << "TRIP-905,25.0,0.00,berat,SYNTHETIC_FIXTURE,INVALID,volume nol (cegah bagi nol)\n";
    out << "TRIP-906,1500.0,90.00,Lancar,SYNTHETIC_FIXTURE,INVALID,jarak > 1000 km\n";
    out << "TRIP-907,60.0,250.00,sedang,SYNTHETIC_FIXTURE,INVALID,volume > 200 liter\n";
    out << "TRIP-908,-12.0,1.50,padat,SYNTHETIC_FIXTURE,INVALID,jarak negatif\n";
    out << "TRIP-909,40.0,3.50,macet,SYNTHETIC_FIXTURE,INVALID,kondisi tidak dikenal\n";
    out << "TRIP-910,40.0,3.50,lancar,SYNTHETIC_FIXTURE,INVALID,ejaan kondisi salah (huruf kecil)\n";
    out << "TRIP-911,abc,3.50,sedang,SYNTHETIC_FIXTURE,INVALID,jarak bukan angka\n";
    out << "TRIP-12,40.0,3.50,sedang,SYNTHETIC_FIXTURE,INVALID,format id salah\n";
    out << "TRIP-001,50.0,4.00,Lancar,SYNTHETIC_FIXTURE,INVALID,id duplikat bila digabung dataset utama\n";
    return static_cast<bool>(out);
}

void cetakRingkasan(const std::vector<Record>& data) {
    double jmin = data[0].jarak_km, jmax = data[0].jarak_km;
    double vmin = data[0].volume_liter, vmax = data[0].volume_liter;
    double emin = data[0].jarak_km / data[0].volume_liter, emax = emin;
    double esum = 0.0;
    int hitung[JUMLAH_PROFIL] = {0, 0, 0, 0};
    for (const Record& r : data) {
        double e = r.jarak_km / r.volume_liter;
        if (r.jarak_km < jmin) jmin = r.jarak_km;
        if (r.jarak_km > jmax) jmax = r.jarak_km;
        if (r.volume_liter < vmin) vmin = r.volume_liter;
        if (r.volume_liter > vmax) vmax = r.volume_liter;
        if (e < emin) emin = e;
        if (e > emax) emax = e;
        esum += e;
        for (int p = 0; p < JUMLAH_PROFIL; ++p) {
            if (PROFIL[p].nama == r.kondisi) ++hitung[p];
        }
    }
    std::cout << std::fixed << std::setprecision(2);
    std::cout << "Ringkasan (tidak mencetak seluruh data):\n";
    std::cout << "  record        : " << data.size() << "\n";
    std::cout << "  jarak_km      : min " << jmin << ", max " << jmax << "\n";
    std::cout << "  volume_liter  : min " << vmin << ", max " << vmax << "\n";
    std::cout << "  km/liter      : min " << emin << ", max " << emax
              << ", rata-rata " << (esum / data.size()) << "\n";
    std::cout << "  kondisi       :";
    for (int p = 0; p < JUMLAH_PROFIL; ++p) {
        std::cout << ' ' << PROFIL[p].nama << '=' << hitung[p];
    }
    std::cout << "\n";
}

}  // namespace

int main(int argc, char* argv[]) {
    std::uint32_t seed = SEED_DEFAULT;
    std::string output = "data/dataset_synthetic.csv";
    if (argc >= 2) {
        try {
            unsigned long s = std::stoul(argv[1]);
            seed = static_cast<std::uint32_t>(s);
        } catch (...) {
            std::cerr << "Seed tidak valid: " << argv[1] << "\n";
            return 1;
        }
    }
    if (argc >= 3) {
        output = argv[2];
    }

    std::vector<Record> data = bangkitkanData(seed);

    int salah = validasi(data);
    if (salah > 0) {
        std::cerr << "Validasi gagal (" << salah << " pelanggaran). File tidak ditulis.\n";
        return 2;
    }
    if (!tulisCsv(output, data, seed)) {
        std::cerr << "Gagal menulis " << output << "\n";
        return 3;
    }

    std::filesystem::path fixturePath = std::filesystem::path(output).parent_path() / "test_fixture_invalid.csv";
    if (!tulisFixture(fixturePath.string())) {
        std::cerr << "Gagal menulis " << fixturePath.string() << "\n";
        return 3;
    }

    std::cout << "Dataset ditulis : " << output << " (seed=" << seed << ", data_origin=" << DATA_ORIGIN << ")\n";
    std::cout << "Fixture uji     : " << fixturePath.string() << " (terpisah, bukan bagian 30 record)\n";
    std::cout << "Validasi        : PASS (30 record, id unik, rentang dan kategori sah)\n";
    cetakRingkasan(data);
    return 0;
}
