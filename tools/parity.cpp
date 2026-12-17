// tools/parity.cpp
// Tahap 12: mencetak hasil test vector paritas dari implementasi C++17.
// Output dibandingkan baris per baris dengan tools/parity.js (logika web).
// Pemakaian: ./build/parity > build/parity_cpp.txt   (jalankan dari root repo)
#include <cstdio>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

#include "csv_loader.h"
#include "linked_list.h"
#include "ranking.h"
#include "skor_akhir.h"
#include "validasi.h"

namespace {

std::string f10(double v) {
    if (v != v) return "NaN";
    char buf[64];
    std::snprintf(buf, sizeof buf, "%.10f", v);
    return buf;
}

void cetakList(const std::string& tag, DaftarTrip& d) {
    hitungSemuaSkor(d);
    for (Node* p = d.kepala(); p != nullptr; p = p->next) {
        const Candidate& c = p->data;
        std::cout << tag << "|" << c.id_trip << "|" << statusKeTeks(c.status) << "|" << c.alasan_status << "|"
                  << f10(c.m1) << "|" << f10(c.m2) << "|" << f10(c.skor_akhir) << "\n";
    }
    std::vector<Candidate> r = bangunRanking(d);
    std::vector<Candidate> salin = r;
    long n = urutkanRanking(salin);
    std::cout << tag << "|RANKING|";
    for (std::size_t i = 0; i < r.size(); ++i) std::cout << (i ? "," : "") << r[i].id_trip;
    std::cout << "|perbandingan=" << n << "\n";
}

void tulis(const std::string& path, const std::string& isi) {
    std::ofstream o(path);
    o << isi;
}

std::string baca(const std::string& path) {
    std::ifstream in(path);
    std::stringstream ss;
    ss << in.rdbuf();
    return ss.str();
}

}  // namespace

int main() {
    // V1: dataset utama 30 record.
    {
        DaftarTrip d;
        muatCsv("data/dataset_synthetic.csv", d);
        cetakList("V1", d);
    }
    // V2: fixture INVALID / DATA_INCOMPLETE.
    {
        DaftarTrip d;
        muatCsv("data/test_fixture_invalid.csv", d);
        cetakList("V2", d);
    }
    // V3: data kecil: seri S, stratum 1 record (fallback), NA, ejaan salah.
    const std::string v3 =
        "id_trip,jarak_km,volume_liter,kondisi\n"
        "TRIP-101,80,6.4,Lancar\n"
        "TRIP-102,80,6.4,Lancar\n"
        "TRIP-103,45.5,4.1,sedang\n"
        "TRIP-104,30,3.75,berat\n"
        "TRIP-105,120,9,Lancar\n"
        "TRIP-106,NA,4,padat\n"
        "TRIP-107,50,4,Padat\n";
    {
        tulis("build/parity_v3.csv", v3);
        DaftarTrip d;
        muatCsv("build/parity_v3.csv", d);
        cetakList("V3", d);
        // V7: serialisasi simpan CSV dari data V3.
        std::string err;
        simpanCsv("build/parity_v7.csv", d, err);
        std::string isi = baca("build/parity_v7.csv");
        std::stringstream ss(isi);
        std::string b;
        while (std::getline(ss, b)) std::cout << "V7|" << b << "\n";
    }
    // V4: max == min (semua indikator sama).
    {
        tulis("build/parity_v4.csv", "id_trip,jarak_km,volume_liter,kondisi\nTRIP-201,60,5,sedang\nTRIP-202,60,5,sedang\n");
        DaftarTrip d;
        muatCsv("build/parity_v4.csv", d);
        cetakList("V4", d);
    }
    // V5: validasi input mentah.
    {
        const char* kasus[][4] = {
            {"TRIP-301", "1000", "50", "Lancar"},   {"TRIP-302", "1000.01", "50", "Lancar"},
            {"TRIP-303", "0", "5", "sedang"},       {"TRIP-304", "900", "200", "padat"},
            {"TRIP-305", "900", "200.01", "padat"}, {"TRIP-306", "NA", "5", "sedang"},
            {"TRIP-307", "45", "", "Lancar"},       {"TRIP-308", "abc", "3.5", "sedang"},
            {"TRIP-309", "0x10", "2", "sedang"},    {"TRIP-310", " 45", "3", "sedang"},
            {"TRIP-311", "1e2", "8", "sedang"},     {"TRIP-312", "40", "3.5", "lancar"},
            {"TRIP-12", "40", "3.5", "sedang"},     {"TRIP-313", "1e-400", "3", "sedang"},
            {"TRIP-314", "-12", "1.5", "padat"},    {"TRIP-315", "inf", "nan", "berat"},
        };
        for (const auto& k : kasus) {
            Candidate c = buatCandidate(k[0], k[1], k[2], k[3]);
            std::cout << "V5|" << k[0] << "|" << statusKeTeks(c.status) << "|" << c.alasan_status << "\n";
        }
    }
    // V6: pencarian linear pada ranking dataset dan pencarian kondisi.
    {
        DaftarTrip d;
        muatCsv("data/dataset_synthetic.csv", d);
        hitungSemuaSkor(d);
        std::vector<Candidate> r = bangunRanking(d);
        const char* ids[] = {"TRIP-005", "TRIP-006", "TRIP-030", "TRIP-023", "TRIP-999", ""};
        for (const char* id : ids) std::cout << "V6|id|" << id << "|" << cariIdLinear(r, id) << "\n";
        const char* ks[] = {"Lancar", "sedang", "padat", "berat", "macet"};
        for (const char* k : ks) std::cout << "V6|kondisi|" << k << "|" << cariKondisiLinear(d, k).size() << "\n";
    }
    return 0;
}
