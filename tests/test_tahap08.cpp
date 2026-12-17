// tests/test_tahap08.cpp
// Uji tahap 08: skor akhir S = 0.50*M1 + 0.50*M2, ranking hanya VALID,
// dan menu console (CRUD, cari, validasi input, EOF, list kosong) end-to-end.
// Jalankan dari root repo: make test08

#include <cmath>
#include <iostream>
#include <limits>
#include <sstream>
#include <string>
#include <vector>

#include "candidate.h"
#include "csv_loader.h"
#include "linked_list.h"
#include "menu.h"
#include "ranking.h"
#include "skor.h"
#include "skor_akhir.h"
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

bool ada(const std::string& teks, const std::string& potongan) {
    return teks.find(potongan) != std::string::npos;
}

// Menjalankan aplikasi dengan input skrip. Mengembalikan seluruh keluaran.
std::string jalankanSkrip(const std::string& path, const std::string& input, int* perintah = nullptr,
                          int* jumlahAkhir = nullptr) {
    std::istringstream in(input);
    std::ostringstream out;
    Aplikasi app(in, out);
    if (!path.empty()) {
        app.muat(path);
    }
    int n = app.jalankan();
    if (perintah != nullptr) *perintah = n;
    if (jumlahAkhir != nullptr) *jumlahAkhir = app.data().jumlah();
    return out.str();
}

const char* DATASET = "data/dataset_synthetic.csv";
const char* FIXTURE = "data/test_fixture_invalid.csv";

}  // namespace

