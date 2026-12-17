// src/csv_loader.cpp
#include "csv_loader.h"

#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <iomanip>
#include <sstream>

#include "validasi.h"

bool pecahCsvKetat(const std::string& baris, std::vector<std::string>& kolom) {
    kolom.clear();
    std::string sekarang;
    bool dalamKutip = false;
    for (std::size_t i = 0; i < baris.size(); ++i) {
        char ch = baris[i];
        if (dalamKutip) {
            if (ch == '"') {
                if (i + 1 < baris.size() && baris[i + 1] == '"') {
                    sekarang += '"';  // "" di dalam kutip = satu tanda kutip
                    ++i;
                } else {
                    dalamKutip = false;
                }
            } else {
                sekarang += ch;
            }
        } else if (ch == '"' && sekarang.empty()) {
            dalamKutip = true;
        } else if (ch == ',') {
            kolom.push_back(sekarang);
            sekarang.clear();
        } else if (ch != '\r') {
            sekarang += ch;
        }
    }
    kolom.push_back(sekarang);
    return !dalamKutip;  // kutip tidak ditutup = baris rusak
}

std::vector<std::string> pecahCsv(const std::string& baris) {
    std::vector<std::string> kolom;
    pecahCsvKetat(baris, kolom);
    return kolom;
}

std::string kutipCsv(const std::string& nilai) {
    bool perlu = false;
    for (char ch : nilai) {
        if (ch == ',' || ch == '"' || ch == '\n' || ch == '\r') {
            perlu = true;
            break;
        }
    }
    if (!perlu && !nilai.empty() && (nilai.front() == ' ' || nilai.back() == ' ')) {
        perlu = true;
    }
    if (!perlu) {
        return nilai;
    }
    std::string hasil = "\"";
    for (char ch : nilai) {
        if (ch == '"') hasil += '"';
        hasil += ch;
    }
    hasil += '"';
    return hasil;
}

std::string angkaCsv(double v, const std::string& teksAsli) {
    if (std::isfinite(v)) {
        // Teks terpendek yang dibaca kembali menjadi double yang persis sama.
        for (int presisi = 15; presisi <= 17; ++presisi) {
            std::ostringstream ss;
            ss << std::setprecision(presisi) << v;
            if (std::strtod(ss.str().c_str(), nullptr) == v) {
                return ss.str();
            }
        }
    }
    if (!teksAsli.empty() && !nilaiKosong(teksAsli)) {
        return teksAsli;  // nilai tak terbaca (mis. "abc") disimpan apa adanya
    }
    return "NA";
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
        std::vector<std::string> kolom;
        if (!pecahCsvKetat(baris, kolom)) {
            ++lap.ditolak;
            lap.pesan.push_back("baris " + std::to_string(nomor) + ": tanda kutip tidak ditutup -> ditolak");
            continue;
        }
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

bool simpanCsv(const std::string& path, const DaftarTrip& daftar, std::string& error) {
    error.clear();
    const std::string sementara = path + ".tmp";
    {
        std::ofstream out(sementara, std::ios::trunc);
        if (!out) {
            error = "tidak bisa menulis " + sementara;
            return false;
        }
        out << "id_trip,jarak_km,volume_liter,kondisi,status\n";
        for (Node* p = daftar.kepala(); p != nullptr; p = p->next) {
            const Candidate& c = p->data;
            out << kutipCsv(c.id_trip) << ',' << kutipCsv(angkaCsv(c.jarak_km, c.teks_jarak)) << ','
                << kutipCsv(angkaCsv(c.volume_liter, c.teks_volume)) << ',' << kutipCsv(c.kondisi) << ','
                << statusKeTeks(c.status) << '\n';
        }
        out.flush();
        if (!out) {
            error = "gagal menulis isi " + sementara;
            out.close();
            std::remove(sementara.c_str());
            return false;
        }
    }
    // Ganti file tujuan hanya setelah file sementara lengkap.
    if (std::rename(sementara.c_str(), path.c_str()) != 0) {
        error = "gagal mengganti " + path;
        std::remove(sementara.c_str());
        return false;
    }
    return true;
}

LaporanMuat muatTransaksional(const std::string& path, DaftarTrip& aktif) {
    DaftarTrip sementara;
    LaporanMuat lap = muatCsv(path, sementara);
    if (!lap.berhasil) {
        lap.pesan.push_back("muat dibatalkan: data aktif tidak diubah");
        return lap;
    }
    if (lap.ditolak > 0) {
        lap.berhasil = false;
        lap.pesan.push_back("muat dibatalkan: " + std::to_string(lap.ditolak) +
                            " baris rusak/duplikat; data aktif tidak diubah");
        return lap;
    }
    if (lap.dimuat == 0) {
        lap.berhasil = false;
        lap.pesan.push_back("muat dibatalkan: file tidak berisi record; data aktif tidak diubah");
        return lap;
    }
    aktif.ambilAlihDari(sementara);
    return lap;
}
