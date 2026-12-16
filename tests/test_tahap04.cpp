// tests/test_tahap04.cpp
// Uji tahap 04: pointer, linked list manual, CRUD, dan load CSV.
//
// Kompilasi (dari root repo), atau pakai `make test04`:
//   g++ -std=c++17 -Wall -Wextra -pedantic -Isrc tests/test_tahap04.cpp
//       src/validasi.cpp src/linked_list.cpp src/csv_loader.cpp -o build/test_tahap04
// Jalankan:
//   ./build/test_tahap04
// Program keluar dengan kode 0 bila semua uji PASS.

#include <cmath>
#include <cstdio>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>

#include "candidate.h"
#include "csv_loader.h"
#include "linked_list.h"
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

Candidate trip(const std::string& id, double jarak = 50.0, double volume = 4.0,
               const std::string& kondisi = "sedang") {
    Candidate c;
    c.id_trip = id;
    c.jarak_km = jarak;
    c.volume_liter = volume;
    c.kondisi = kondisi;
    tetapkanStatus(c);
    return c;
}

// Urutan id dari head ke tail, dipisah koma.
std::string urutan(const DaftarTrip& d) {
    std::string s;
    for (Node* p = d.kepala(); p != nullptr; p = p->next) {
        if (!s.empty()) s += ",";
        s += p->data.id_trip;
    }
    return s;
}

void ujiListKosong() {
    std::cout << "\n== List kosong ==\n";
    DaftarTrip d;
    cek(d.kosong(), "list baru kosong");
    cek(d.kepala() == nullptr && d.ekor() == nullptr, "head dan tail nullptr");
    cek(d.jumlah() == 0 && d.hitungUlang() == 0, "jumlah 0");
    cek(d.cariNode("TRIP-001") == nullptr, "cari di list kosong -> nullptr");
    cek(!d.hapus("TRIP-001"), "hapus di list kosong -> false");
    cek(!d.ubah("TRIP-001", trip("TRIP-001")), "ubah di list kosong -> false");
    std::ostringstream os;
    d.tampil(os);
    cek(os.str().find("kosong") != std::string::npos, "tampil list kosong tidak crash");
    d.kosongkan();
    cek(d.kosong(), "kosongkan list kosong aman");
}

void ujiSatuNode() {
    std::cout << "\n== Satu node ==\n";
    DaftarTrip d;
    cek(d.tambahBelakang(trip("TRIP-001")), "tambah satu node");
    cek(d.kepala() != nullptr && d.kepala() == d.ekor(), "head == tail");
    cek(d.kepala()->next == nullptr, "next node tunggal nullptr");
    cek(d.jumlah() == 1 && d.hitungUlang() == 1, "jumlah 1");
    cek(d.hapus("TRIP-001"), "hapus node tunggal");
    cek(d.kosong() && d.ekor() == nullptr, "setelah hapus: head dan tail nullptr");
    cek(d.jumlah() == 0 && d.hitungUlang() == 0, "jumlah kembali 0");
}

