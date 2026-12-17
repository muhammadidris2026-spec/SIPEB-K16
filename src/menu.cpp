// src/menu.cpp
#include "menu.h"

#include <cmath>
#include <iomanip>
#include <istream>
#include <ostream>
#include <sstream>
#include <vector>

#include "csv_loader.h"
#include "ranking.h"
#include "skor_akhir.h"
#include "validasi.h"

// ------------------------------ Pembaca input ------------------------------

bool bacaBaris(std::istream& in, std::string& hasil) {
    std::string baris;
    if (!std::getline(in, baris)) {
        return false;  // EOF atau stream rusak
    }
    std::size_t awal = 0;
    while (awal < baris.size() && (baris[awal] == ' ' || baris[awal] == '\t' || baris[awal] == '\r')) {
        ++awal;
    }
    std::size_t akhir = baris.size();
    while (akhir > awal && (baris[akhir - 1] == ' ' || baris[akhir - 1] == '\t' || baris[akhir - 1] == '\r')) {
        --akhir;
    }
    hasil = baris.substr(awal, akhir - awal);
    return true;
}

namespace {

// Bilangan bulat murni: opsional '-', lalu 1..6 digit.
bool parseBulat(const std::string& teks, int& hasil) {
    if (teks.empty()) {
        return false;
    }
    std::size_t i = 0;
    bool negatif = false;
    if (teks[0] == '-') {
        negatif = true;
        i = 1;
    }
    if (i >= teks.size() || teks.size() - i > 6) {
        return false;
    }
    int nilai = 0;
    for (; i < teks.size(); ++i) {
        if (teks[i] < '0' || teks[i] > '9') {
            return false;
        }
        nilai = nilai * 10 + (teks[i] - '0');
    }
    hasil = negatif ? -nilai : nilai;
    return true;
}

// Angka disimpan sebagai teks dengan presisi penuh agar nilai yang
// dipertahankan saat menu ubah tidak berubah karena pembulatan.
std::string angkaKeTeks(double v) {
    if (std::isnan(v)) {
        return "NA";
    }
    std::ostringstream ss;
    ss << std::setprecision(17) << v;
    return ss.str();
}

// Untuk tampilan: angka mentah tanpa ekor galat biner (49.2, bukan 49.200000000000003).
std::string angkaTampil(double v) {
    if (std::isnan(v)) {
        return "NA";
    }
    std::ostringstream ss;
    ss << std::setprecision(10) << v;
    return ss.str();
}

}  // namespace

bool bacaPilihan(std::istream& in, std::ostream& out, const std::string& prompt,
                 int min, int max, int& hasil) {
    std::string teks;
    while (true) {
        out << prompt;
        if (!bacaBaris(in, teks)) {
            out << "\n";
            return false;
        }
        int nilai = 0;
        if (!parseBulat(teks, nilai)) {
            out << "Input harus bilangan bulat " << min << "-" << max << ".\n";
            continue;
        }
        if (nilai < min || nilai > max) {
            out << "Pilihan " << nilai << " di luar rentang " << min << "-" << max << ".\n";
            continue;
        }
        hasil = nilai;
        return true;
    }
}

bool bacaTeksWajib(std::istream& in, std::ostream& out, const std::string& prompt, std::string& hasil) {
    while (true) {
        out << prompt;
        if (!bacaBaris(in, hasil)) {
            out << "\n";
            return false;
        }
        if (!hasil.empty()) {
            return true;
        }
        out << "Input tidak boleh kosong.\n";
    }
}

bool bacaAngkaAtauNA(std::istream& in, std::ostream& out, const std::string& prompt,
                     bool bolehKosong, std::string& hasil) {
    while (true) {
        out << prompt;
        if (!bacaBaris(in, hasil)) {
            out << "\n";
            return false;
        }
        if (hasil.empty()) {
            if (bolehKosong) {
                return true;
            }
            out << "Input tidak boleh kosong. Ketik angka, atau NA bila data tidak diketahui.\n";
            continue;
        }
        if (hasil == "NA") {
            return true;
        }
        double nilai = 0.0;
        if (parseAngka(hasil, nilai)) {
            return true;
        }
        out << "\"" << hasil << "\" bukan angka. Ketik angka (contoh 45.5) atau NA.\n";
    }
}

