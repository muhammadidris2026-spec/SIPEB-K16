// tests/test_tahap07.cpp
// Uji tahap 07: rumus M2 (efisiensi BENEFIT, konsumsi COST, deviasi target COST).
// Jalankan dari root repo: make test07

#include <cmath>
#include <iostream>
#include <string>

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

Candidate trip(const std::string& id, double jarak, double volume, const std::string& kondisi = "sedang") {
    Candidate c;
    c.id_trip = id;
    c.jarak_km = jarak;
    c.volume_liter = volume;
    c.kondisi = kondisi;
    tetapkanStatus(c);
    return c;
}

void ujiTurunan() {
    std::cout << "\n== Turunan indikator ==\n";
    cek(dekat(hitungEfisiensi(120.0, 10.0), 12.0), "efisiensi = 120 / 10 = 12 km/L");
    cek(dekat(hitungKonsumsi100(120.0, 10.0), 8.3333333333, 1e-9), "konsumsi = 100 x 10 / 120 = 8.33 L/100 km");
    cek(dekat(hitungDeviasi(12.0, 12.0), 0.0), "deviasi tepat target = 0%");
    cek(dekat(hitungDeviasi(9.0, 12.0), 25.0) && dekat(hitungDeviasi(15.0, 12.0), 25.0),
        "deviasi absolut: 9 dan 15 km/L sama-sama 25%");
    cek(std::isnan(hitungEfisiensi(50.0, 0.0)), "efisiensi volume 0 -> NaN (tidak bagi nol)");
    cek(std::isnan(hitungKonsumsi100(0.0, 4.0)), "konsumsi jarak 0 -> NaN (tidak bagi nol)");
    cek(std::isnan(hitungDeviasi(10.0, 0.0)), "target 0 -> NaN (tidak bagi nol)");
    cek(std::isnan(hitungEfisiensi(std::nan(""), 4.0)), "input NaN -> NaN");
    cek(dekat(hitungEfisiensi(1000.0, 0.01), 100000.0), "nilai ekstrem sah (1000 km, 0.01 L) tetap terhitung");

    cek(BOBOT_M2_EFISIENSI + BOBOT_M2_KONSUMSI + BOBOT_M2_DEVIASI == 100.0, "total bobot M2 = 100%");
    cek(dekat(agregasiM2(100, 100, 100), 100.0) && dekat(agregasiM2(0, 0, 0), 0.0),
        "agregasi batas: semua 100 -> 100, semua 0 -> 0");
    cek(dekat(agregasiM2(50, 25, 100), 0.4 * 50 + 0.4 * 25 + 0.2 * 100), "agregasi: 0.4x50 + 0.4x25 + 0.2x100 = 50");
}

void ujiBatas() {
    std::cout << "\n== Normalisasi pada data kecil ==\n";
    // e = 8, 10, 12 km/L; target 12.
    DaftarTrip d;
    d.tambahBelakang(trip("TRIP-001", 80.0, 10.0));   // e 8,  k 12.5,  d 33.33
    d.tambahBelakang(trip("TRIP-002", 100.0, 10.0));  // e 10, k 10,    d 16.67
    d.tambahBelakang(trip("TRIP-003", 120.0, 10.0));  // e 12, k 8.333, d 0
    LaporanM2 lap = hitungSemuaM2(d);
    const Candidate& a = d.cariNode("TRIP-001")->data;
    const Candidate& b = d.cariNode("TRIP-002")->data;
    const Candidate& c = d.cariNode("TRIP-003")->data;
    cek(lap.dihitung == 3 && lap.catatan.empty(), "3 record dihitung");
    cek(dekat(a.skor_efisiensi, 0.0) && dekat(c.skor_efisiensi, 100.0) && dekat(b.skor_efisiensi, 50.0),
        "efisiensi BENEFIT: terendah 0, tertinggi 100, tengah 50");
    cek(dekat(a.skor_konsumsi100, 0.0) && dekat(c.skor_konsumsi100, 100.0),
        "konsumsi COST: terboros 0, terhemat 100");
    double harapB = 100.0 * (12.5 - 10.0) / (12.5 - 100.0 / 12.0);
    cek(dekat(b.skor_konsumsi100, harapB, 1e-9), "konsumsi tengah = 100 x (12.5 - 10) / (12.5 - 8.333) = 60");
    cek(dekat(c.skor_deviasi, 100.0) && dekat(a.skor_deviasi, 0.0) && dekat(b.skor_deviasi, 50.0),
        "deviasi COST: tepat target 100, terjauh 0, tengah 50");
    cek(dekat(c.m2, 100.0) && dekat(a.m2, 0.0), "M2 terbaik 100, terburuk 0");

    // Efisiensi di atas target juga dihukum oleh deviasi.
    DaftarTrip atas;
    atas.tambahBelakang(trip("TRIP-001", 120.0, 10.0));  // e 12 (tepat)
    atas.tambahBelakang(trip("TRIP-002", 180.0, 10.0));  // e 18 (50% di atas)
    hitungSemuaM2(atas);
    const Candidate& tepat = atas.cariNode("TRIP-001")->data;
    const Candidate& lebih = atas.cariNode("TRIP-002")->data;
    cek(dekat(lebih.skor_efisiensi, 100.0) && dekat(lebih.skor_deviasi, 0.0) && dekat(tepat.skor_deviasi, 100.0),
        "efisiensi di atas target: skor efisiensi 100 tetapi deviasi 0 (sesuai definisi |e - target|)");
}

