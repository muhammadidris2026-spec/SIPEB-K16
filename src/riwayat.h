// src/riwayat.h
// Tahap 09: Stack LIFO manual (array kapasitas tetap) untuk riwayat aksi dan undo.
// Tidak memakai std::stack. Ini stack DATA aplikasi, berbeda dari call stack
// runtime yang dikelola compiler/CPU (lihat docs/stack_filehandling.md).
#ifndef SIPEB_RIWAYAT_H
#define SIPEB_RIWAYAT_H

#include <iosfwd>
#include <string>

#include "candidate.h"
#include "linked_list.h"

enum class JenisAksi {
    TAMBAH,
    UBAH,
    HAPUS
};

const char* jenisAksiKeTeks(JenisAksi j);

// Satu entri riwayat: cukup informasi untuk membatalkan aksi.
struct Aksi {
    JenisAksi jenis = JenisAksi::TAMBAH;
    std::string id_trip;
    Candidate sebelum;   // data sebelum aksi (UBAH, HAPUS)
    int posisi = -1;     // posisi node saat dihapus (HAPUS), agar undo mengembalikan urutan
};

class StackAksi {
public:
    static const int KAPASITAS = 50;

    StackAksi();

    // false bila stack penuh (overflow): entri tidak disimpan.
    bool push(const Aksi& a);
    // false bila stack kosong (underflow). Bila true, `keluar` berisi entri teratas.
    bool pop(Aksi& keluar);
    // Pointer ke entri teratas tanpa mengeluarkannya; nullptr bila kosong.
    const Aksi* peek() const;

    bool isEmpty() const;
    bool isFull() const;
    int size() const;
    void kosongkan();

    // Tampilkan dari atas (terbaru) ke bawah (terlama).
    void tampil(std::ostream& out) const;

private:
    Aksi data_[KAPASITAS];
    int atas_;  // jumlah elemen; indeks puncak = atas_ - 1
};

// Membatalkan aksi teratas pada list. Mengembalikan true bila berhasil;
// `pesan` berisi penjelasan. Bila gagal, entri tidak hilang dari stack.
bool undoAksi(StackAksi& riwayat, DaftarTrip& daftar, std::string& pesan);

#endif