bool bacaKondisi(std::istream& in, std::ostream& out, const std::string& prompt,
                 bool bolehKosong, std::string& hasil) {
    while (true) {
        out << prompt;
        if (!bacaBaris(in, hasil)) {
            out << "\n";
            return false;
        }
        if (hasil.empty()) {
            if (bolehKosong) {
                return true;
            }
            out << "Input tidak boleh kosong.\n";
            continue;
        }
        if (hasil == "NA" || kondisiDikenal(hasil)) {
            return true;
        }
        out << "Kondisi harus persis: Lancar, sedang, padat, berat (atau NA).\n";
    }
}

bool bacaYaTidak(std::istream& in, std::ostream& out, const std::string& prompt, bool& ya) {
    std::string teks;
    while (true) {
        out << prompt;
        if (!bacaBaris(in, teks)) {
            out << "\n";
            return false;
        }
        if (teks == "y" || teks == "Y") {
            ya = true;
            return true;
        }
        if (teks == "n" || teks == "N") {
            ya = false;
            return true;
        }
        out << "Jawab y atau n.\n";
    }
}

// --------------------------------- Aplikasi --------------------------------

Aplikasi::Aplikasi(std::istream& in, std::ostream& out)
    : in_(in), out_(out), skor_terkini_(false), input_habis_(false) {}

void Aplikasi::tandaiDataBerubah() {
    resetSkor(data_);
    skor_terkini_ = false;
}

void Aplikasi::pastikanSkorTerkini() {
    if (!skor_terkini_) {
        hitungSemuaSkor(data_);
        skor_terkini_ = true;
    }
}

void Aplikasi::catatAksi(const Aksi& a) {
    if (!riwayat_.push(a)) {
        out_ << "Peringatan: riwayat penuh (" << StackAksi::KAPASITAS
             << " aksi). Aksi tetap dilakukan tetapi tidak bisa di-undo.\n";
    }
}

bool Aplikasi::simpan(const std::string& path) {
    std::string error;
    if (!simpanCsv(path, data_, error)) {
        out_ << "Gagal menyimpan: " << error << ". File lama (bila ada) tidak berubah.\n";
        return false;
    }
    out_ << "Disimpan " << data_.jumlah() << " record ke " << path << ".\n";
    return true;
}

bool Aplikasi::muat(const std::string& path) {
    LaporanMuat lap = muatTransaksional(path, data_);
    if (!lap.berhasil) {
        out_ << "Gagal memuat " << path << ". Data aktif tidak diubah.\n";
        for (std::size_t i = 0; i < lap.pesan.size(); ++i) {
            out_ << "  " << lap.pesan[i] << "\n";
        }
        return false;
    }
    tandaiDataBerubah();
    riwayat_.kosongkan();  // riwayat milik dataset lama tidak berlaku lagi
    out_ << "Dimuat dari " << path << ": " << lap.dimuat << " record (VALID " << lap.valid
         << ", DATA_INCOMPLETE " << lap.data_incomplete << ", INVALID " << lap.invalid
         << "), baris ditolak " << lap.ditolak << ".\n";
    for (std::size_t i = 0; i < lap.pesan.size(); ++i) {
        out_ << "  " << lap.pesan[i] << "\n";
    }
    return true;
}

void Aplikasi::tampilkanMenu() {
    out_ << "\n=== SIPEB-K16: Pemantauan Efisiensi Bahan Bakar ===\n"
         << " 1. Tambah record      2. Tampil data       3. Ubah record\n"
         << " 4. Hapus record       5. Hitung skor       6. Ranking\n"
         << " 7. Cari               8. Riwayat aksi      9. Simpan CSV\n"
         << "10. Muat CSV          11. Undo aksi        0. Keluar\n";
}

