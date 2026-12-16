// src/ranking.h
// Tahap 05: Selection Sort manual, Linear Search manual, dan jejak call stack.
// Tidak memakai std::sort atau std::find.
#ifndef SIPEB_RANKING_H
#define SIPEB_RANKING_H

#include <iosfwd>
#include <string>
#include <vector>

#include "candidate.h"
#include "linked_list.h"

// ---------------------------------------------------------------------------
// Jejak call stack (hanya pencatat, BUKAN pengganti call stack mesin).
// Setiap fungsi dalam rantai ranking membuat satu objek JejakPanggilan di awal
// fungsi. Konstruktor mencetak "masuk", destruktor mencetak "keluar" saat fungsi
// selesai. Urutan keluar otomatis terbalik dari urutan masuk karena C++ memang
// menjalankan fungsi dengan call stack (LIFO).
// ---------------------------------------------------------------------------
class JejakPanggilan {
public:
    explicit JejakPanggilan(const char* namaFungsi);
    ~JejakPanggilan();
    JejakPanggilan(const JejakPanggilan&) = delete;
    JejakPanggilan& operator=(const JejakPanggilan&) = delete;

    // Aktifkan pencatatan ke stream tertentu; nullptr = mati (default).
    static void aktifkan(std::ostream* out);

private:
    const char* nama_;
    static std::ostream* out_;
    static int kedalaman_;
};

// ---------------------------------------------------------------------------
// Aturan urutan ranking (PROJECT_SPEC.md FR-11, docs/design.md §8):
//   1) skor_akhir menurun
//   2) bila seri: m2 menurun
//   3) bila masih seri: id_trip menaik
// Perbandingan desimal memakai toleransi EPS agar hasil hitung yang secara
// matematis sama tidak dianggap berbeda karena galat pembulatan.
// ---------------------------------------------------------------------------
const double EPS_SKOR = 1e-9;

// true bila a harus berada di atas b pada ranking.
bool lebihDulu(const Candidate& a, const Candidate& b);

// Selection Sort manual. Menukar SELURUH record (bukan hanya kunci).
// Mengembalikan jumlah perbandingan yang dilakukan (untuk bukti kompleksitas).
long urutkanRanking(std::vector<Candidate>& data);

// Bagian dalam Selection Sort: indeks record terbaik pada data[mulai..akhir].
int cariIndeksTerbaik(const std::vector<Candidate>& data, int mulai, long& perbandingan);

// Mengambil salinan record VALID dari linked list lalu mengurutkannya.
// Record DATA_INCOMPLETE / INVALID tidak ikut.
std::vector<Candidate> bangunRanking(const DaftarTrip& daftar);

// Menampilkan tabel ranking. Puncak rantai call stack tahap 05:
// tampilkanRanking -> bangunRanking -> urutkanRanking -> cariIndeksTerbaik -> lebihDulu
void tampilkanRanking(const DaftarTrip& daftar, std::ostream& out);

// ---------------------------------------------------------------------------
// Linear Search manual
// ---------------------------------------------------------------------------

// Cari id_trip pada array. Mengembalikan indeks, atau -1 bila tidak ada.
int cariIdLinear(const std::vector<Candidate>& data, const std::string& id_trip);

// Cari semua record dengan kondisi tertentu pada linked list.
// Mengembalikan pointer ke node yang cocok (urutan sesuai list); kosong bila tidak ada.
std::vector<Node*> cariKondisiLinear(const DaftarTrip& daftar, const std::string& kondisi);

#endif
