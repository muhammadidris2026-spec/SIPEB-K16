// src/menu.h
// Tahap 08: menu console yang mengintegrasikan linked list, CRUD, M1, M2,
// skor akhir, Selection Sort, dan Linear Search.
// Semua input dibaca per baris dari std::istream sehingga menu bisa diuji
// otomatis dengan std::istringstream (uji end-to-end tanpa keyboard).
#ifndef SIPEB_MENU_H
#define SIPEB_MENU_H

#include <iosfwd>
#include <string>

#include "linked_list.h"
#include "riwayat.h"

// Path dataset utama (dibuat oleh `make data`).
const char* const PATH_DATASET_DEFAULT = "data/dataset_synthetic.csv";
// Path simpan default (Tahap 09). Berbeda dari dataset agar dataset asli tidak tertimpa.
const char* const PATH_SIMPAN_DEFAULT = "data/data_tersimpan.csv";

// ----------------------------- Pembaca input -------------------------------
// Semua fungsi mengembalikan false bila EOF (input habis). Pemanggil wajib
// berhenti/kembali saat false, sehingga tidak ada infinite loop.

// Membaca satu baris, membuang spasi di awal/akhir dan '\r'.
bool bacaBaris(std::istream& in, std::string& hasil);

// Membaca bilangan bulat dalam [min, max]. Input bukan angka / di luar
// rentang / kosong ditolak dan diminta ulang.
bool bacaPilihan(std::istream& in, std::ostream& out, const std::string& prompt,
                 int min, int max, int& hasil);

// Membaca teks wajib isi (string kosong ditolak dan diminta ulang).
bool bacaTeksWajib(std::istream& in, std::ostream& out, const std::string& prompt, std::string& hasil);

// Membaca angka atau penanda kosong "NA". Teks bukan angka ditolak.
// bolehKosong = true: Enter kosong diterima (dipakai menu ubah = "tetap").
bool bacaAngkaAtauNA(std::istream& in, std::ostream& out, const std::string& prompt,
                     bool bolehKosong, std::string& hasil);

// Membaca kondisi: Lancar / sedang / padat / berat / NA (persis).
bool bacaKondisi(std::istream& in, std::ostream& out, const std::string& prompt,
                 bool bolehKosong, std::string& hasil);

// Membaca jawaban y/n. Selain y/Y/n/N diminta ulang.
bool bacaYaTidak(std::istream& in, std::ostream& out, const std::string& prompt, bool& ya);

// --------------------------------- Aplikasi --------------------------------
class Aplikasi {
public:
    Aplikasi(std::istream& in, std::ostream& out);

    // Memuat CSV ke data aktif secara transaksional (muatTransaksional).
    // Data lama dipertahankan bila ada error apa pun. true bila data aktif diganti.
    bool muat(const std::string& path);

    // Menyimpan data aktif ke CSV (simpanCsv). true bila berhasil.
    bool simpan(const std::string& path);

    // Loop menu sampai pilih 0 (Keluar) atau EOF. Mengembalikan jumlah
    // perintah menu yang dijalankan.
    int jalankan();

    DaftarTrip& data() { return data_; }
    bool skorTerkini() const { return skor_terkini_; }
    StackAksi& riwayat() { return riwayat_; }

    // Satu langkah tiap menu (publik agar bisa diuji langsung).
    void menuTambah();
    void menuTampil();
    void menuUbah();
    void menuHapus();
    void menuHitungSkor();
    void menuRanking();
    void menuCari();
    void menuRiwayat();
    void menuSimpan();
    void menuMuat();
    void menuUndo();

private:
    void tampilkanMenu();
    void tandaiDataBerubah();
    void pastikanSkorTerkini();
    void catatAksi(const Aksi& a);

    std::istream& in_;
    std::ostream& out_;
    DaftarTrip data_;
    StackAksi riwayat_;
    bool skor_terkini_;
    bool input_habis_;
};

#endif
