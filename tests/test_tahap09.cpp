// tests/test_tahap09.cpp
// Uji tahap 09: stack manual (push/pop/peek/isEmpty/overflow), riwayat + undo,
// simpan/muat CSV transaksional, error file, dan round-trip.
// Jalankan dari root repo: make test09 (berkas sementara ditulis di build/).

#include <cmath>
#include <cstdio>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

#include "candidate.h"
#include "csv_loader.h"
#include "linked_list.h"
#include "menu.h"
#include "riwayat.h"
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

bool ada(const std::string& teks, const std::string& potongan) {
    return teks.find(potongan) != std::string::npos;
}

void tulisFile(const std::string& path, const std::string& isi) {
    std::ofstream out(path);
    out << isi;
}

std::string bacaFile(const std::string& path) {
    std::ifstream in(path);
    std::ostringstream ss;
    ss << in.rdbuf();
    return ss.str();
}

bool samaAngka(double a, double b) {
    return (std::isnan(a) && std::isnan(b)) || a == b;
}

// Bandingkan dua list record per record (id, angka persis, kondisi, status, alasan, urutan).
bool listSama(const DaftarTrip& a, const DaftarTrip& b, std::string& beda) {
    if (a.jumlah() != b.jumlah()) {
        beda = "jumlah " + std::to_string(a.jumlah()) + " vs " + std::to_string(b.jumlah());
        return false;
    }
    Node* p = a.kepala();
    Node* q = b.kepala();
    while (p != nullptr && q != nullptr) {
        const Candidate& x = p->data;
        const Candidate& y = q->data;
        if (x.id_trip != y.id_trip || !samaAngka(x.jarak_km, y.jarak_km) ||
            !samaAngka(x.volume_liter, y.volume_liter) || x.kondisi != y.kondisi || x.status != y.status ||
            x.alasan_status != y.alasan_status) {
            beda = x.id_trip + " vs " + y.id_trip;
            return false;
        }
        p = p->next;
        q = q->next;
    }
    return true;
}

std::string urutanId(const DaftarTrip& d) {
    std::string s;
    for (Node* p = d.kepala(); p != nullptr; p = p->next) {
        s += p->data.id_trip + " ";
    }
    return s;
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

const char* DATASET = "data/dataset_synthetic.csv";
const char* FIXTURE = "data/test_fixture_invalid.csv";

}  // namespace

