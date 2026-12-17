// src/validasi.cpp
#include "validasi.h"

#include <cctype>
#include <cerrno>
#include <cmath>
#include <cstdlib>
#include <limits>

bool formatIdValid(const std::string& id) {
    if (id.size() != 8) return false;
    if (id.compare(0, 5, "TRIP-") != 0) return false;
    for (std::size_t i = 5; i < 8; ++i) {
        if (!std::isdigit(static_cast<unsigned char>(id[i]))) return false;
    }
    return true;
}

bool kondisiDikenal(const std::string& kondisi) {
    return kondisi == "Lancar" || kondisi == "sedang" ||
           kondisi == "padat" || kondisi == "berat";
}

bool nilaiKosong(const std::string& teks) {
    return teks.empty() || teks == "NA" || teks == "DATA_INCOMPLETE";
}

bool parseAngka(const std::string& teks, double& hasil) {
    if (teks.empty()) return false;
    // Tahap 10 (defect D-01): hanya format desimal biasa yang diterima.
    // strtod juga menerima heksadesimal ("0x10") dan spasi di depan (" 45"),
    // yang bukan format data sah untuk CSV/menu ini.
    for (char ch : teks) {
        bool sah = (ch >= '0' && ch <= '9') || ch == '.' || ch == '-' || ch == '+' || ch == 'e' || ch == 'E';
        if (!sah) return false;
    }
    if (teks[0] == 'e' || teks[0] == 'E') return false;
    const char* awal = teks.c_str();
    char* akhir = nullptr;
    errno = 0;
    double v = std::strtod(awal, &akhir);
    if (akhir == awal || *akhir != '\0' || errno == ERANGE) return false;
    if (!std::isfinite(v)) return false;
    hasil = v;
    return true;
}

namespace {

void tambahAlasan(std::string& alasan, const std::string& teks) {
    if (!alasan.empty()) alasan += "; ";
    alasan += teks;
}

}  // namespace

Candidate buatCandidate(const std::string& id,
                        const std::string& jarakTeks,
                        const std::string& volumeTeks,
                        const std::string& kondisi) {
    const double NaN = std::numeric_limits<double>::quiet_NaN();
    Candidate c;
    c.id_trip = id;
    c.kondisi = kondisi;
    c.jarak_km = NaN;
    c.volume_liter = NaN;

    c.teks_jarak = jarakTeks;
    c.teks_volume = volumeTeks;

    // 1) id
    if (id.empty() || !formatIdValid(id)) {
        c.status = Status::INVALID;
        c.alasan_status = "id_trip kosong atau format bukan TRIP-NNN";
        // tetap coba baca angka agar data mentah tersimpan untuk audit
        double v;
        if (parseAngka(jarakTeks, v)) c.jarak_km = v;
        if (parseAngka(volumeTeks, v)) c.volume_liter = v;
        return c;
    }

    // 2) field wajib kosong
    std::string kosong;
    if (nilaiKosong(jarakTeks)) tambahAlasan(kosong, "jarak_km kosong");
    if (nilaiKosong(volumeTeks)) tambahAlasan(kosong, "volume_liter kosong");
    if (nilaiKosong(kondisi)) tambahAlasan(kosong, "kondisi kosong");
    if (!kosong.empty()) {
        double v;
        if (!nilaiKosong(jarakTeks) && parseAngka(jarakTeks, v)) c.jarak_km = v;
        if (!nilaiKosong(volumeTeks) && parseAngka(volumeTeks, v)) c.volume_liter = v;
        c.status = Status::DATA_INCOMPLETE;
        c.alasan_status = kosong;
        return c;
    }

    // 3) angka
    std::string salah;
    double jarak = 0.0, volume = 0.0;
    if (!parseAngka(jarakTeks, jarak)) {
        tambahAlasan(salah, "jarak_km bukan angka hingga");
    } else {
        c.jarak_km = jarak;
    }
    if (!parseAngka(volumeTeks, volume)) {
        tambahAlasan(salah, "volume_liter bukan angka hingga");
    } else {
        c.volume_liter = volume;
    }
    if (!salah.empty()) {
        c.status = Status::INVALID;
        c.alasan_status = salah;
        return c;
    }

    // 4-5) rentang dan kategori
    tetapkanStatus(c);
    return c;
}

void tetapkanStatus(Candidate& c) {
    std::string salah;
    if (!formatIdValid(c.id_trip)) {
        tambahAlasan(salah, "id_trip format bukan TRIP-NNN");
    }
    if (!std::isfinite(c.jarak_km) || c.jarak_km <= 0.0 || c.jarak_km > BATAS_JARAK_MAX) {
        tambahAlasan(salah, "jarak_km di luar batas (0, 1000]");
    }
    if (!std::isfinite(c.volume_liter) || c.volume_liter <= 0.0 || c.volume_liter > BATAS_VOLUME_MAX) {
        tambahAlasan(salah, "volume_liter di luar batas (0, 200]");
    }
    if (!kondisiDikenal(c.kondisi)) {
        tambahAlasan(salah, "kondisi tidak dikenal");
    }
    if (salah.empty()) {
        c.status = Status::VALID;
        c.alasan_status.clear();
    } else {
        c.status = Status::INVALID;
        c.alasan_status = salah;
    }
}
