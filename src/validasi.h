// src/validasi.h
// Validasi status record sesuai PROJECT_SPEC.md §7.
#ifndef SIPEB_VALIDASI_H
#define SIPEB_VALIDASI_H

#include <string>

#include "candidate.h"

const double BATAS_JARAK_MAX = 1000.0;   // batas simulasi, bukan standar nyata
const double BATAS_VOLUME_MAX = 200.0;   // batas simulasi, bukan standar nyata

// Format id: "TRIP-" diikuti tepat 3 digit (TRIP-001, TRIP-031, ...).
bool formatIdValid(const std::string& id);

// Kondisi harus persis salah satu: Lancar, sedang, padat, berat.
bool kondisiDikenal(const std::string& kondisi);

// Nilai dianggap kosong bila "", "NA", atau "DATA_INCOMPLETE".
bool nilaiKosong(const std::string& teks);

// Mengubah teks menjadi double. true bila seluruh teks adalah angka desimal hingga
// (digit, titik, tanda, eksponen e/E). Heksadesimal dan spasi ditolak (tahap 10).
bool parseAngka(const std::string& teks, double& hasil);

// Membangun Candidate dari field mentah dan menetapkan status + alasan.
// Urutan pemeriksaan:
//   1) id kosong / format salah           -> INVALID
//   2) ada field wajib kosong              -> DATA_INCOMPLETE
//   3) angka tidak terbaca / tidak hingga  -> INVALID
//   4) jarak/volume di luar batas          -> INVALID
//   5) kondisi tidak dikenal               -> INVALID
//   selain itu                             -> VALID
Candidate buatCandidate(const std::string& id,
                        const std::string& jarakTeks,
                        const std::string& volumeTeks,
                        const std::string& kondisi);

// Menetapkan ulang status untuk Candidate yang nilainya sudah berupa angka
// (dipakai saat tambah/ubah lewat menu).
void tetapkanStatus(Candidate& c);

#endif
