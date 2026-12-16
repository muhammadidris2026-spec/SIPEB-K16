// src/skor.h
// Tahap 06: perhitungan modul M1 (Pemantauan).
// Normalisasi min-maks dipakai juga oleh M2 (tahap 07).
#ifndef SIPEB_SKOR_H
#define SIPEB_SKOR_H

#include <string>
#include <vector>

#include "candidate.h"
#include "linked_list.h"

// --------------------------- Konstanta skenario ----------------------------
const double SKOR_NETRAL = 50.0;        // aturan max == min, dan asumsi §6.1
const double EPS_RENTANG = 1e-12;       // batas "max == min" untuk desimal

// Bobot M1 (PROJECT_SPEC.md §5). Jumlahnya wajib 100.
constexpr double BOBOT_M1_JARAK = 50.0;
constexpr double BOBOT_M1_VOLUME = 30.0;
constexpr double BOBOT_M1_KONDISI = 20.0;
static_assert(BOBOT_M1_JARAK + BOBOT_M1_VOLUME + BOBOT_M1_KONDISI == 100.0,
              "Total bobot M1 harus 100%");

// ------------------------------ Normalisasi --------------------------------
// BENEFIT: 100 * (x - min) / (max - min). Bila max == min -> 50.
double normalisasiBenefit(double x, double min, double max);

// COST: 100 * (max - x) / (max - min). Bila max == min -> 50.
double normalisasiCost(double x, double min, double max);

// Membatasi nilai ke [0, 100].
double batasi0sampai100(double x);

// ------------------------- Indikator M1 (terpisah) -------------------------
// Jarak tempuh, DESCRIPTIVE (asumsi §6.1): skor netral 50 untuk record VALID.
double skorJarak(const Candidate& c);

// Volume setara jarak: v_eq = 100 * volume_liter / jarak_km (liter/100 km).
double hitungVeq(const Candidate& c);

// Kondisi perjalanan, CATEGORY: Lancar=100, sedang=75, padat=50, berat=25.
// false bila kategori tidak dikenal (skor tidak diisi).
bool skorKondisi(const std::string& kondisi, double& skor);

// Himpunan pembanding volume (asumsi §6.2): v_eq record VALID dengan kondisi
// sama bila jumlahnya >= 2; bila tidak, v_eq semua record VALID.
// `pakaiStratum` diisi true bila stratum kondisi yang dipakai.
std::vector<double> himpunanVolume(const Candidate& c,
                                   const std::vector<const Candidate*>& valid,
                                   bool& pakaiStratum);

// Volume bahan bakar, COST_CONDITIONAL (asumsi §6.2):
// COST pada v_eq terhadap himpunanVolume(), lalu dibatasi ke [0, 100].
double skorVolume(const Candidate& c, const std::vector<const Candidate*>& valid);

// M1 = 0.50*jarak + 0.30*volume + 0.20*kondisi (tanpa pembulatan).
double agregasiM1(double sJarak, double sVolume, double sKondisi);

// --------------------------- Proses seluruh list ---------------------------
struct LaporanM1 {
    int dihitung = 0;                  // record VALID yang mendapat M1
    int dilewati = 0;                  // record non-VALID (tidak diberi skor)
    std::vector<std::string> catatan;  // penjelasan max==min / fallback stratum
};

// Menghitung skor M1 untuk semua record VALID di list (lewat pointer ke node).
// Record non-VALID tidak disentuh: skornya tetap NaN.
LaporanM1 hitungSemuaM1(DaftarTrip& daftar);

// ===========================================================================
// Tahap 07: modul M2 (Efisiensi)
// ===========================================================================

// Target efisiensi simulasi (PROJECT_SPEC.md §6.3). Bukan standar kendaraan.
constexpr double TARGET_KM_PER_LITER = 12.0;
static_assert(TARGET_KM_PER_LITER > 0.0, "Target km/liter tidak boleh nol");

// Bobot M2 (PROJECT_SPEC.md §5). Jumlahnya wajib 100.
constexpr double BOBOT_M2_EFISIENSI = 40.0;
constexpr double BOBOT_M2_KONSUMSI = 40.0;
constexpr double BOBOT_M2_DEVIASI = 20.0;
static_assert(BOBOT_M2_EFISIENSI + BOBOT_M2_KONSUMSI + BOBOT_M2_DEVIASI == 100.0,
              "Total bobot M2 harus 100%");

// Turunan indikator. Mengembalikan NaN bila pembagi <= 0 atau tidak hingga
// (penjaga pembagian nol; record VALID tidak pernah mengenai cabang ini).
double hitungEfisiensi(double jarak_km, double volume_liter);        // km/liter
double hitungKonsumsi100(double jarak_km, double volume_liter);      // liter/100 km
double hitungDeviasi(double efisiensi, double target_km_per_liter);  // % terhadap target

// M2 = 0.40*efisiensi + 0.40*konsumsi + 0.20*deviasi (tanpa pembulatan).
double agregasiM2(double sEfisiensi, double sKonsumsi, double sDeviasi);

struct LaporanM2 {
    bool target_valid = true;         // false bila target <= 0 / tidak hingga
    int dihitung = 0;
    int dilewati = 0;
    double e_min = 0, e_max = 0;      // rentang efisiensi (km/L)
    double k_min = 0, k_max = 0;      // rentang konsumsi (L/100 km)
    double d_min = 0, d_max = 0;      // rentang deviasi (%)
    std::vector<std::string> catatan; // penjelasan max == min / target ditolak
};

// Menghitung skor M2 untuk semua record VALID. Normalisasi min-maks dilakukan
// di antara record VALID pada list yang sama (satu skenario).
// Bila target tidak valid, tidak ada yang dihitung.
LaporanM2 hitungSemuaM2(DaftarTrip& daftar, double target_km_per_liter = TARGET_KM_PER_LITER);

#endif