int Aplikasi::jalankan() {
    int perintah = 0;
    while (true) {
        tampilkanMenu();
        int pilihan = -1;
        if (!bacaPilihan(in_, out_, "Pilih menu (0-11): ", 0, 11, pilihan)) {
            out_ << "Input habis (EOF). Program selesai.\n";
            return perintah;
        }
        if (pilihan == 0) {
            out_ << "Keluar. Terima kasih.\n";
            return perintah;
        }
        ++perintah;
        switch (pilihan) {
            case 1: menuTambah(); break;
            case 2: menuTampil(); break;
            case 3: menuUbah(); break;
            case 4: menuHapus(); break;
            case 5: menuHitungSkor(); break;
            case 6: menuRanking(); break;
            case 7: menuCari(); break;
            case 8: menuRiwayat(); break;
            case 9: menuSimpan(); break;
            case 10: menuMuat(); break;
            case 11: menuUndo(); break;
            default: break;  // tidak terjadi: rentang sudah dicek
        }
        if (input_habis_) {
            out_ << "Input habis (EOF). Program selesai.\n";
            return perintah;
        }
    }
}

void Aplikasi::menuTambah() {
    std::string id, jarak, volume, kondisi;
    if (!bacaTeksWajib(in_, out_, "id_trip (contoh TRIP-031): ", id)) { input_habis_ = true; return; }
    if (data_.cariNode(id) != nullptr) {
        out_ << "Ditolak: id " << id << " sudah ada.\n";
        return;
    }
    if (!bacaAngkaAtauNA(in_, out_, "jarak_km (atau NA): ", false, jarak)) { input_habis_ = true; return; }
    if (!bacaAngkaAtauNA(in_, out_, "volume_liter (atau NA): ", false, volume)) { input_habis_ = true; return; }
    if (!bacaKondisi(in_, out_, "kondisi (Lancar/sedang/padat/berat/NA): ", false, kondisi)) {
        input_habis_ = true;
        return;
    }
    Candidate c = buatCandidate(id, jarak, volume, kondisi);
    if (!data_.tambahBelakang(c)) {
        out_ << "Ditolak: id " << id << " sudah ada.\n";
        return;
    }
    tandaiDataBerubah();
    Aksi a;
    a.jenis = JenisAksi::TAMBAH;
    a.id_trip = c.id_trip;
    catatAksi(a);
    out_ << "Ditambahkan " << c.id_trip << " dengan status " << statusKeTeks(c.status);
    if (!c.alasan_status.empty()) {
        out_ << " (" << c.alasan_status << ")";
    }
    out_ << ". Skor perlu dihitung ulang.\n";
}

void Aplikasi::menuTampil() {
    if (data_.kosong()) {
        out_ << "Data kosong. Gunakan menu 1 (Tambah) atau 10 (Muat).\n";
        return;
    }
    tampilkanHeaderSkenario(data_, TARGET_KM_PER_LITER, out_);
    data_.tampil(out_);
    if (skor_terkini_) {
        out_ << "\nSkor komponen (2 desimal; presisi penuh disimpan di memori):\n";
        tampilkanSkorKomponen(data_, out_);
    } else {
        out_ << "Skor belum dihitung untuk data ini (menu 5).\n";
    }
}