void ujiBanyakNodeDanHapus() {
    std::cout << "\n== Banyak node, hapus awal/tengah/akhir ==\n";
    DaftarTrip d;
    for (int i = 1; i <= 5; ++i) {
        char id[16];
        std::snprintf(id, sizeof id, "TRIP-%03d", i);
        d.tambahBelakang(trip(id));
    }
    cek(urutan(d) == "TRIP-001,TRIP-002,TRIP-003,TRIP-004,TRIP-005", "urutan sisip di akhir benar");
    cek(d.jumlah() == 5 && d.hitungUlang() == 5, "jumlah 5");

    cek(d.hapus("TRIP-001"), "hapus awal");
    cek(urutan(d) == "TRIP-002,TRIP-003,TRIP-004,TRIP-005", "urutan setelah hapus awal");
    cek(d.kepala()->data.id_trip == "TRIP-002", "head pindah ke node kedua");

    cek(d.hapus("TRIP-004"), "hapus tengah");
    cek(urutan(d) == "TRIP-002,TRIP-003,TRIP-005", "urutan setelah hapus tengah");

    cek(d.hapus("TRIP-005"), "hapus akhir");
    cek(urutan(d) == "TRIP-002,TRIP-003", "urutan setelah hapus akhir");
    cek(d.ekor() != nullptr && d.ekor()->data.id_trip == "TRIP-003", "tail pindah ke node sebelumnya");
    cek(d.ekor()->next == nullptr, "next tail baru nullptr");

    cek(d.tambahBelakang(trip("TRIP-006")), "tambah setelah hapus akhir");
    cek(urutan(d) == "TRIP-002,TRIP-003,TRIP-006", "tail tetap benar setelah tambah");

    cek(!d.hapus("TRIP-999"), "hapus id tidak ada -> false");
    cek(d.jumlah() == 3 && d.hitungUlang() == 3, "jumlah tetap 3");

    cek(d.hapus("TRIP-002") && d.hapus("TRIP-003") && d.hapus("TRIP-006"), "hapus semua node satu per satu");
    cek(d.kosong() && d.ekor() == nullptr && d.jumlah() == 0, "list kosong setelah hapus semua");
}

void ujiDuplikatDanTidakDitemukan() {
    std::cout << "\n== Duplikat dan tidak ditemukan ==\n";
    DaftarTrip d;
    d.tambahBelakang(trip("TRIP-001"));
    d.tambahBelakang(trip("TRIP-002"));
    cek(!d.tambahBelakang(trip("TRIP-001", 99.0)), "tambah id duplikat ditolak");
    cek(d.jumlah() == 2, "jumlah tidak berubah setelah duplikat");
    cek(d.cariNode("TRIP-001")->data.jarak_km == 50.0, "data lama tidak tertimpa");
    cek(d.cariNode("TRIP-777") == nullptr, "cari id tidak ada -> nullptr");
}

void ujiUbah() {
    std::cout << "\n== Ubah (update lewat pointer) ==\n";
    DaftarTrip d;
    d.tambahBelakang(trip("TRIP-001"));
    d.tambahBelakang(trip("TRIP-002"));
    Node* sebelum = d.cariNode("TRIP-001");
    cek(d.ubah("TRIP-001", trip("TRIP-001", 80.0, 6.0, "Lancar")), "ubah nilai record");
    Node* sesudah = d.cariNode("TRIP-001");
    cek(sebelum == sesudah, "node yang sama diubah (alamat node tetap)");
    cek(sesudah->data.jarak_km == 80.0 && sesudah->data.kondisi == "Lancar", "nilai baru tersimpan");
    cek(!d.ubah("TRIP-001", trip("TRIP-002")), "ubah id menjadi id yang sudah dipakai ditolak");
    cek(d.ubah("TRIP-002", trip("TRIP-010")), "ubah id menjadi id baru yang belum dipakai");
    cek(d.cariNode("TRIP-002") == nullptr && d.cariNode("TRIP-010") != nullptr, "id lama hilang, id baru ada");
    cek(!d.ubah("TRIP-404", trip("TRIP-404")), "ubah id tidak ada -> false");
}

