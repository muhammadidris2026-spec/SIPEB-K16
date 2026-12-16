// tests/test_tahap06.cpp
// Uji tahap 06: rumus M1 (jarak DESCRIPTIVE, volume COST_CONDITIONAL, kondisi CATEGORY).
// Jalankan dari root repo: make test06

#include <cmath>
#include <iostream>
#include <string>
#include <vector>

#include "candidate.h"
#include "csv_loader.h"
#include "linked_list.h"
#include "skor.h"
#include "validasi.h"

namespace {

int g_lulus = 0;
int g_gagal = 0;

void cek(bool kondisi, const std::string& nama) {
    if (kondisi) {
        ++g_lulus;
        std::cout << "[PASS] " << nama << "\n";
    } else {
        ++g_gagal;
        std::cout << "[FAIL] " << nama << "\n";
    }
}

bool dekat(double a, double b, double tol = 1e-9) {
    return std::fabs(a - b) <= tol;
}

Candidate trip(const std::string& id, double jarak, double volume, const std::string& kondisi) {
    Candidate c;
    c.id_trip = id;
    c.jarak_km = jarak;
    c.volume_liter = volume;
    c.kondisi = kondisi;
    tetapkanStatus(c);
    return c;
}

void ujiNormalisasi() {
    std::cout << "\n== Normalisasi min-maks ==\n";
    cek(dekat(normalisasiBenefit(2, 2, 10), 0.0), "BENEFIT minimum -> 0");
    cek(dekat(normalisasiBenefit(10, 2, 10), 100.0), "BENEFIT maksimum -> 100");
    cek(dekat(normalisasiBenefit(6, 2, 10), 50.0), "BENEFIT tengah -> 50");
    cek(dekat(normalisasiCost(2, 2, 10), 100.0), "COST minimum -> 100");
    cek(dekat(normalisasiCost(10, 2, 10), 0.0), "COST maksimum -> 0");
    cek(dekat(normalisasiCost(8, 2, 10), 25.0), "COST titik 3/4 -> 25");
    cek(dekat(normalisasiBenefit(7, 7, 7), 50.0) && dekat(normalisasiCost(7, 7, 7), 50.0),
        "rentang nol (max == min) -> 50, tanpa pembagian nol");
    cek(dekat(batasi0sampai100(-3), 0.0) && dekat(batasi0sampai100(104), 100.0) &&
        dekat(batasi0sampai100(42.5), 42.5), "clamp ke [0, 100]");
}

void ujiIndikator() {
    std::cout << "\n== Indikator M1 ==\n";
    double s = -1;
    cek(skorKondisi("Lancar", s) && s == 100.0, "Lancar = 100");
    cek(skorKondisi("sedang", s) && s == 75.0, "sedang = 75");
    cek(skorKondisi("padat", s) && s == 50.0, "padat = 50");
    cek(skorKondisi("berat", s) && s == 25.0, "berat = 25");
    s = -1;
    cek(!skorKondisi("macet", s) && s == -1, "kategori tidak dikenal -> false, skor tidak diisi");
    cek(!skorKondisi("lancar", s) && !skorKondisi("", s), "ejaan salah / kosong -> false");

    cek(skorJarak(trip("TRIP-001", 5.0, 1.0, "berat")) == 50.0 &&
        skorJarak(trip("TRIP-002", 1000.0, 80.0, "Lancar")) == 50.0,
        "jarak (DESCRIPTIVE) = 50 untuk jarak kecil maupun besar");

    cek(dekat(hitungVeq(trip("TRIP-001", 50.0, 4.0, "sedang")), 8.0), "v_eq = 100 x 4 / 50 = 8 L/100 km");

    double total = BOBOT_M1_JARAK + BOBOT_M1_VOLUME + BOBOT_M1_KONDISI;
    cek(total == 100.0, "total bobot M1 = 100%");
    cek(dekat(agregasiM1(100, 100, 100), 100.0) && dekat(agregasiM1(0, 0, 0), 0.0),
        "agregasi batas: semua 100 -> 100, semua 0 -> 0");
    cek(dekat(agregasiM1(50, 50, 75), 55.0), "agregasi: 0.5x50 + 0.3x50 + 0.2x75 = 55");
}

void ujiVolumeStratum() {
    std::cout << "\n== Volume per stratum kondisi ==\n";
    // Stratum sedang: v_eq 8, 10, 12 -> skor 100, 50, 0. Stratum Lancar: satu record.
    Candidate a = trip("TRIP-001", 50.0, 4.0, "sedang");   // 8
    Candidate b = trip("TRIP-002", 50.0, 5.0, "sedang");   // 10
    Candidate c = trip("TRIP-003", 50.0, 6.0, "sedang");   // 12
    Candidate d = trip("TRIP-004", 100.0, 20.0, "Lancar"); // 20, stratum tunggal
    std::vector<const Candidate*> v = {&a, &b, &c, &d};

    bool strat = false;
    cek(himpunanVolume(a, v, strat).size() == 3 && strat, "stratum sedang (3 record) dipakai");
    cek(dekat(skorVolume(a, v), 100.0), "v_eq terendah di stratum -> 100");
    cek(dekat(skorVolume(b, v), 50.0), "v_eq tengah di stratum -> 50");
    cek(dekat(skorVolume(c, v), 0.0), "v_eq tertinggi di stratum -> 0");
    cek(himpunanVolume(d, v, strat).size() == 4 && !strat, "stratum 1 record -> fallback ke semua VALID");
    cek(dekat(skorVolume(d, v), 0.0), "fallback: v_eq 20 tertinggi dari semua -> 0");

    Candidate e = trip("TRIP-005", 40.0, 4.0, "padat");
    Candidate f = trip("TRIP-006", 80.0, 8.0, "padat");
    std::vector<const Candidate*> sama = {&e, &f};
    cek(dekat(skorVolume(e, sama), 50.0) && dekat(skorVolume(f, sama), 50.0),
        "semua v_eq stratum sama (max == min) -> 50");

    // Liter mentah lebih kecil tidak otomatis lebih baik: setara jarak.
    Candidate g = trip("TRIP-007", 10.0, 2.0, "berat");    // 2 L tapi 20 L/100 km
    Candidate h = trip("TRIP-008", 100.0, 10.0, "berat");  // 10 L tapi 10 L/100 km
    std::vector<const Candidate*> gh = {&g, &h};
    cek(skorVolume(h, gh) > skorVolume(g, gh), "liter lebih banyak tapi jarak jauh bisa lebih baik (setara jarak)");
}

void ujiListDanDataKosong() {
    std::cout << "\n== Proses list, data kosong, non-VALID ==\n";
    DaftarTrip kosong;
    LaporanM1 l0 = hitungSemuaM1(kosong);
    cek(l0.dihitung == 0 && l0.dilewati == 0, "list kosong: tidak crash, 0 dihitung");

    DaftarTrip campur;
    campur.tambahBelakang(trip("TRIP-001", 50.0, 4.0, "sedang"));
    campur.tambahBelakang(buatCandidate("TRIP-901", "NA", "5.2", "sedang"));
    campur.tambahBelakang(buatCandidate("TRIP-904", "0", "2", "padat"));
    LaporanM1 l1 = hitungSemuaM1(campur);
    cek(l1.dihitung == 1 && l1.dilewati == 2, "1 VALID dihitung, 2 non-VALID dilewati");
    Candidate& inc = campur.cariNode("TRIP-901")->data;
    Candidate& inv = campur.cariNode("TRIP-904")->data;
    cek(std::isnan(inc.m1) && std::isnan(inc.skor_volume) && std::isnan(inv.m1),
        "non-VALID tetap NaN, tidak diberi skor 0");
    Candidate& tunggal = campur.cariNode("TRIP-001")->data;
    cek(dekat(tunggal.skor_volume, 50.0) && dekat(tunggal.m1, 0.5 * 50 + 0.3 * 50 + 0.2 * 75),
        "hanya 1 VALID: volume 50 (max == min), M1 = 55");
    cek(!l1.catatan.empty(), "catatan stratum tunggal tercatat");
}

void ujiDataset() {
    std::cout << "\n== Dataset 30 record ==\n";
    DaftarTrip d;
    muatCsv("data/dataset_synthetic.csv", d);
    LaporanM1 lap = hitungSemuaM1(d);
    cek(lap.dihitung == 30 && lap.dilewati == 0, "M1 dihitung untuk 30 record VALID");
    cek(lap.catatan.empty(), "semua stratum >= 2 record, tidak ada max == min");

    bool rentang = true, jarak50 = true;
    for (Node* p = d.kepala(); p != nullptr; p = p->next) {
        const Candidate& c = p->data;
        if (!(c.m1 >= 30.0 - 1e-9 && c.m1 <= 75.0 + 1e-9)) rentang = false;
        if (c.skor_jarak != 50.0) jarak50 = false;
    }
    cek(jarak50, "skor jarak 50 untuk semua record");
    cek(rentang, "M1 dalam rentang teoretis [30, 75] (25 + 0..30 + 5..20)");

    // Contoh hitung manual (docs/m1_method.md §4), dihitung terpisah:
    // TRIP-006: 49.2 km, 4.16 L, sedang. v_eq = 8.4552845528.
    // Stratum sedang: min v_eq 7.434656 (TRIP-019), max 10.155844 (TRIP-029).
    const Candidate& t6 = d.cariNode("TRIP-006")->data;
    cek(dekat(hitungVeq(t6), 8.4552845528, 1e-9), "TRIP-006: v_eq = 8.4552845528");
    cek(dekat(t6.skor_volume, 62.4932830277, 1e-8), "TRIP-006: skor volume = 62.4932830277");
    cek(dekat(t6.skor_kondisi, 75.0), "TRIP-006: skor kondisi = 75");
    cek(dekat(t6.m1, 58.7479849083, 1e-8), "TRIP-006: M1 = 58.7479849083 (presisi penuh)");
    cek(dekat(d.cariNode("TRIP-019")->data.skor_volume, 100.0) &&
        dekat(d.cariNode("TRIP-029")->data.skor_volume, 0.0),
        "stratum sedang: TRIP-019 (v_eq terendah) = 100, TRIP-029 (tertinggi) = 0");
    cek(dekat(t6.m1, d.cariNode("TRIP-030")->data.m1), "pasangan seri TRIP-006/TRIP-030: M1 sama");
}

}  // namespace

int main() {
    ujiNormalisasi();
    ujiIndikator();
    ujiVolumeStratum();
    ujiListDanDataKosong();
    ujiDataset();
    std::cout << "\nRingkasan: " << g_lulus << " PASS, " << g_gagal << " FAIL\n";
    return g_gagal == 0 ? 0 : 1;
}