void ujiKasusKhusus() {
    std::cout << "\n== Data kosong, max == min, target tidak valid ==\n";
    DaftarTrip kosong;
    LaporanM2 l0 = hitungSemuaM2(kosong);
    cek(l0.dihitung == 0 && l0.target_valid, "list kosong: tidak crash, 0 dihitung");

    DaftarTrip sama;
    sama.tambahBelakang(trip("TRIP-001", 60.0, 5.0));
    sama.tambahBelakang(trip("TRIP-002", 120.0, 10.0));  // e sama-sama 12
    LaporanM2 l1 = hitungSemuaM2(sama);
    const Candidate& s1 = sama.cariNode("TRIP-001")->data;
    cek(dekat(s1.skor_efisiensi, 50.0) && dekat(s1.skor_konsumsi100, 50.0) && dekat(s1.skor_deviasi, 50.0),
        "semua indikator max == min -> 50");
    cek(dekat(s1.m2, 50.0) && l1.catatan.size() == 3, "M2 = 50 dan 3 catatan penjelasan max == min");

    DaftarTrip campur;
    campur.tambahBelakang(trip("TRIP-001", 80.0, 10.0));
    campur.tambahBelakang(buatCandidate("TRIP-902", "45.0", "", "Lancar"));
    campur.tambahBelakang(buatCandidate("TRIP-905", "25.0", "0.00", "berat"));
    LaporanM2 l2 = hitungSemuaM2(campur);
    cek(l2.dihitung == 1 && l2.dilewati == 2, "indikator wajib kosong/tidak valid: record tidak dihitung");
    cek(std::isnan(campur.cariNode("TRIP-902")->data.m2) && std::isnan(campur.cariNode("TRIP-905")->data.m2),
        "DATA_INCOMPLETE dan INVALID (volume 0) tetap NaN, bukan 0");

    DaftarTrip t;
    t.tambahBelakang(trip("TRIP-001", 80.0, 10.0));
    LaporanM2 l3 = hitungSemuaM2(t, 0.0);
    cek(!l3.target_valid && l3.dihitung == 0 && std::isnan(t.cariNode("TRIP-001")->data.m2),
        "target 0 ditolak, tidak ada M2 yang dihitung");
    LaporanM2 l4 = hitungSemuaM2(t, -5.0);
    cek(!l4.target_valid, "target negatif ditolak");
}

void ujiDataset() {
    std::cout << "\n== Dataset 30 record ==\n";
    DaftarTrip d;
    muatCsv("data/dataset_synthetic.csv", d);
    LaporanM2 lap = hitungSemuaM2(d);
    cek(lap.dihitung == 30 && lap.catatan.empty(), "M2 dihitung untuk 30 record, tidak ada max == min");
    cek(dekat(lap.e_min, 5.4910714286, 1e-9) && dekat(lap.e_max, 16.2711864407, 1e-9),
        "rentang efisiensi 5.4911 (TRIP-023) - 16.2712 (TRIP-005) km/L");
    cek(dekat(lap.d_min, 0.4206098843, 1e-9) && dekat(lap.d_max, 54.2410714286, 1e-9),
        "rentang deviasi 0.4206% (TRIP-021) - 54.2411% (TRIP-023)");

    bool rentang = true;
    for (Node* p = d.kepala(); p != nullptr; p = p->next) {
        double m = p->data.m2;
        if (!(m >= -1e-9 && m <= 100.0 + 1e-9)) rentang = false;
    }
    cek(rentang, "semua M2 dalam [0, 100]");
    const Candidate& t23 = d.cariNode("TRIP-023")->data;
    cek(dekat(t23.skor_efisiensi, 0.0) && dekat(t23.skor_konsumsi100, 0.0) && dekat(t23.skor_deviasi, 0.0) &&
        dekat(t23.m2, 0.0), "TRIP-023 (paling boros, terjauh dari target): M2 = 0");

    // Contoh hitung manual (docs/m2_method.md §4), dihitung terpisah.
    const Candidate& t6 = d.cariNode("TRIP-006")->data;
    cek(dekat(t6.skor_efisiensi, 58.7735069731, 1e-8), "TRIP-006: skor efisiensi = 58.7735069731");
    cek(dekat(t6.skor_konsumsi100, 80.8591282375, 1e-8), "TRIP-006: skor konsumsi = 80.8591282375");
    cek(dekat(t6.skor_deviasi, 98.1016554324, 1e-8), "TRIP-006: skor deviasi = 98.1016554324");
    cek(dekat(t6.m2, 75.4733851707, 1e-8), "TRIP-006: M2 = 75.4733851707 (presisi penuh)");
    cek(dekat(t6.m2, d.cariNode("TRIP-030")->data.m2), "pasangan seri TRIP-006/TRIP-030: M2 sama");
}

}  // namespace

int main() {
    ujiTurunan();
    ujiBatas();
    ujiKasusKhusus();
    ujiDataset();
    std::cout << "\nRingkasan: " << g_lulus << " PASS, " << g_gagal << " FAIL\n";
    return g_gagal == 0 ? 0 : 1;
}
