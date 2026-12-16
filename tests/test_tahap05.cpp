// tests/test_tahap05.cpp
// Uji tahap 05: Selection Sort manual, Linear Search manual, jejak call stack.
// Jalankan dari root repo: make test05
//
// Skor M1/M2/S belum dihitung program (tahap 06-08). Uji ini mengisi skor
// secara manual agar aturan urutan bisa diuji lepas dari rumus.

#include <iostream>
#include <sstream>
#include <string>
#include <vector>

#include "candidate.h"
#include "csv_loader.h"
#include "linked_list.h"
#include "ranking.h"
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

Candidate rec(const std::string& id, double s, double m2, double m1 = 0.0) {
    Candidate c;
    c.id_trip = id;
    c.jarak_km = 50.0;
    c.volume_liter = 4.0;
    c.kondisi = "sedang";
    c.status = Status::VALID;
    c.skor_akhir = s;
    c.m2 = m2;
    c.m1 = m1;
    c.sudah_dihitung = true;
    return c;
}

std::string ids(const std::vector<Candidate>& v) {
    std::string s;
    for (const Candidate& c : v) {
        if (!s.empty()) s += ",";
        s += c.id_trip;
    }
    return s;
}

bool terurut(const std::vector<Candidate>& v) {
    for (std::size_t i = 0; i + 1 < v.size(); ++i) {
        if (lebihDulu(v[i + 1], v[i])) return false;
    }
    return true;
}

void ujiSorting() {
    std::cout << "\n== Selection Sort ==\n";
    std::vector<Candidate> kosong;
    cek(urutkanRanking(kosong) == 0 && kosong.empty(), "data kosong: 0 perbandingan, tidak crash");

    std::vector<Candidate> satu = {rec("TRIP-001", 70, 60)};
    cek(urutkanRanking(satu) == 0 && ids(satu) == "TRIP-001", "satu elemen tetap");

    std::vector<Candidate> terbalik = {rec("TRIP-001", 10, 1), rec("TRIP-002", 20, 1),
                                       rec("TRIP-003", 30, 1), rec("TRIP-004", 40, 1),
                                       rec("TRIP-005", 50, 1)};
    long p = urutkanRanking(terbalik);
    cek(ids(terbalik) == "TRIP-005,TRIP-004,TRIP-003,TRIP-002,TRIP-001", "urutan terbalik menjadi S menurun");
    cek(p == 10, "n=5 -> 10 perbandingan (n(n-1)/2)");

    std::vector<Candidate> sudah = {rec("TRIP-001", 90, 1), rec("TRIP-002", 80, 1), rec("TRIP-003", 70, 1)};
    cek(urutkanRanking(sudah) == 3 && ids(sudah) == "TRIP-001,TRIP-002,TRIP-003",
        "data sudah urut tetap, perbandingan tetap n(n-1)/2");

    std::vector<Candidate> seriM2 = {rec("TRIP-001", 75, 60), rec("TRIP-002", 75, 80), rec("TRIP-003", 75, 70)};
    urutkanRanking(seriM2);
    cek(ids(seriM2) == "TRIP-002,TRIP-003,TRIP-001", "S seri -> M2 menurun");

    std::vector<Candidate> seriId = {rec("TRIP-030", 75, 60), rec("TRIP-006", 75, 60), rec("TRIP-010", 75, 60)};
    urutkanRanking(seriId);
    cek(ids(seriId) == "TRIP-006,TRIP-010,TRIP-030", "S dan M2 seri -> id menaik");

    // Selisih di bawah EPS dianggap seri.
    std::vector<Candidate> hampir = {rec("TRIP-002", 75.0, 60), rec("TRIP-001", 75.0 + 1e-12, 60)};
    urutkanRanking(hampir);
    cek(ids(hampir) == "TRIP-001,TRIP-002", "selisih < EPS dianggap seri -> id menaik");

    // Contoh trace di docs/algorithm_notes.md §2.3.
    std::vector<Candidate> contoh = {rec("TRIP-001", 62.5, 55), rec("TRIP-002", 71.0, 60),
                                     rec("TRIP-003", 62.5, 58), rec("TRIP-004", 48.2, 40),
                                     rec("TRIP-005", 71.0, 60)};
    long pc = urutkanRanking(contoh);
    cek(ids(contoh) == "TRIP-002,TRIP-005,TRIP-003,TRIP-001,TRIP-004" && pc == 10,
        "contoh trace dokumen: hasil dan 10 perbandingan sesuai");

    // Seluruh record ikut tertukar (bukan hanya kunci).
    std::vector<Candidate> utuh = {rec("TRIP-001", 10, 5, 11), rec("TRIP-002", 90, 7, 22)};
    utuh[0].jarak_km = 111.0;
    utuh[1].jarak_km = 222.0;
    urutkanRanking(utuh);
    cek(utuh[0].id_trip == "TRIP-002" && utuh[0].jarak_km == 222.0 && utuh[0].m1 == 22 &&
        utuh[1].id_trip == "TRIP-001" && utuh[1].jarak_km == 111.0 && utuh[1].m1 == 11,
        "seluruh field record ikut tertukar");
}

