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

#endif