void Aplikasi::menuUbah() {
    if (data_.kosong()) {
        out_ << "Data kosong, tidak ada yang bisa diubah.\n";
        return;
    }
    std::string id;
    if (!bacaTeksWajib(in_, out_, "id_trip yang diubah: ", id)) { input_habis_ = true; return; }
    Node* node = data_.cariNode(id);
    if (node == nullptr) {
        out_ << "id " << id << " tidak ditemukan.\n";
        return;
    }
    const Candidate* lama = &node->data;
    out_ << "Data sekarang: jarak " << angkaTampil(lama->jarak_km) << " km, volume "
         << angkaTampil(lama->volume_liter) << " L, kondisi " << (lama->kondisi.empty() ? "-" : lama->kondisi)
         << ". Tekan Enter untuk mempertahankan nilai.\n";
    std::string jarak, volume, kondisi;
    if (!bacaAngkaAtauNA(in_, out_, "jarak_km baru: ", true, jarak)) { input_habis_ = true; return; }
    if (!bacaAngkaAtauNA(in_, out_, "volume_liter baru: ", true, volume)) { input_habis_ = true; return; }
    if (!bacaKondisi(in_, out_, "kondisi baru: ", true, kondisi)) { input_habis_ = true; return; }
    if (jarak.empty()) jarak = angkaKeTeks(lama->jarak_km);
    if (volume.empty()) volume = angkaKeTeks(lama->volume_liter);
    if (kondisi.empty()) kondisi = lama->kondisi.empty() ? "NA" : lama->kondisi;
    Candidate baru = buatCandidate(id, jarak, volume, kondisi);
    Aksi a;
    a.jenis = JenisAksi::UBAH;
    a.id_trip = id;
    a.sebelum = *lama;  // salin sebelum node ditimpa
    if (!data_.ubah(id, baru)) {
        out_ << "Gagal mengubah " << id << ".\n";
        return;
    }
    tandaiDataBerubah();
    catatAksi(a);
    out_ << "Diubah " << id << ", status sekarang " << statusKeTeks(baru.status);
    if (!baru.alasan_status.empty()) {
        out_ << " (" << baru.alasan_status << ")";
    }
    out_ << ". Skor perlu dihitung ulang.\n";
}

void Aplikasi::menuHapus() {
    if (data_.kosong()) {
        out_ << "Data kosong, tidak ada yang bisa dihapus.\n";
        return;
    }
    std::string id;
    if (!bacaTeksWajib(in_, out_, "id_trip yang dihapus: ", id)) { input_habis_ = true; return; }
    if (data_.cariNode(id) == nullptr) {
        out_ << "id " << id << " tidak ditemukan.\n";
        return;
    }
    bool ya = false;
    if (!bacaYaTidak(in_, out_, "Yakin hapus " + id + "? (y/n): ", ya)) { input_habis_ = true; return; }
    if (!ya) {
        out_ << "Batal hapus.\n";
        return;
    }
    Aksi a;
    a.jenis = JenisAksi::HAPUS;
    a.id_trip = id;
    a.posisi = data_.posisi(id);
    a.sebelum = data_.cariNode(id)->data;
    data_.hapus(id);
    tandaiDataBerubah();
    catatAksi(a);
    out_ << "Dihapus " << id << ". Sisa " << data_.jumlah() << " record. Skor perlu dihitung ulang.\n";
}

void Aplikasi::menuHitungSkor() {
    if (data_.kosong()) {
        out_ << "Data kosong, tidak ada skor yang dihitung.\n";
        return;
    }
    LaporanSkor lap = hitungSemuaSkor(data_);
    skor_terkini_ = true;
    tampilkanHeaderSkenario(data_, TARGET_KM_PER_LITER, out_);
    out_ << "Skor akhir dihitung untuk " << lap.skor_akhir_dihitung << " record VALID; "
         << lap.dilewati << " record dilewati.\n";
    for (std::size_t i = 0; i < lap.m1.catatan.size(); ++i) {
        out_ << "  Catatan M1: " << lap.m1.catatan[i] << "\n";
    }
    for (std::size_t i = 0; i < lap.m2.catatan.size(); ++i) {
        out_ << "  Catatan M2: " << lap.m2.catatan[i] << "\n";
    }
    tampilkanSkorKomponen(data_, out_);
    tampilkanDitolak(data_, out_);
}

void Aplikasi::menuRanking() {
    if (data_.kosong()) {
        out_ << "Data kosong, ranking tidak bisa dibuat.\n";
        return;
    }
    pastikanSkorTerkini();
    tampilkanHeaderSkenario(data_, TARGET_KM_PER_LITER, out_);
    out_ << "Urutan: S menurun, seri -> M2 menurun, seri -> id_trip menaik (Selection Sort manual).\n";
    tampilkanRanking(data_, out_);
    tampilkanDitolak(data_, out_);
}