void ujiRankingDariList() {
    std::cout << "\n== Ranking dari linked list (30 record) ==\n";
    DaftarTrip d;
    LaporanMuat lap = muatCsv("data/dataset_synthetic.csv", d);
    cek(lap.valid == 30, "dataset 30 VALID termuat");

    // Skor uji: S = efisiensi km/liter, M2 = jarak (hanya untuk menguji urutan).
    for (Node* p = d.kepala(); p != nullptr; p = p->next) {
        p->data.skor_akhir = p->data.jarak_km / p->data.volume_liter;
        p->data.m2 = p->data.jarak_km;
        p->data.sudah_dihitung = true;
    }
    // Tambah record non-VALID; tidak boleh masuk ranking.
    d.tambahBelakang(buatCandidate("TRIP-901", "NA", "5.2", "sedang"));
    d.tambahBelakang(buatCandidate("TRIP-904", "0", "2", "padat"));

    std::vector<Candidate> r = bangunRanking(d);
    cek(r.size() == 30, "hanya 30 record VALID yang diranking");
    cek(terurut(r), "hasil ranking terurut sesuai aturan");
    cek(cariIdLinear(r, "TRIP-901") == -1 && cariIdLinear(r, "TRIP-904") == -1,
        "DATA_INCOMPLETE dan INVALID tidak masuk ranking");
    int i6 = cariIdLinear(r, "TRIP-006");
    int i30 = cariIdLinear(r, "TRIP-030");
    cek(i6 >= 0 && i30 == i6 + 1, "pasangan seri TRIP-006 dan TRIP-030 berurutan, TRIP-006 di atas");

    // Jumlah perbandingan untuk 30 data.
    std::vector<Candidate> salinan = r;
    cek(urutkanRanking(salinan) == 435, "n=30 -> 435 perbandingan (O(n^2))");

    // List tidak berubah oleh ranking (ranking bekerja pada salinan).
    cek(d.kepala()->data.id_trip == "TRIP-001" && d.jumlah() == 32, "linked list asli tidak diubah oleh sorting");

    std::ostringstream os;
    DaftarTrip kosong;
    tampilkanRanking(kosong, os);
    cek(os.str().find("Ranking kosong") != std::string::npos, "list kosong -> ranking kosong dengan pesan");
}

void ujiSearching() {
    std::cout << "\n== Linear Search ==\n";
    std::vector<Candidate> kosong;
    cek(cariIdLinear(kosong, "TRIP-001") == -1, "cari di data kosong -> -1");

    std::vector<Candidate> v = {rec("TRIP-003", 1, 1), rec("TRIP-001", 1, 1), rec("TRIP-002", 1, 1)};
    cek(cariIdLinear(v, "TRIP-003") == 0, "ditemukan di awal");
    cek(cariIdLinear(v, "TRIP-001") == 1, "ditemukan di tengah");
    cek(cariIdLinear(v, "TRIP-002") == 2, "ditemukan di akhir");
    cek(cariIdLinear(v, "TRIP-999") == -1, "tidak ditemukan -> -1");
    cek(cariIdLinear(v, "") == -1, "id kosong -> -1");

    DaftarTrip d;
    muatCsv("data/dataset_synthetic.csv", d);
    cek(cariKondisiLinear(d, "Lancar").size() == 10, "kondisi Lancar: 10 record");
    cek(cariKondisiLinear(d, "sedang").size() == 9, "kondisi sedang: 9 record");
    cek(cariKondisiLinear(d, "padat").size() == 6, "kondisi padat: 6 record");
    cek(cariKondisiLinear(d, "berat").size() == 5, "kondisi berat: 5 record");
    cek(cariKondisiLinear(d, "macet").empty(), "kondisi tidak ada -> hasil kosong");
    cek(cariKondisiLinear(d, "lancar").empty(), "pencarian peka huruf besar/kecil");
    std::vector<Node*> b = cariKondisiLinear(d, "berat");
    bool semuaBerat = true;
    for (Node* n : b) {
        if (n == nullptr || n->data.kondisi != "berat") semuaBerat = false;
    }
    cek(semuaBerat, "setiap hasil menunjuk node yang benar");
    DaftarTrip kosongList;
    cek(cariKondisiLinear(kosongList, "berat").empty(), "cari kondisi di list kosong -> hasil kosong");
}

void ujiCallStack() {
    std::cout << "\n== Jejak call stack ==\n";
    DaftarTrip d;
    Candidate a = rec("TRIP-001", 50, 50);
    Candidate b = rec("TRIP-002", 60, 50);
    d.tambahBelakang(a);
    d.tambahBelakang(b);

    std::ostringstream jejak;
    std::ostringstream tabel;
    JejakPanggilan::aktifkan(&jejak);
    tampilkanRanking(d, tabel);
    JejakPanggilan::aktifkan(nullptr);

    std::string harap =
        "-> masuk tampilkanRanking\n"
        "  -> masuk bangunRanking\n"
        "    -> masuk urutkanRanking\n"
        "      -> masuk cariIndeksTerbaik\n"
        "      <- keluar cariIndeksTerbaik\n"
        "    <- keluar urutkanRanking\n"
        "  <- keluar bangunRanking\n"
        "<- keluar tampilkanRanking\n";
    cek(jejak.str() == harap, "urutan masuk/keluar fungsi LIFO sesuai call stack");
    std::cout << jejak.str();
    cek(tabel.str().find("TRIP-002") < tabel.str().find("TRIP-001"), "tabel ranking menempatkan S tertinggi di atas");

    std::ostringstream mati;
    tampilkanRanking(d, mati);
    cek(jejak.str() == harap, "jejak tidak bertambah saat pencatatan dimatikan");
}

}  // namespace

int main() {
    ujiSorting();
    ujiRankingDariList();
    ujiSearching();
    ujiCallStack();
    std::cout << "\nRingkasan: " << g_lulus << " PASS, " << g_gagal << " FAIL\n";
    return g_gagal == 0 ? 0 : 1;
}
