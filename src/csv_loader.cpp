// src/csv_loader.cpp
#include "csv_loader.h"

#include <fstream>

#include "validasi.h"

std::vector<std::string> pecahCsv(const std::string& baris) {
    std::vector<std::string> kolom;
    std::string sekarang;
    for (char ch : baris) {
        if (ch == ',') {
            kolom.push_back(sekarang);
            sekarang.clear();
        } else if (ch != '\r') {
            sekarang += ch;
        }
    }
    kolom.push_back(sekarang);
    return kolom;
}

namespace {

int cariKolom(const std::vector<std::string>& header, const std::string& nama) {
    for (std::size_t i = 0; i < header.size(); ++i) {
        if (header[i] == nama) return static_cast<int>(i);
    }
    return -1;
}

}  // namespace

LaporanMuat muatCsv(const std::string& path, DaftarTrip& tujuan) {
    LaporanMuat lap;
    tujuan.kosongkan();

    std::ifstream in(path);
    if (!in) {
        lap.pesan.push_back("file tidak bisa dibuka: " + path);
        return lap;
    }

    std::string baris;
    if (!std::getline(in, baris)) {
        lap.pesan.push_back("file kosong: " + path);
        return lap;
    }
    std::vector<std::string> header = pecahCsv(baris);
    int iId = cariKolom(header, "id_trip");
    int iJarak = cariKolom(header, "jarak_km");
    int iVolume = cariKolom(header, "volume_liter");
    int iKondisi = cariKolom(header, "kondisi");
    if (iId < 0 || iJarak < 0 || iVolume < 0 || iKondisi < 0) {
        lap.pesan.push_back("baris 1: header wajib berisi id_trip, jarak_km, volume_liter, kondisi");
        return lap;
    }

    int nomor = 1;
    while (std::getline(in, baris)) {
        ++nomor;
        if (baris.empty() || baris == "\r") {
            continue;  // baris kosong diabaikan
        }
        ++lap.baris_data;
        std::vector<std::string> kolom = pecahCsv(baris);
        if (kolom.size() != header.size()) {
            ++lap.ditolak;
            lap.pesan.push_back("baris " + std::to_string(nomor) + ": jumlah kolom " +
                                std::to_string(kolom.size()) + ", seharusnya " +
                                std::to_string(header.size()) + " -> ditolak");
            continue;
        }
        if (kolom[iId].empty()) {
            ++lap.ditolak;
            lap.pesan.push_back("baris " + std::to_string(nomor) + ": id_trip kosong -> ditolak");
            continue;
        }
        Candidate c = buatCandidate(kolom[iId], kolom[iJarak], kolom[iVolume], kolom[iKondisi]);
        if (tujuan.cariNode(c.id_trip) != nullptr) {
            ++lap.ditolak;
            lap.pesan.push_back("baris " + std::to_string(nomor) + ": id_trip duplikat " +
                                c.id_trip + " -> ditolak (INVALID)");
            continue;
        }
        if (!tujuan.tambahBelakang(c)) {
            ++lap.ditolak;
            lap.pesan.push_back("baris " + std::to_string(nomor) + ": gagal ditambahkan -> ditolak");
            continue;
        }
        ++lap.dimuat;
        if (c.status == Status::VALID) {
            ++lap.valid;
        } else if (c.status == Status::DATA_INCOMPLETE) {
            ++lap.data_incomplete;
            lap.pesan.push_back("baris " + std::to_string(nomor) + ": " + c.id_trip +
                                " DATA_INCOMPLETE (" + c.alasan_status + ")");
        } else {
            ++lap.invalid;
            lap.pesan.push_back("baris " + std::to_string(nomor) + ": " + c.id_trip +
                                " INVALID (" + c.alasan_status + ")");
        }
    }
    lap.berhasil = true;
    return lap;
}