void ujiValidasiStatus() {
    std::cout << "\n== Validasi status ==\n";
    cek(buatCandidate("TRIP-001", "50.0", "4.00", "Lancar").status == Status::VALID, "record lengkap -> VALID");
    cek(buatCandidate("TRIP-001", "NA", "4.00", "Lancar").status == Status::DATA_INCOMPLETE, "jarak NA -> DATA_INCOMPLETE");
    cek(buatCandidate("TRIP-001", "50", "", "Lancar").status == Status::DATA_INCOMPLETE, "volume kosong -> DATA_INCOMPLETE");
    Candidate inc = buatCandidate("TRIP-001", "NA", "4.00", "Lancar");
    cek(std::isnan(inc.jarak_km), "nilai kosong disimpan NaN, bukan 0");
    cek(buatCandidate("TRIP-001", "0", "4", "Lancar").status == Status::INVALID, "jarak 0 -> INVALID");
    cek(buatCandidate("TRIP-001", "50", "0", "Lancar").status == Status::INVALID, "volume 0 -> INVALID");
    cek(buatCandidate("TRIP-001", "1000", "200", "berat").status == Status::VALID, "batas atas tepat (1000, 200) -> VALID");
    cek(buatCandidate("TRIP-001", "1000.1", "4", "berat").status == Status::INVALID, "jarak > 1000 -> INVALID");
    cek(buatCandidate("TRIP-001", "50", "200.01", "berat").status == Status::INVALID, "volume > 200 -> INVALID");
    cek(buatCandidate("TRIP-001", "abc", "4", "sedang").status == Status::INVALID, "jarak bukan angka -> INVALID");
    cek(buatCandidate("TRIP-001", "inf", "4", "sedang").status == Status::INVALID, "jarak tak hingga -> INVALID");
    cek(buatCandidate("TRIP-001", "50", "4", "macet").status == Status::INVALID, "kondisi tidak dikenal -> INVALID");
    cek(buatCandidate("TRIP-001", "50", "4", "lancar").status == Status::INVALID, "ejaan kondisi salah -> INVALID");
    cek(buatCandidate("TRIP-1", "50", "4", "sedang").status == Status::INVALID, "format id salah -> INVALID");
}

void ujiMuatDataset() {
    std::cout << "\n== Load dataset 30 record ==\n";
    DaftarTrip d;
    LaporanMuat lap = muatCsv("data/dataset_synthetic.csv", d);
    cek(lap.berhasil, "file dataset terbaca");
    cek(lap.baris_data == 30, "30 baris data dibaca");
    cek(lap.dimuat == 30 && d.jumlah() == 30 && d.hitungUlang() == 30, "30 node di list");
    cek(lap.valid == 30 && lap.ditolak == 0, "semua 30 record VALID, 0 ditolak");
    cek(d.kepala()->data.id_trip == "TRIP-001" && d.ekor()->data.id_trip == "TRIP-030", "urutan file dipertahankan");
    Node* n = d.cariNode("TRIP-006");
    cek(n != nullptr && n->data.jarak_km == 49.2 && n->data.volume_liter == 4.16, "nilai TRIP-006 terbaca tepat");

    cek(!d.tambahBelakang(trip("TRIP-001")), "gabung fixture: TRIP-001 duplikat ditolak");
    cek(d.tambahBelakang(trip("TRIP-031")), "tambah record baru TRIP-031");
    cek(d.hapus("TRIP-015"), "hapus TRIP-015 dari tengah");
    cek(d.jumlah() == 30 && d.hitungUlang() == 30, "jumlah konsisten: 30 + 1 - 1 = 30");
}

void ujiMuatFixture() {
    std::cout << "\n== Load fixture invalid/incomplete ==\n";
    DaftarTrip d;
    LaporanMuat lap = muatCsv("data/test_fixture_invalid.csv", d);
    cek(lap.berhasil, "fixture terbaca");
    // Bandingkan status hasil dengan kolom expected_status pada fixture.
    std::ifstream in("data/test_fixture_invalid.csv");
    std::string baris;
    std::getline(in, baris);
    int cocok = 0, total = 0;
    while (std::getline(in, baris)) {
        std::vector<std::string> k = pecahCsv(baris);
        if (k.size() < 6) continue;
        Node* n = d.cariNode(k[0]);
        if (n == nullptr) continue;
        ++total;
        std::string dapat = statusKeTeks(n->data.status);
        // TRIP-001 hanya INVALID bila digabung dataset utama; sendirian ia VALID.
        std::string harap = (k[0] == "TRIP-001") ? "VALID" : k[5];
        if (dapat == harap) {
            ++cocok;
        } else {
            std::cout << "       " << k[0] << ": dapat " << dapat << ", harap " << harap << "\n";
        }
    }
    cek(total == 13 && cocok == total, "status semua record fixture sesuai expected_status");
    cek(lap.data_incomplete == 3, "3 record DATA_INCOMPLETE");
    cek(lap.invalid == 9, "9 record INVALID");
}