void Aplikasi::menuCari() {
    if (data_.kosong()) {
        out_ << "Data kosong, tidak ada yang bisa dicari.\n";
        return;
    }
    int mode = 0;
    if (!bacaPilihan(in_, out_, "Cari berdasarkan: 1) id_trip  2) kondisi : ", 1, 2, mode)) {
        input_habis_ = true;
        return;
    }
    if (mode == 1) {
        std::string id;
        if (!bacaTeksWajib(in_, out_, "id_trip: ", id)) { input_habis_ = true; return; }
        // Linear Search manual pada linked list: telusuri node satu per satu.
        int diperiksa = 0;
        Node* ketemu = nullptr;
        for (Node* p = data_.kepala(); p != nullptr; p = p->next) {
            ++diperiksa;
            if (p->data.id_trip == id) {
                ketemu = p;
                break;
            }
        }
        if (ketemu == nullptr) {
            out_ << "id " << id << " tidak ditemukan (" << diperiksa << " node diperiksa).\n";
            return;
        }
        const Candidate& c = ketemu->data;
        out_ << "Ditemukan setelah " << diperiksa << " node: " << c.id_trip << " | jarak "
             << angkaTampil(c.jarak_km) << " km | volume " << angkaTampil(c.volume_liter) << " L | "
             << (c.kondisi.empty() ? "-" : c.kondisi) << " | " << statusKeTeks(c.status);
        if (!c.alasan_status.empty()) {
            out_ << " (" << c.alasan_status << ")";
        }
        out_ << "\n";
        if (c.sudah_dihitung) {
            out_ << std::fixed << std::setprecision(2) << "  M1 " << c.m1 << " | M2 " << c.m2
                 << " | S " << c.skor_akhir << "\n";
        }
    } else {
        std::string kondisi;
        if (!bacaKondisi(in_, out_, "kondisi (Lancar/sedang/padat/berat): ", false, kondisi)) {
            input_habis_ = true;
            return;
        }
        std::vector<Node*> hasil = cariKondisiLinear(data_, kondisi);
        if (hasil.empty()) {
            out_ << "Tidak ada record dengan kondisi " << kondisi << ".\n";
            return;
        }
        out_ << hasil.size() << " record dengan kondisi " << kondisi << ":";
        for (std::size_t i = 0; i < hasil.size(); ++i) {
            out_ << " " << hasil[i]->data.id_trip;
        }
        out_ << "\n";
    }
}

void Aplikasi::menuRiwayat() {
    riwayat_.tampil(out_);
    if (!riwayat_.isEmpty()) {
        out_ << "Gunakan menu 11 untuk membatalkan aksi teratas (LIFO).\n";
    }
}

void Aplikasi::menuUndo() {
    std::string pesan;
    if (undoAksi(riwayat_, data_, pesan)) {
        tandaiDataBerubah();
        out_ << pesan << " Sisa riwayat " << riwayat_.size() << ". Skor perlu dihitung ulang.\n";
    } else {
        out_ << pesan << "\n";
    }
}

void Aplikasi::menuSimpan() {
    if (data_.kosong()) {
        out_ << "Data kosong, tidak ada yang disimpan.\n";
        return;
    }
    std::string path;
    out_ << "Path simpan (Enter = " << PATH_SIMPAN_DEFAULT << "): ";
    if (!bacaBaris(in_, path)) {
        out_ << "\n";
        input_habis_ = true;
        return;
    }
    if (path.empty()) {
        path = PATH_SIMPAN_DEFAULT;
    }
    if (path == PATH_DATASET_DEFAULT) {
        bool ya = false;
        if (!bacaYaTidak(in_, out_, "Ini dataset asli seed 42. Timpa? (y/n): ", ya)) {
            input_habis_ = true;
            return;
        }
        if (!ya) {
            out_ << "Batal simpan.\n";
            return;
        }
    }
    simpan(path);
}

void Aplikasi::menuMuat() {
    std::string path;
    out_ << "Path CSV (Enter = " << PATH_DATASET_DEFAULT << "): ";
    if (!bacaBaris(in_, path)) {
        out_ << "\n";
        input_habis_ = true;
        return;
    }
    if (path.empty()) {
        path = PATH_DATASET_DEFAULT;
    }
    muat(path);
}
