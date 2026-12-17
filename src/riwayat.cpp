// src/riwayat.cpp
#include "riwayat.h"

#include <ostream>

const char* jenisAksiKeTeks(JenisAksi j) {
    switch (j) {
        case JenisAksi::TAMBAH: return "TAMBAH";
        case JenisAksi::UBAH: return "UBAH";
        case JenisAksi::HAPUS: return "HAPUS";
    }
    return "?";
}

StackAksi::StackAksi() : atas_(0) {}

bool StackAksi::push(const Aksi& a) {
    if (atas_ >= KAPASITAS) {
        return false;  // overflow
    }
    data_[atas_] = a;
    ++atas_;
    return true;
}

bool StackAksi::pop(Aksi& keluar) {
    if (atas_ == 0) {
        return false;  // underflow
    }
    --atas_;
    keluar = data_[atas_];
    data_[atas_] = Aksi();  // bersihkan slot lama
    return true;
}

const Aksi* StackAksi::peek() const {
    if (atas_ == 0) {
        return nullptr;
    }
    return &data_[atas_ - 1];
}

bool StackAksi::isEmpty() const {
    return atas_ == 0;
}

bool StackAksi::isFull() const {
    return atas_ >= KAPASITAS;
}

int StackAksi::size() const {
    return atas_;
}

void StackAksi::kosongkan() {
    while (atas_ > 0) {
        --atas_;
        data_[atas_] = Aksi();
    }
}

void StackAksi::tampil(std::ostream& out) const {
    if (atas_ == 0) {
        out << "Riwayat kosong.\n";
        return;
    }
    out << "Riwayat (" << atas_ << "/" << KAPASITAS << "), teratas = aksi terbaru:\n";
    for (int i = atas_ - 1; i >= 0; --i) {
        out << "  " << (atas_ - i) << ". " << jenisAksiKeTeks(data_[i].jenis) << " " << data_[i].id_trip;
        if (i == atas_ - 1) {
            out << "   <- puncak (di-undo pertama)";
        }
        out << "\n";
    }
}

bool undoAksi(StackAksi& riwayat, DaftarTrip& daftar, std::string& pesan) {
    const Aksi* atas = riwayat.peek();
    if (atas == nullptr) {
        pesan = "Tidak ada aksi untuk di-undo (riwayat kosong).";
        return false;
    }
    bool ok = false;
    switch (atas->jenis) {
        case JenisAksi::TAMBAH:
            ok = daftar.hapus(atas->id_trip);
            pesan = ok ? "Undo TAMBAH: " + atas->id_trip + " dihapus kembali."
                       : "Undo gagal: " + atas->id_trip + " tidak ditemukan.";
            break;
        case JenisAksi::UBAH:
            ok = daftar.ubah(atas->id_trip, atas->sebelum);
            pesan = ok ? "Undo UBAH: " + atas->id_trip + " dikembalikan ke data sebelumnya."
                       : "Undo gagal: " + atas->id_trip + " tidak ditemukan.";
            break;
        case JenisAksi::HAPUS:
            ok = daftar.sisipkan(atas->posisi, atas->sebelum);
            pesan = ok ? "Undo HAPUS: " + atas->id_trip + " dikembalikan ke posisi semula."
                       : "Undo gagal: id " + atas->id_trip + " sudah dipakai.";
            break;
    }
    if (ok) {
        Aksi buang;
        riwayat.pop(buang);
    }
    return ok;
}