int main() {
    std::cout << "== Tahap 08: skor akhir, ranking, menu ==\n";

    // ---------------- 1. hitungSkorAkhir (pointer) ----------------
    {
        Candidate c;
        c.id_trip = "TRIP-001";
        c.jarak_km = 50;
        c.volume_liter = 4;
        c.kondisi = "sedang";
        tetapkanStatus(c);
        c.m1 = 60.0;
        c.m2 = 80.0;
        cek(hitungSkorAkhir(&c) && dekat(c.skor_akhir, 70.0), "S = 0.5*60 + 0.5*80 = 70");
        cek(c.sudah_dihitung, "sudah_dihitung = true setelah S dihitung");
        cek(!hitungSkorAkhir(nullptr), "hitungSkorAkhir(nullptr) ditolak tanpa crash");

        Candidate x = c;
        x.status = Status::INVALID;
        x.skor_akhir = std::numeric_limits<double>::quiet_NaN();
        cek(!hitungSkorAkhir(&x) && std::isnan(x.skor_akhir), "record INVALID tidak diberi S");

        Candidate y = c;
        y.m2 = std::numeric_limits<double>::quiet_NaN();
        y.skor_akhir = std::numeric_limits<double>::quiet_NaN();
        cek(!hitungSkorAkhir(&y) && std::isnan(y.skor_akhir), "M2 NaN -> S tidak dihitung");
        cek(BOBOT_AKHIR_M1 == 0.5 && BOBOT_AKHIR_M2 == 0.5, "bobot akhir 0.50/0.50 (formula K16)");
    }

    // ---------------- 2. Dataset 30 record ----------------
    DaftarTrip d;
    LaporanMuat lm = muatCsv(DATASET, d);
    cek(lm.berhasil && d.jumlah() == 30, "dataset 30 record termuat");
    LaporanSkor ls = hitungSemuaSkor(d);
    cek(ls.skor_akhir_dihitung == 30 && ls.dilewati == 0, "S dihitung untuk 30 record VALID");

    Node* n6 = d.cariNode("TRIP-006");
    cek(n6 != nullptr && dekat(n6->data.m1, 58.7479849083, 1e-9), "TRIP-006 M1 = 58.7479849083 (sama dgn tahap 06)");
    cek(n6 != nullptr && dekat(n6->data.m2, 75.4733851707, 1e-9), "TRIP-006 M2 = 75.4733851707 (sama dgn tahap 07)");
    cek(n6 != nullptr && dekat(n6->data.skor_akhir, 67.1106850395, 1e-9), "TRIP-006 S = 67.1106850395");
    cek(n6 != nullptr && dekat(n6->data.skor_akhir, 0.5 * n6->data.m1 + 0.5 * n6->data.m2, 1e-12),
        "S tidak dibulatkan sebelum disimpan");

    bool semuaRentang = true;
    for (Node* p = d.kepala(); p != nullptr; p = p->next) {
        double s = p->data.skor_akhir;
        if (!(s >= 0.0 && s <= 100.0)) semuaRentang = false;
    }
    cek(semuaRentang, "semua S dalam [0, 100]");

    std::vector<Candidate> r = bangunRanking(d);
    cek(r.size() == 30, "ranking berisi 30 record");
    bool urut = true;
    for (std::size_t i = 1; i < r.size(); ++i) {
        if (lebihDulu(r[i], r[i - 1])) urut = false;
    }
    cek(urut, "ranking terurut (S menurun, tie-break M2, id)");
    cek(!r.empty() && r[0].id_trip == "TRIP-005", "peringkat 1 = TRIP-005");
    cek(!r.empty() && r.back().id_trip == "TRIP-023", "peringkat terakhir = TRIP-023");
    int i6 = cariIdLinear(r, "TRIP-006");
    int i30 = cariIdLinear(r, "TRIP-030");
    cek(i6 >= 0 && i30 == i6 + 1, "TRIP-006 & TRIP-030 seri -> id menaik (006 dulu)");

    // ---------------- 3. resetSkor ----------------
    resetSkor(d);
    bool semuaNaN = true;
    for (Node* p = d.kepala(); p != nullptr; p = p->next) {
        if (!std::isnan(p->data.skor_akhir) || !std::isnan(p->data.m1) || p->data.sudah_dihitung) semuaNaN = false;
    }
    cek(semuaNaN, "resetSkor mengembalikan skor ke NaN");

    // ---------------- 4. Fixture non-VALID ----------------
    {
        DaftarTrip f;
        LaporanMuat lf = muatCsv(FIXTURE, f);
        LaporanSkor lsf = hitungSemuaSkor(f);
        HitungStatus h = hitungStatus(f);
        cek(lf.berhasil && h.valid == 1, "fixture: hanya 1 record VALID");
        cek(lsf.skor_akhir_dihitung == 1 && lsf.dilewati == f.jumlah() - 1, "fixture: S hanya untuk record VALID");
        bool nonValidNaN = true;
        for (Node* p = f.kepala(); p != nullptr; p = p->next) {
            if (p->data.status != Status::VALID && !std::isnan(p->data.skor_akhir)) nonValidNaN = false;
        }
        cek(nonValidNaN, "fixture: non-VALID tetap NaN (bukan 0)");
        cek(bangunRanking(f).size() == 1, "fixture: ranking hanya 1 record");
        std::ostringstream o;
        int nTolak = tampilkanDitolak(f, o);
        cek(nTolak == f.jumlah() - 1 && ada(o.str(), "TRIP-901") && ada(o.str(), "DATA_INCOMPLETE"),
            "fixture: alasan tidak masuk ranking ditampilkan");
    }

    // ---------------- 5. Pembaca input ----------------
    {
        std::istringstream in("abc\n\n99\n-1\n 7 \n");
        std::ostringstream out;
        int p = 0;
        cek(bacaPilihan(in, out, "> ", 0, 10, p) && p == 7, "bacaPilihan: lewati abc/kosong/99/-1, terima 7");
        cek(ada(out.str(), "bilangan bulat") && ada(out.str(), "di luar rentang"), "bacaPilihan: pesan error tampil");
        int q = 0;
        cek(!bacaPilihan(in, out, "> ", 0, 10, q), "bacaPilihan: EOF -> false (tidak loop)");
    }
    {
        std::istringstream in("abc\n12x\n45.5\n");
        std::ostringstream out;
        std::string s;
        cek(bacaAngkaAtauNA(in, out, "> ", false, s) && s == "45.5", "bacaAngkaAtauNA: tolak abc/12x, terima 45.5");
        std::istringstream in2("\nNA\n");
        cek(bacaAngkaAtauNA(in2, out, "> ", false, s) && s == "NA", "bacaAngkaAtauNA: tolak kosong, terima NA");
        std::istringstream in3("macet\nlancar\nsedang\n");
        cek(bacaKondisi(in3, out, "> ", false, s) && s == "sedang", "bacaKondisi: tolak macet/lancar, terima sedang");
        std::istringstream in4("\n\n");
        cek(!bacaTeksWajib(in4, out, "> ", s), "bacaTeksWajib: kosong terus lalu EOF -> false");
    }

    // ---------------- 6. Menu end-to-end ----------------
    {
        // Hitung skor, ranking, cari id & kondisi, tambah, ubah, hapus, keluar.
        std::string skrip =
            "5\n"                                   // hitung skor
            "6\n"                                   // ranking
            "7\n1\nTRIP-006\n"                      // cari id
            "7\n1\nTRIP-999\n"                      // cari id tidak ada
            "7\n2\nberat\n"                         // cari kondisi
            "1\nTRIP-031\n80\n6.5\nLancar\n"        // tambah VALID
            "1\nTRIP-031\n"                         // tambah duplikat -> ditolak
            "1\nTRIP-032\nNA\n3\nsedang\n"          // tambah DATA_INCOMPLETE
            "1\nTRIP-033\n1500\n90\npadat\n"        // tambah INVALID (di luar rentang)
            "3\nTRIP-031\n\n7\n\n"                  // ubah volume saja
            "6\n"                                   // ranking ulang
            "4\nTRIP-033\nn\n"                      // batal hapus
            "4\nTRIP-033\ny\n"                      // hapus
            "8\n9\n"                                // riwayat/simpan (tahap 09)
            "2\n"                                   // tampil
            "0\n";
        int perintah = 0, akhir = 0;
        std::string o = jalankanSkrip(DATASET, skrip, &perintah, &akhir);
        cek(perintah == 16, "e2e: 16 perintah menu dijalankan");
        cek(akhir == 32, "e2e: 30 + 3 tambah - 1 hapus = 32 record");
        cek(ada(o, "Skor akhir dihitung untuk 30 record VALID"), "e2e: hitung skor 30 VALID");
        cek(ada(o, "   1  TRIP-005"), "e2e: ranking menampilkan TRIP-005 di posisi 1");
        cek(ada(o, "S 67.11"), "e2e: cari TRIP-006 menampilkan S 67.11");
        cek(ada(o, "TRIP-999 tidak ditemukan (30 node diperiksa)"), "e2e: cari id tidak ada");
        cek(ada(o, "5 record dengan kondisi berat"), "e2e: cari kondisi berat = 5 record");
        cek(ada(o, "Ditambahkan TRIP-031 dengan status VALID"), "e2e: tambah VALID");
        cek(ada(o, "Ditolak: id TRIP-031 sudah ada"), "e2e: tambah duplikat ditolak");
        cek(ada(o, "Ditambahkan TRIP-032 dengan status DATA_INCOMPLETE"), "e2e: tambah NA -> DATA_INCOMPLETE");
        cek(ada(o, "Ditambahkan TRIP-033 dengan status INVALID"), "e2e: tambah di luar rentang -> INVALID");
        cek(ada(o, "Diubah TRIP-031, status sekarang VALID"), "e2e: ubah record");
        cek(ada(o, "Record: 33 (VALID 31, DATA_INCOMPLETE 1, INVALID 1)"), "e2e: header hitung status setelah tambah");
        cek(ada(o, "Batal hapus") && ada(o, "Dihapus TRIP-033"), "e2e: hapus dengan konfirmasi");
        cek(ada(o, "Tahap 09"), "e2e: riwayat/simpan dinyatakan belum tersedia");
        cek(ada(o, "Keluar."), "e2e: keluar normal");
    }
    {
        // Nilai yang dipertahankan saat ubah tidak berubah (presisi penuh).
        std::istringstream in("3\nTRIP-006\n\n\n\n0\n");
        std::ostringstream out;
        Aplikasi app(in, out);
        app.muat(DATASET);
        double jarakAwal = app.data().cariNode("TRIP-006")->data.jarak_km;
        double volAwal = app.data().cariNode("TRIP-006")->data.volume_liter;
        app.jalankan();
        Node* p = app.data().cariNode("TRIP-006");
        cek(p != nullptr && p->data.jarak_km == jarakAwal && p->data.volume_liter == volAwal,
            "ubah dengan Enter semua: nilai tetap persis sama");
    }
    {
        // Input rusak di menu utama, lalu EOF di tengah menu tambah.
        int perintah = 0;
        std::string o = jalankanSkrip(DATASET, "abc\n\n42\n-3\n1\nTRIP-040\n", &perintah);
        cek(ada(o, "bilangan bulat") && ada(o, "di luar rentang"), "menu: input nonangka/di luar menu ditolak");
        cek(ada(o, "Input habis (EOF)"), "menu: EOF di tengah tambah -> keluar rapi");
    }
    {
        // Langsung EOF.
        int perintah = -1;
        std::string o = jalankanSkrip(DATASET, "", &perintah);
        cek(perintah == 0 && ada(o, "Input habis (EOF)"), "menu: input kosong total -> keluar tanpa loop");
    }
    {
        // List kosong: semua menu tidak crash.
        int perintah = 0;
        std::string o = jalankanSkrip("", "2\n3\n4\n5\n6\n7\n0\n", &perintah);
        cek(perintah == 6, "list kosong: 6 menu dijalankan");
        cek(ada(o, "Data kosong. Gunakan menu 1") && ada(o, "ranking tidak bisa dibuat") &&
                ada(o, "tidak ada yang bisa dicari"),
            "list kosong: pesan jelas, tidak crash");
    }
    {
        // Muat file tidak ada: data lama dipertahankan.
        int akhir = 0;
        std::string o = jalankanSkrip(DATASET, "10\ntidak_ada.csv\n0\n", nullptr, &akhir);
        cek(ada(o, "Gagal memuat tidak_ada.csv") && akhir == 30, "muat gagal: data lama (30) dipertahankan");
        std::string o2 = jalankanSkrip(DATASET, "10\n" + std::string(FIXTURE) + "\n6\n0\n", nullptr, &akhir);
        cek(akhir == 13 && ada(o2, "Tidak masuk ranking") && ada(o2, "TRIP-12"),
            "muat fixture: ranking + daftar alasan ditolak");
    }

    std::cout << "\nRingkasan: " << g_lulus << " PASS, " << g_gagal << " FAIL\n";
    return g_gagal == 0 ? 0 : 1;
}
