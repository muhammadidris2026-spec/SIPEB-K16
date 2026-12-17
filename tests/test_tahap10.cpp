// tests/test_tahap10.cpp
// Tahap 10: pengujian fungsional dan algoritma berbasis test plan.
// Setiap kasus punya ID, tujuan, prasyarat, input, expected, dan actual.
// Hasil aktual ditulis otomatis ke docs/hasil_uji_tahap10.md (bukan diketik tangan).
// Jalankan dari root repo: make test10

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
#include "menu.h"
#include "ranking.h"
#include "riwayat.h"
#include "skor.h"
#include "skor_akhir.h"
#include "validasi.h"

namespace {

struct Kasus {
    std::string id, tujuan, prasyarat, input, expected, actual;
    bool lulus;
};

std::vector<Kasus> g_kasus;

void catat(const std::string& id, const std::string& tujuan, const std::string& prasyarat,
           const std::string& input, const std::string& expected, const std::string& actual, bool lulus) {
    g_kasus.push_back({id, tujuan, prasyarat, input, expected, actual, lulus});
    std::cout << (lulus ? "[PASS] " : "[FAIL] ") << id << " - " << tujuan << " | actual: " << actual << "\n";
}

std::string f(double v, int d = 2) {
    if (std::isnan(v)) return "NaN";
    std::ostringstream ss;
    ss << std::fixed << std::setprecision(d) << v;
    return ss.str();
}

std::string statusDari(const std::string& id, const std::string& j, const std::string& v, const std::string& k) {
    return statusKeTeks(buatCandidate(id, j, v, k).status);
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

std::string urutanId(const DaftarTrip& d) {
    std::string s;
    for (Node* p = d.kepala(); p != nullptr; p = p->next) {
        if (!s.empty()) s += " ";
        s += p->data.id_trip;
    }
    return s;
}

const char* DATASET = "data/dataset_synthetic.csv";
const char* FIXTURE = "data/test_fixture_invalid.csv";
const char* PRA_DATA = "dataset seed 42 dimuat";

}  // namespace

int main() {
    std::cout << "== Tahap 10: test plan fungsional & algoritma ==\n";

    // =================== D: dataset sintetis ===================
    DaftarTrip d;
    LaporanMuat lm = muatCsv(DATASET, d);
    {
        bool ok = lm.berhasil && d.jumlah() == 30 && lm.valid == 30;
        catat("TC-D01", "Dataset berisi tepat 30 record VALID", "make data", DATASET, "30 record, 30 VALID",
              std::to_string(d.jumlah()) + " record, " + std::to_string(lm.valid) + " VALID", ok);
    }
    {
        bool unik = true, urut = true;
        int i = 1;
        for (Node* p = d.kepala(); p != nullptr; p = p->next, ++i) {
            std::ostringstream id;
            id << "TRIP-" << std::setw(3) << std::setfill('0') << i;
            if (p->data.id_trip != id.str()) urut = false;
            for (Node* q = p->next; q != nullptr; q = q->next) {
                if (q->data.id_trip == p->data.id_trip) unik = false;
            }
        }
        catat("TC-D02", "ID unik dan berurutan TRIP-001..TRIP-030", PRA_DATA, "kolom id_trip",
              "30 ID unik, urut", std::string(unik ? "unik" : "ADA DUPLIKAT") + ", " + (urut ? "urut" : "TIDAK urut"),
              unik && urut);
    }
    {
        struct Profil { const char* k; double jmin, jmax; int kuota; };
        const Profil pr[] = {{"Lancar", 40, 180, 10}, {"sedang", 20, 120, 9}, {"padat", 8, 60, 6}, {"berat", 5, 40, 5}};
        bool rentang = true;
        int hit[4] = {0, 0, 0, 0};
        for (Node* p = d.kepala(); p != nullptr; p = p->next) {
            for (int k = 0; k < 4; ++k) {
                if (p->data.kondisi == pr[k].k) {
                    ++hit[k];
                    if (p->data.jarak_km < pr[k].jmin || p->data.jarak_km > pr[k].jmax) rentang = false;
                }
            }
        }
        catat("TC-D03", "Jarak tiap record sesuai rentang profil kondisinya", PRA_DATA,
              "Lancar 40-180, sedang 20-120, padat 8-60, berat 5-40 km", "semua dalam rentang",
              rentang ? "semua dalam rentang" : "ada di luar rentang", rentang);
        bool kuota = true;
        for (int k = 0; k < 4; ++k) kuota = kuota && hit[k] == pr[k].kuota;
        catat("TC-D04", "Semua kategori kondisi muncul sesuai kuota", PRA_DATA, "kolom kondisi", "10/9/6/5",
              std::to_string(hit[0]) + "/" + std::to_string(hit[1]) + "/" + std::to_string(hit[2]) + "/" +
                  std::to_string(hit[3]),
              kuota);
    }
    {
        double emin = 1e9, emax = -1e9;
        bool volOk = true;
        for (Node* p = d.kepala(); p != nullptr; p = p->next) {
            double e = p->data.jarak_km / p->data.volume_liter;
            if (e < emin) emin = e;
            if (e > emax) emax = e;
            if (!(p->data.volume_liter > 0 && p->data.volume_liter <= 200)) volOk = false;
        }
        // Volume dibulatkan 2 desimal, sehingga e bisa sedikit keluar dari batas generator [4, 22].
        bool ok = volOk && emin >= 3.9 && emax <= 22.5;
        catat("TC-D05", "Volume dalam (0,200] dan efisiensi turunan dalam batas generator", PRA_DATA,
              "e = jarak/volume", "volume sah, e dalam [4,22] (toleransi pembulatan)",
              "e " + f(emin) + "-" + f(emax) + (volOk ? ", volume sah" : ", volume TIDAK sah"), ok);
    }
    {
        const char* nama[] = {"Lancar", "sedang", "padat", "berat"};
        double rata[4] = {0, 0, 0, 0};
        int n[4] = {0, 0, 0, 0};
        for (Node* p = d.kepala(); p != nullptr; p = p->next) {
            for (int k = 0; k < 4; ++k) {
                if (p->data.kondisi == nama[k]) {
                    rata[k] += p->data.jarak_km / p->data.volume_liter;
                    ++n[k];
                }
            }
        }
        for (int k = 0; k < 4; ++k) rata[k] /= n[k];
        bool ok = rata[0] > rata[1] && rata[1] > rata[2] && rata[2] > rata[3];
        catat("TC-D06", "Relasi sintetis: kondisi makin berat -> rata-rata km/L makin rendah", PRA_DATA,
              "rata-rata e per kondisi", "Lancar > sedang > padat > berat",
              f(rata[0]) + " > " + f(rata[1]) + " > " + f(rata[2]) + " > " + f(rata[3]), ok);
    }
    {
        double sx = 0, sy = 0, sxx = 0, syy = 0, sxy = 0;
        int n = 0;
        for (Node* p = d.kepala(); p != nullptr; p = p->next, ++n) {
            double x = p->data.jarak_km, y = p->data.volume_liter;
            sx += x; sy += y; sxx += x * x; syy += y * y; sxy += x * y;
        }
        double r = (n * sxy - sx * sy) / std::sqrt((n * sxx - sx * sx) * (n * syy - sy * sy));
        catat("TC-D07", "Relasi sintetis: volume naik seiring jarak", PRA_DATA, "korelasi Pearson jarak-volume",
              "r > 0.8", "r = " + f(r, 3), r > 0.8);
    }
    {
        Node* a = d.cariNode("TRIP-006");
        Node* b = d.cariNode("TRIP-030");
        bool ok = a && b && a->data.jarak_km == b->data.jarak_km && a->data.volume_liter == b->data.volume_liter &&
                  a->data.kondisi == b->data.kondisi;
        catat("TC-D08", "Kasus seri sengaja: TRIP-030 sama dengan TRIP-006", PRA_DATA, "TRIP-006, TRIP-030",
              "jarak, volume, kondisi identik", ok ? "identik (49.2 km, 4.16 L, sedang)" : "berbeda", ok);
    }

    // =================== V: validasi & nilai batas ===================
    struct KV { const char* id; const char* tujuan; const char* j; const char* v; const char* k; const char* exp; };
    const KV kv[] = {
        {"TC-V01", "Batas atas jarak 1000 km masih VALID", "1000", "50", "Lancar", "VALID"},
        {"TC-V02", "Jarak sedikit di atas 1000 km -> INVALID", "1000.01", "50", "Lancar", "INVALID"},
        {"TC-V03", "Jarak 0 -> INVALID (cegah bagi nol)", "0", "5", "sedang", "INVALID"},
        {"TC-V04", "Jarak positif terkecil -> VALID", "0.001", "0.001", "sedang", "VALID"},
        {"TC-V05", "Batas atas volume 200 L masih VALID", "900", "200", "padat", "VALID"},
        {"TC-V06", "Volume sedikit di atas 200 L -> INVALID", "900", "200.01", "padat", "INVALID"},
        {"TC-V07", "Volume 0 -> INVALID (cegah bagi nol)", "50", "0", "berat", "INVALID"},
        {"TC-V08", "Jarak negatif -> INVALID", "-12", "1.5", "padat", "INVALID"},
        {"TC-V09", "Penanda NA -> DATA_INCOMPLETE, bukan 0", "NA", "5", "sedang", "DATA_INCOMPLETE"},
        {"TC-V10", "Field kosong -> DATA_INCOMPLETE", "45", "", "Lancar", "DATA_INCOMPLETE"},
        {"TC-V11", "Kondisi kosong -> DATA_INCOMPLETE", "45", "3", "", "DATA_INCOMPLETE"},
        {"TC-V12", "Teks bukan angka -> INVALID", "abc", "3.5", "sedang", "INVALID"},
        {"TC-V13", "Angka heksadesimal ditolak -> INVALID", "0x10", "2", "sedang", "INVALID"},
        {"TC-V14", "Spasi di depan angka ditolak -> INVALID", " 45", "3", "sedang", "INVALID"},
        {"TC-V15", "Teks inf/nan -> INVALID", "inf", "nan", "sedang", "INVALID"},
        {"TC-V16", "Notasi ilmiah desimal diterima", "1e2", "8", "sedang", "VALID"},
        {"TC-V17", "Kondisi huruf kecil salah (lancar) -> INVALID", "40", "3.5", "lancar", "INVALID"},
        {"TC-V18", "Kondisi tak dikenal (macet) -> INVALID", "40", "3.5", "macet", "INVALID"},
    };
    for (const KV& x : kv) {
        std::string act = statusDari("TRIP-100", x.j, x.v, x.k);
        catat(x.id, x.tujuan, "-",
              std::string("jarak=\"") + x.j + "\" volume=\"" + x.v + "\" kondisi=\"" + x.k + "\"", x.exp, act,
              act == x.exp);
    }
    {
        std::string a = statusDari("TRIP-12", "40", "3", "sedang");
        std::string b = statusDari("trip-001", "40", "3", "sedang");
        catat("TC-V19", "Format id salah -> INVALID", "-", "TRIP-12, trip-001", "INVALID, INVALID", a + ", " + b,
              a == "INVALID" && b == "INVALID");
    }

    // =================== L: pointer & linked list (CRUD) ===================
    {
        DaftarTrip l;
        bool kosongOk = l.kosong() && l.cariNode("TRIP-001") == nullptr && !l.hapus("TRIP-001") &&
                        !l.ubah("TRIP-001", trip("TRIP-001", 1, 1, "Lancar")) && l.hitungUlang() == 0;
        catat("TC-L01", "Operasi pada list kosong tidak crash", "list baru", "cari/hapus/ubah TRIP-001",
              "semua gagal dengan aman, jumlah 0", kosongOk ? "aman, jumlah 0" : "tidak sesuai", kosongOk);

        l.tambahBelakang(trip("TRIP-001", 50, 4, "Lancar"));
        l.tambahBelakang(trip("TRIP-002", 60, 5, "sedang"));
        l.tambahBelakang(trip("TRIP-003", 70, 6, "padat"));
        bool dup = !l.tambahBelakang(trip("TRIP-002", 1, 1, "berat")) && l.cariNode("TRIP-002")->data.jarak_km == 60;
        catat("TC-L02", "Tambah id duplikat ditolak, data lama utuh", "3 node", "tambah TRIP-002 lagi",
              "ditolak, jarak TRIP-002 tetap 60", dup ? "ditolak, tetap 60" : "tertimpa", dup);

        Node* alamat = l.cariNode("TRIP-002");
        l.ubah("TRIP-002", trip("TRIP-002", 65, 5, "sedang"));
        bool ptr = l.cariNode("TRIP-002") == alamat && alamat->data.jarak_km == 65;
        catat("TC-L03", "Ubah lewat pointer: node sama, nilai baru", "3 node", "ubah TRIP-002 jarak 65",
              "alamat node sama, jarak 65", ptr ? "alamat sama, jarak 65" : "salah", ptr);

        l.hapus("TRIP-002");
        bool tengah = urutanId(l) == "TRIP-001 TRIP-003" && l.jumlah() == 2;
        l.hapus("TRIP-003");
        bool ekor = l.ekor() != nullptr && l.ekor()->data.id_trip == "TRIP-001";
        l.hapus("TRIP-001");
        bool habis = l.kosong() && l.ekor() == nullptr && l.jumlah() == 0;
        catat("TC-L04", "Hapus tengah, ekor, lalu kepala", "3 node", "hapus 002, 003, 001",
              "urutan & tail benar, list kosong", (tengah && ekor && habis) ? "benar, list kosong" : "salah",
              tengah && ekor && habis);
        bool tidakAda = d.cariNode("TRIP-999") == nullptr;
        catat("TC-L05", "Cari id tidak ada -> nullptr", PRA_DATA, "TRIP-999", "nullptr",
              tidakAda ? "nullptr" : "ditemukan", tidakAda);
    }

    // =================== S: M1, M2, skor akhir ===================
    LaporanSkor ls = hitungSemuaSkor(d);
    {
        Node* n6 = d.cariNode("TRIP-006");
        catat("TC-S01", "M1 TRIP-006 sesuai hitung manual", PRA_DATA + std::string(", skor dihitung"), "TRIP-006",
              "58.7479849083", f(n6->data.m1, 10), std::fabs(n6->data.m1 - 58.7479849083) < 1e-9);
        catat("TC-S02", "M2 TRIP-006 sesuai hitung manual", "skor dihitung", "TRIP-006", "75.4733851707",
              f(n6->data.m2, 10), std::fabs(n6->data.m2 - 75.4733851707) < 1e-9);
        catat("TC-S03", "S = 0.50*M1 + 0.50*M2 untuk TRIP-006", "skor dihitung", "TRIP-006", "67.1106850395",
              f(n6->data.skor_akhir, 10), std::fabs(n6->data.skor_akhir - 67.1106850395) < 1e-9);
        bool bobot = BOBOT_M1_JARAK + BOBOT_M1_VOLUME + BOBOT_M1_KONDISI == 100.0 &&
                     BOBOT_M2_EFISIENSI + BOBOT_M2_KONSUMSI + BOBOT_M2_DEVIASI == 100.0 &&
                     BOBOT_AKHIR_M1 + BOBOT_AKHIR_M2 == 1.0;
        catat("TC-S04", "Total bobot M1, M2, dan skor akhir", "-", "konstanta bobot", "100, 100, 1.0",
              bobot ? "100, 100, 1.0" : "tidak sesuai", bobot);
        bool rentang = ls.skor_akhir_dihitung == 30;
        for (Node* p = d.kepala(); p != nullptr; p = p->next) {
            if (!(p->data.skor_akhir >= 0 && p->data.skor_akhir <= 100)) rentang = false;
        }
        catat("TC-S05", "30 record mendapat S dalam [0,100]", "skor dihitung", "30 record", "30 skor dalam [0,100]",
              std::to_string(ls.skor_akhir_dihitung) + " skor" + (rentang ? ", semua dalam rentang" : ""), rentang);
    }
    {
        DaftarTrip fx;
        muatCsv(FIXTURE, fx);
        LaporanSkor lf = hitungSemuaSkor(fx);
        bool nan = true;
        for (Node* p = fx.kepala(); p != nullptr; p = p->next) {
            if (p->data.status != Status::VALID && !std::isnan(p->data.skor_akhir)) nan = false;
        }
        catat("TC-S06", "Record INVALID/DATA_INCOMPLETE tidak diberi skor (tetap NaN, bukan 0)", "fixture dimuat",
              FIXTURE, "12 dilewati, skornya NaN",
              std::to_string(lf.dilewati) + " dilewati" + (nan ? ", NaN" : ", ADA ANGKA"), nan && lf.dilewati == 12);
    }
    {
        DaftarTrip s;
        s.tambahBelakang(trip("TRIP-001", 60, 5, "sedang"));
        s.tambahBelakang(trip("TRIP-002", 60, 5, "sedang"));
        hitungSemuaSkor(s);
        Candidate& c = s.kepala()->data;
        // max == min di semua indikator numerik -> 50; kondisi sedang = 75.
        double m1 = 0.5 * 50 + 0.3 * 50 + 0.2 * 75;
        bool ok = c.skor_volume == 50 && c.skor_efisiensi == 50 && c.skor_konsumsi100 == 50 && c.skor_deviasi == 50 &&
                  std::fabs(c.m1 - m1) < 1e-12 && std::fabs(c.m2 - 50) < 1e-12;
        catat("TC-S07", "max == min -> skor indikator 50 tanpa bagi nol", "2 record identik", "60 km, 5 L, sedang",
              "indikator 50, M1 55.00, M2 50.00", "M1 " + f(c.m1) + ", M2 " + f(c.m2), ok);
    }

    // =================== R: sorting & searching ===================
    std::vector<Candidate> r = bangunRanking(d);
    {
        bool urut = true;
        for (std::size_t i = 1; i < r.size(); ++i) {
            if (r[i].skor_akhir > r[i - 1].skor_akhir + EPS_SKOR) urut = false;
        }
        catat("TC-R01", "Ranking Selection Sort: S menurun", "skor dihitung", "30 record VALID",
              "S tidak naik dari atas ke bawah; no.1 TRIP-005, terakhir TRIP-023",
              std::string(urut ? "menurun" : "TIDAK menurun") + "; " + r.front().id_trip + " " +
                  f(r.front().skor_akhir) + " ... " + r.back().id_trip + " " + f(r.back().skor_akhir),
              urut && r.front().id_trip == "TRIP-005" && r.back().id_trip == "TRIP-023");
        int a = cariIdLinear(r, "TRIP-006");
        int b = cariIdLinear(r, "TRIP-030");
        catat("TC-R02", "Tie-break: S dan M2 sama -> id menaik", "skor dihitung", "TRIP-006 vs TRIP-030",
              "TRIP-006 tepat di atas TRIP-030",
              "posisi " + std::to_string(a + 1) + " dan " + std::to_string(b + 1), a >= 0 && b == a + 1);
    }
    {
        std::vector<Candidate> v;
        long p = urutkanRanking(v);
        std::vector<Candidate> satu = {trip("TRIP-001", 50, 4, "Lancar")};
        long q = urutkanRanking(satu);
        catat("TC-R03", "Sorting data kosong dan satu elemen", "-", "0 dan 1 elemen", "0 perbandingan, tidak crash",
              std::to_string(p) + " dan " + std::to_string(q) + " perbandingan", p == 0 && q == 0);
        long n = 0;
        std::vector<Candidate> salinan = r;
        n = urutkanRanking(salinan);
        catat("TC-R04", "Jumlah perbandingan Selection Sort n=30", "ranking 30", "30 record", "n(n-1)/2 = 435",
              std::to_string(n), n == 435);
    }
    {
        DaftarTrip fx;
        muatCsv(FIXTURE, fx);
        hitungSemuaSkor(fx);
        std::vector<Candidate> rf = bangunRanking(fx);
        catat("TC-R05", "Ranking hanya berisi record VALID", "fixture dimuat", FIXTURE, "1 record (TRIP-001)",
              std::to_string(rf.size()) + " record" + (rf.size() == 1 ? " (" + rf[0].id_trip + ")" : ""),
              rf.size() == 1 && rf[0].id_trip == "TRIP-001");
        DaftarTrip kosong;
        std::ostringstream o;
        tampilkanRanking(kosong, o);
        catat("TC-R06", "Ranking list kosong memberi pesan", "list kosong", "-", "pesan ranking kosong",
              o.str().substr(0, o.str().find('\n')), o.str().find("Ranking kosong") != std::string::npos);
    }
    {
        int awal = cariIdLinear(r, r.front().id_trip);
        int akhir = cariIdLinear(r, r.back().id_trip);
        int tidak = cariIdLinear(r, "TRIP-999");
        int kosong = cariIdLinear(r, "");
        catat("TC-R07", "Linear Search: awal, akhir, tidak ada, id kosong", "ranking 30", "4 kunci", "0, 29, -1, -1",
              std::to_string(awal) + ", " + std::to_string(akhir) + ", " + std::to_string(tidak) + ", " +
                  std::to_string(kosong),
              awal == 0 && akhir == 29 && tidak == -1 && kosong == -1);
        std::size_t berat = cariKondisiLinear(d, "berat").size();
        std::size_t macet = cariKondisiLinear(d, "macet").size();
        catat("TC-R08", "Linear Search kondisi", PRA_DATA, "berat, macet", "5, 0",
              std::to_string(berat) + ", " + std::to_string(macet), berat == 5 && macet == 0);
    }

    // =================== K: stack ===================
    {
        StackAksi s;
        Aksi a, keluar;
        bool under = !s.pop(keluar) && s.peek() == nullptr;
        a.id_trip = "A"; s.push(a);
        a.id_trip = "B"; s.push(a);
        a.id_trip = "C"; s.push(a);
        std::string urut;
        while (s.pop(keluar)) urut += keluar.id_trip;
        catat("TC-K01", "Stack LIFO dan underflow", "stack kosong", "push A,B,C lalu pop semua", "pop kosong ditolak; CBA",
              std::string(under ? "ditolak; " : "TIDAK ditolak; ") + urut, under && urut == "CBA");
        int masuk = 0;
        for (int i = 0; i < 60; ++i) {
            if (s.push(a)) ++masuk;
        }
        catat("TC-K02", "Stack overflow pada kapasitas tetap", "stack kosong", "push 60 kali", "50 diterima, sisanya ditolak",
              std::to_string(masuk) + " diterima", masuk == StackAksi::KAPASITAS && s.isFull());
    }
    {
        DaftarTrip l;
        l.tambahBelakang(trip("TRIP-001", 50, 4, "Lancar"));
        l.tambahBelakang(trip("TRIP-002", 60, 5, "sedang"));
        l.tambahBelakang(trip("TRIP-003", 70, 6, "padat"));
        StackAksi s;
        Aksi h;
        h.jenis = JenisAksi::HAPUS;
        h.id_trip = "TRIP-002";
        h.posisi = l.posisi("TRIP-002");
        h.sebelum = l.cariNode("TRIP-002")->data;
        l.hapus("TRIP-002");
        s.push(h);
        std::string pesan;
        undoAksi(s, l, pesan);
        catat("TC-K03", "Undo hapus mengembalikan record ke posisi semula", "3 node", "hapus TRIP-002 lalu undo",
              "TRIP-001 TRIP-002 TRIP-003", urutanId(l), urutanId(l) == "TRIP-001 TRIP-002 TRIP-003");
    }

    // =================== F: simpan / muat ===================
    {
        std::string err;
        simpanCsv("build/t10_rt.csv", d, err);
        DaftarTrip b;
        LaporanMuat l2 = muatTransaksional("build/t10_rt.csv", b);
        bool sama = l2.berhasil && b.jumlah() == d.jumlah();
        for (Node *p = d.kepala(), *q = b.kepala(); sama && p != nullptr; p = p->next, q = q->next) {
            sama = p->data.id_trip == q->data.id_trip && p->data.jarak_km == q->data.jarak_km &&
                   p->data.volume_liter == q->data.volume_liter && p->data.kondisi == q->data.kondisi;
        }
        catat("TC-F01", "Round-trip simpan lalu muat", PRA_DATA, "build/t10_rt.csv", "30 record identik",
              sama ? "30 record identik" : "berbeda", sama);
        LaporanMuat l3 = muatTransaksional("build/tidak_ada_t10.csv", b);
        catat("TC-F02", "Muat file tidak ada: data aktif tetap", "30 record aktif", "build/tidak_ada_t10.csv",
              "gagal, tetap 30 record", std::string(l3.berhasil ? "berhasil" : "gagal") + ", " + std::to_string(b.jumlah()),
              !l3.berhasil && b.jumlah() == 30);
        {
            std::ofstream o("build/t10_dup.csv");
            o << "id_trip,jarak_km,volume_liter,kondisi\nTRIP-001,50,4,Lancar\nTRIP-001,60,5,sedang\n";
        }
        LaporanMuat l4 = muatTransaksional("build/t10_dup.csv", b);
        catat("TC-F03", "Muat file dengan id duplikat ditolak utuh", "30 record aktif", "2 baris TRIP-001",
              "gagal, tetap 30 record", std::string(l4.berhasil ? "berhasil" : "gagal") + ", " + std::to_string(b.jumlah()),
              !l4.berhasil && b.jumlah() == 30);
        bool tulis = !simpanCsv("build/folder_tidak_ada_t10/x.csv", d, err);
        catat("TC-F04", "Error tulis dilaporkan", PRA_DATA, "folder tidak ada", "simpan gagal dengan pesan",
              tulis ? "gagal: " + err : "berhasil", tulis && !err.empty());
    }

    // =================== M: menu ===================
    {
        std::istringstream in("abc\n99\n\n5\n6\n7\n1\nTRIP-005\n");
        std::ostringstream out;
        Aplikasi app(in, out);
        app.muat(DATASET);
        int n = app.jalankan();
        std::string o = out.str();
        bool ok = n == 3 && o.find("bilangan bulat") != std::string::npos &&
                  o.find("di luar rentang") != std::string::npos && o.find("Input habis (EOF)") != std::string::npos &&
                  o.find("Ditemukan setelah 5 node: TRIP-005") != std::string::npos;
        catat("TC-M01", "Menu: input salah ditolak, alur hitung-ranking-cari, EOF keluar rapi", "aplikasi + dataset",
              "abc, 99, kosong, 5, 6, 7/1/TRIP-005, EOF", "3 perintah jalan, pesan error, keluar EOF",
              std::to_string(n) + " perintah" + (ok ? ", sesuai" : ", tidak sesuai"), ok);
    }

    // =================== Tulis laporan ===================
    int lulus = 0;
    for (const Kasus& k : g_kasus) {
        if (k.lulus) ++lulus;
    }
    std::ofstream md("docs/hasil_uji_tahap10.md");
    md << "# Hasil uji tahap 10 (dibuat otomatis oleh `make test10`)\n\n"
       << "File ini ditulis oleh `tests/test_tahap10.cpp` saat dijalankan. Kolom *Actual* adalah keluaran program, "
       << "bukan ketikan manual.\n\n"
       << "Ringkasan: **" << lulus << " PASS, " << (g_kasus.size() - lulus) << " FAIL** dari " << g_kasus.size()
       << " kasus.\n\n"
       << "| ID | Tujuan | Prasyarat | Input | Expected | Actual | Status |\n|---|---|---|---|---|---|---|\n";
    for (const Kasus& k : g_kasus) {
        md << "| " << k.id << " | " << k.tujuan << " | " << k.prasyarat << " | " << k.input << " | " << k.expected
           << " | " << k.actual << " | " << (k.lulus ? "PASS" : "**FAIL**") << " |\n";
    }
    md.close();

    std::cout << "\nLaporan: docs/hasil_uji_tahap10.md\n";
    std::cout << "Ringkasan: " << lulus << " PASS, " << (g_kasus.size() - lulus) << " FAIL\n";
    return lulus == static_cast<int>(g_kasus.size()) ? 0 : 1;
}