void ujiBarisRusak() {
    std::cout << "\n== Baris rusak dan file bermasalah ==\n";
    const char* path = "build/uji_rusak.csv";
    {
        std::ofstream out(path);
        out << "id_trip,jarak_km,volume_liter,kondisi\n";
        out << "TRIP-001,50.0,4.00,Lancar\n";
        out << "TRIP-002,40.0\n";                   // kolom kurang
        out << "TRIP-003,40.0,3.00,sedang,lebih\n";  // kolom lebih
        out << ",40.0,3.00,sedang\n";                // id kosong
        out << "TRIP-001,60.0,5.00,padat\n";         // duplikat
        out << "TRIP-004,30.0,2.50,berat\n";
    }
    DaftarTrip d;
    LaporanMuat lap = muatCsv(path, d);
    cek(lap.berhasil, "file dengan baris rusak tetap terbaca");
    cek(lap.dimuat == 2 && d.jumlah() == 2, "hanya 2 baris utuh dimuat");
    cek(lap.ditolak == 4, "4 baris ditolak utuh (tanpa record parsial)");
    bool adaNomor = false;
    for (const std::string& p : lap.pesan) {
        if (p.rfind("baris 3:", 0) == 0) adaNomor = true;
    }
    cek(adaNomor, "pesan error menyebut nomor baris");
    cek(d.cariNode("TRIP-001")->data.jarak_km == 50.0, "duplikat tidak menimpa data pertama");
    std::remove(path);

    DaftarTrip e;
    LaporanMuat tidakAda = muatCsv("build/tidak_ada.csv", e);
    cek(!tidakAda.berhasil && e.kosong(), "file tidak ada -> gagal, list kosong");

    {
        std::ofstream out("build/uji_kosong.csv");
    }
    LaporanMuat kosong = muatCsv("build/uji_kosong.csv", e);
    cek(!kosong.berhasil && e.kosong(), "file kosong -> gagal, list kosong");
    std::remove("build/uji_kosong.csv");

    {
        std::ofstream out("build/uji_header.csv");
        out << "id,jarak,volume\nTRIP-001,1,1\n";
    }
    LaporanMuat header = muatCsv("build/uji_header.csv", e);
    cek(!header.berhasil && e.kosong(), "header salah -> gagal, list kosong");
    std::remove("build/uji_header.csv");
}

void ujiAmbilAlihDanKosongkan() {
    std::cout << "\n== Ambil alih dan kosongkan ==\n";
    DaftarTrip aktif;
    aktif.tambahBelakang(trip("TRIP-001"));
    DaftarTrip sementara;
    sementara.tambahBelakang(trip("TRIP-002"));
    sementara.tambahBelakang(trip("TRIP-003"));
    aktif.ambilAlihDari(sementara);
    cek(urutan(aktif) == "TRIP-002,TRIP-003", "data aktif diganti isi list sementara");
    cek(sementara.kosong() && sementara.jumlah() == 0, "list sementara menjadi kosong");
    aktif.kosongkan();
    cek(aktif.kosong() && aktif.ekor() == nullptr && aktif.jumlah() == 0, "kosongkan membebaskan semua node");
}

}  // namespace

int main() {
    ujiListKosong();
    ujiSatuNode();
    ujiBanyakNodeDanHapus();
    ujiDuplikatDanTidakDitemukan();
    ujiUbah();
    ujiValidasiStatus();
    ujiMuatDataset();
    ujiMuatFixture();
    ujiBarisRusak();
    ujiAmbilAlihDanKosongkan();

    std::cout << "\nRingkasan: " << g_lulus << " PASS, " << g_gagal << " FAIL\n";
    return g_gagal == 0 ? 0 : 1;
}