int main() {
    std::cout << "== Tahap 09: stack, riwayat, file handling ==\n";

    // ---------------- 1. Stack manual ----------------
    {
        StackAksi s;
        cek(s.isEmpty() && s.size() == 0 && s.peek() == nullptr, "stack baru kosong, peek = nullptr");
        Aksi keluar;
        cek(!s.pop(keluar), "pop pada stack kosong ditolak (underflow)");
        const char* ids[] = {"TRIP-001", "TRIP-002", "TRIP-003"};
        for (int i = 0; i < 3; ++i) {
            Aksi a;
            a.id_trip = ids[i];
            s.push(a);
        }
        cek(s.size() == 3 && s.peek() != nullptr && s.peek()->id_trip == "TRIP-003", "peek = elemen terakhir di-push");
        cek(s.size() == 3, "peek tidak mengubah ukuran");
        std::string urut;
        while (s.pop(keluar)) {
            urut += keluar.id_trip + " ";
        }
        cek(urut == "TRIP-003 TRIP-002 TRIP-001 ", "pop keluar terbalik dari push (LIFO)");
        cek(s.isEmpty(), "stack kosong setelah semua di-pop");

        int masuk = 0;
        for (int i = 0; i < StackAksi::KAPASITAS + 5; ++i) {
            Aksi a;
            a.id_trip = "X" + std::to_string(i);
            if (s.push(a)) ++masuk;
        }
        cek(masuk == StackAksi::KAPASITAS && s.isFull(), "push ke-51 ditolak (overflow), kapasitas 50");
        cek(s.peek()->id_trip == "X49", "isi tetap utuh setelah overflow");
        s.kosongkan();
        cek(s.isEmpty(), "kosongkan()");
    }

    // ---------------- 2. Undo pada linked list ----------------
    {
        DaftarTrip d;
        d.tambahBelakang(trip("TRIP-001", 50, 4, "Lancar"));
        d.tambahBelakang(trip("TRIP-002", 60, 5, "sedang"));
        d.tambahBelakang(trip("TRIP-003", 70, 6, "padat"));
        StackAksi r;
        std::string pesan;

        // hapus tengah lalu undo -> kembali ke posisi semula
        Aksi h;
        h.jenis = JenisAksi::HAPUS;
        h.id_trip = "TRIP-002";
        h.posisi = d.posisi("TRIP-002");
        h.sebelum = d.cariNode("TRIP-002")->data;
        d.hapus("TRIP-002");
        r.push(h);
        // ubah TRIP-003
        Aksi u;
        u.jenis = JenisAksi::UBAH;
        u.id_trip = "TRIP-003";
        u.sebelum = d.cariNode("TRIP-003")->data;
        d.ubah("TRIP-003", trip("TRIP-003", 99, 9, "berat"));
        r.push(u);
        // tambah TRIP-004
        d.tambahBelakang(trip("TRIP-004", 80, 7, "Lancar"));
        Aksi t;
        t.jenis = JenisAksi::TAMBAH;
        t.id_trip = "TRIP-004";
        r.push(t);
        cek(urutanId(d) == "TRIP-001 TRIP-003 TRIP-004 ", "kondisi setelah hapus, ubah, tambah");

        cek(undoAksi(r, d, pesan) && d.cariNode("TRIP-004") == nullptr, "undo 1 (LIFO): TAMBAH dibatalkan dulu");
        cek(undoAksi(r, d, pesan) && d.cariNode("TRIP-003")->data.jarak_km == 70.0 &&
                d.cariNode("TRIP-003")->data.kondisi == "padat",
            "undo 2: UBAH dikembalikan ke nilai lama");
        cek(undoAksi(r, d, pesan) && urutanId(d) == "TRIP-001 TRIP-002 TRIP-003 ",
            "undo 3: HAPUS dikembalikan ke posisi tengah");
        cek(d.jumlah() == 3 && d.hitungUlang() == 3 && d.ekor()->data.id_trip == "TRIP-003", "jumlah & tail konsisten");
        cek(!undoAksi(r, d, pesan) && ada(pesan, "riwayat kosong"), "undo saat riwayat kosong ditolak");

        // sisipkan di depan dan di belakang
        d.hapus("TRIP-001");
        cek(d.sisipkan(0, trip("TRIP-001", 50, 4, "Lancar")) && d.kepala()->data.id_trip == "TRIP-001",
            "sisipkan posisi 0 (head)");
        cek(d.sisipkan(99, trip("TRIP-009", 50, 4, "Lancar")) && d.ekor()->data.id_trip == "TRIP-009",
            "sisipkan posisi > jumlah (tail)");
        cek(!d.sisipkan(1, trip("TRIP-002", 1, 1, "Lancar")) && d.jumlah() == 4, "sisipkan id duplikat ditolak");
    }

    // ---------------- 3. CSV quoting ----------------
    {
        cek(kutipCsv("TRIP-001") == "TRIP-001", "kutipCsv: teks biasa tanpa kutip");
        cek(kutipCsv("a,b") == "\"a,b\"", "kutipCsv: koma dikutip");
        cek(kutipCsv("x\"y") == "\"x\"\"y\"", "kutipCsv: tanda kutip digandakan");
        std::vector<std::string> k;
        cek(pecahCsvKetat("\"a,b\",\"x\"\"y\",3", k) && k.size() == 3 && k[0] == "a,b" && k[1] == "x\"y",
            "pecahCsvKetat membaca field berkutip");
        cek(!pecahCsvKetat("\"tidak ditutup,1,2", k), "pecahCsvKetat: kutip tidak ditutup = rusak");
        cek(angkaCsv(49.2, "") == "49.2", "angkaCsv: 49.2 ditulis pendek");
        double sepertiga = 1.0 / 3.0;
        cek(std::strtod(angkaCsv(sepertiga, "").c_str(), nullptr) == sepertiga, "angkaCsv: 1/3 round-trip persis");
        cek(angkaCsv(std::nan(""), "abc") == "abc" && angkaCsv(std::nan(""), "") == "NA",
            "angkaCsv: NaN -> teks asli atau NA");
    }

    // ---------------- 4. Round-trip ----------------
    {
        DaftarTrip asli;
        muatCsv(DATASET, asli);
        std::string err;
        cek(simpanCsv("build/rt_dataset.csv", asli, err), "simpan dataset 30 record");
        DaftarTrip baca;
        LaporanMuat lm = muatTransaksional("build/rt_dataset.csv", baca);
        std::string beda;
        cek(lm.berhasil && listSama(asli, baca, beda), "round-trip dataset: 30 record identik " + beda);

        DaftarTrip fx;
        muatCsv(FIXTURE, fx);
        cek(simpanCsv("build/rt_fixture.csv", fx, err), "simpan fixture (non-VALID)");
        DaftarTrip fx2;
        lm = muatTransaksional("build/rt_fixture.csv", fx2);
        cek(lm.berhasil && listSama(fx, fx2, beda), "round-trip fixture: status & alasan identik " + beda);

        DaftarTrip aneh;
        aneh.tambahBelakang(buatCandidate("TRIP,X\"1", "40", "3.5", "sedang"));
        aneh.tambahBelakang(trip("TRIP-002", 1.0 / 3.0, 0.1 + 0.2, "Lancar"));
        cek(simpanCsv("build/rt_aneh.csv", aneh, err), "simpan id berisi koma & kutip");
        DaftarTrip aneh2;
        lm = muatTransaksional("build/rt_aneh.csv", aneh2);
        cek(lm.berhasil && listSama(aneh, aneh2, beda), "round-trip escaping + angka desimal panjang " + beda);
        cek(ada(bacaFile("build/rt_aneh.csv"), "\"TRIP,X\"\"1\""), "file berisi field berkutip yang benar");

        // simpan dua kali -> isi sama (deterministik)
        simpanCsv("build/rt_dataset2.csv", baca, err);
        cek(bacaFile("build/rt_dataset.csv") == bacaFile("build/rt_dataset2.csv"), "simpan ulang hasil muat = file identik");
    }

    // ---------------- 5. Load transaksional: error ----------------
    {
        DaftarTrip aktif;
        muatCsv(DATASET, aktif);
        std::string sebelum = urutanId(aktif);
        struct Kasus {
            std::string nama, path, isi;
        };
        std::vector<Kasus> kasus = {
            {"file tidak ditemukan", "build/tidak_ada_sama_sekali.csv", ""},
            {"file kosong", "build/t9_kosong.csv", ""},
            {"header saja (0 record)", "build/t9_header.csv", "id_trip,jarak_km,volume_liter,kondisi\n"},
            {"header salah", "build/t9_headersalah.csv", "id,jarak,volume\nTRIP-001,1,1\n"},
            {"field kurang", "build/t9_kurang.csv",
             "id_trip,jarak_km,volume_liter,kondisi\nTRIP-001,50,4,Lancar\nTRIP-002,60,5\n"},
            {"id duplikat", "build/t9_dup.csv",
             "id_trip,jarak_km,volume_liter,kondisi\nTRIP-001,50,4,Lancar\nTRIP-001,60,5,sedang\n"},
            {"baris rusak (kutip)", "build/t9_rusak.csv",
             "id_trip,jarak_km,volume_liter,kondisi\nTRIP-001,50,4,Lancar\n\"TRIP-002,60,5,sedang\n"},
        };
        for (const Kasus& k : kasus) {
            if (k.path != "build/tidak_ada_sama_sekali.csv") {
                tulisFile(k.path, k.isi);
            }
            LaporanMuat lm = muatTransaksional(k.path, aktif);
            cek(!lm.berhasil && aktif.jumlah() == 30 && urutanId(aktif) == sebelum,
                "muat gagal (" + k.nama + "): data aktif 30 record tidak berubah");
        }
        LaporanMuat lm = muatTransaksional("build/t9_dup.csv", aktif);
        bool adaPesanBaris = false;
        for (const std::string& p : lm.pesan) {
            if (ada(p, "baris 3") && ada(p, "duplikat")) adaPesanBaris = true;
        }
        cek(adaPesanBaris, "pesan error menyebut nomor baris duplikat");

        tulisFile("build/t9_ok.csv", "id_trip,jarak_km,volume_liter,kondisi\nTRIP-001,50,4,Lancar\nTRIP-002,NA,5,sedang\n");
        lm = muatTransaksional("build/t9_ok.csv", aktif);
        cek(lm.berhasil && aktif.jumlah() == 2 && aktif.cariNode("TRIP-002")->data.status == Status::DATA_INCOMPLETE,
            "muat sukses mengganti data aktif (record NA tetap dimuat sebagai DATA_INCOMPLETE)");
    }

    // ---------------- 6. Error tulis ----------------
    {
        DaftarTrip d;
        muatCsv(DATASET, d);
        std::string err;
        cek(!simpanCsv("build/folder_tidak_ada/x.csv", d, err) && !err.empty(), "simpan ke folder tidak ada -> error");
        tulisFile("build/t9_lama.csv", "ISI LAMA\n");
        std::ofstream kunci("build/t9_lama.csv.tmp");  // file .tmp biasa, tetap bisa ditimpa
        kunci.close();
        cek(simpanCsv("build/t9_lama.csv", d, err) && ada(bacaFile("build/t9_lama.csv"), "TRIP-030"),
            "simpan menimpa file lama secara utuh");
        std::ifstream tmp("build/t9_lama.csv.tmp");
        cek(!tmp.good(), "file sementara .tmp tidak tertinggal");
    }

    // ---------------- 7. Menu end-to-end ----------------
    {
        std::remove("build/e2e09.csv");
        std::string skrip =
            "8\n"                                  // riwayat kosong
            "11\n"                                 // undo kosong
            "1\nTRIP-031\n80\n6.5\nLancar\n"       // tambah
            "3\nTRIP-001\n100\n\n\n"               // ubah jarak
            "4\nTRIP-002\ny\n"                     // hapus
            "8\n"                                  // riwayat 3 aksi
            "11\n"                                 // undo hapus
            "11\n"                                 // undo ubah
            "8\n"                                  // riwayat 1 aksi
            "9\nbuild/e2e09.csv\n"                 // simpan (31 record)
            "11\n"                                 // undo tambah
            "10\nbuild/e2e09.csv\n"                // muat kembali -> 31 record, riwayat kosong
            "8\n"
            "9\ndata/dataset_synthetic.csv\nn\n"   // tolak menimpa dataset asli
            "0\n";
        std::istringstream in(skrip);
        std::ostringstream out;
        Aplikasi app(in, out);
        app.muat(DATASET);
        int n = app.jalankan();
        std::string o = out.str();
        cek(n == 14, "e2e: 14 perintah menu");
        cek(ada(o, "Riwayat kosong.") && ada(o, "Tidak ada aksi untuk di-undo"), "e2e: riwayat/undo kosong aman");
        cek(ada(o, "Riwayat (3/50)") && ada(o, "1. HAPUS TRIP-002   <- puncak"), "e2e: riwayat 3 aksi, HAPUS di puncak");
        cek(ada(o, "Undo HAPUS: TRIP-002 dikembalikan ke posisi semula"), "e2e: undo pertama = HAPUS (LIFO)");
        cek(ada(o, "Undo UBAH: TRIP-001"), "e2e: undo kedua = UBAH");
        cek(ada(o, "Riwayat (1/50)") && ada(o, "1. TAMBAH TRIP-031"), "e2e: tersisa TAMBAH");
        cek(ada(o, "Disimpan 31 record ke build/e2e09.csv"), "e2e: simpan 31 record");
        cek(ada(o, "Dimuat dari build/e2e09.csv: 31 record"), "e2e: muat kembali 31 record");
        cek(app.data().jumlah() == 31 && app.riwayat().isEmpty(), "e2e: setelah muat, riwayat dikosongkan");
        cek(app.data().cariNode("TRIP-001")->data.jarak_km == 178.9 && app.data().posisi("TRIP-002") == 1,
            "e2e: data hasil undo tersimpan benar (TRIP-001 asli, TRIP-002 di posisi 2)");
        cek(ada(o, "Batal simpan."), "e2e: dataset asli tidak ditimpa tanpa konfirmasi");
    }
    {
        // Simpan saat data kosong, dan EOF di prompt simpan.
        std::istringstream in("9\n");
        std::ostringstream out;
        Aplikasi app(in, out);
        app.jalankan();
        cek(ada(out.str(), "Data kosong, tidak ada yang disimpan"), "simpan saat list kosong ditolak");
        std::istringstream in2("9\n");
        std::ostringstream out2;
        Aplikasi app2(in2, out2);
        app2.muat(DATASET);
        app2.jalankan();
        cek(ada(out2.str(), "Input habis (EOF)"), "EOF di prompt simpan -> keluar rapi");
    }

    std::cout << "\nRingkasan: " << g_lulus << " PASS, " << g_gagal << " FAIL\n";
    return g_gagal == 0 ? 0 : 1;
}
