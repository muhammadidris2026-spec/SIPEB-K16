// src/linked_list.h
// Singly linked list manual untuk record perjalanan K16.
// Tidak memakai std::list. Setiap node dialokasikan dengan new dan
// dibebaskan dengan delete oleh list ini sendiri.
#ifndef SIPEB_LINKED_LIST_H
#define SIPEB_LINKED_LIST_H

#include <iosfwd>
#include <string>

#include "candidate.h"

struct Node {
    Candidate data;
    Node* next;
};

class DaftarTrip {
public:
    DaftarTrip();
    ~DaftarTrip();

    // List memiliki node-nya sendiri; menyalin akan menyebabkan double free.
    DaftarTrip(const DaftarTrip&) = delete;
    DaftarTrip& operator=(const DaftarTrip&) = delete;

    // CREATE: tambah di akhir. false bila id_trip sudah ada (duplikat ditolak).
    bool tambahBelakang(const Candidate& data);

    // READ: cari node berdasarkan id_trip dengan traversal dari head.
    // Mengembalikan nullptr bila tidak ditemukan.
    Node* cariNode(const std::string& id_trip) const;

    // UPDATE: ganti data node ber-id lama. Bila id baru berbeda,
    // id baru tidak boleh dipakai node lain. false bila gagal.
    bool ubah(const std::string& id_lama, const Candidate& data_baru);

    // DELETE: hapus node ber-id (awal, tengah, atau akhir). false bila tidak ada.
    bool hapus(const std::string& id_trip);

    // Posisi (0 = head) node ber-id, atau -1 bila tidak ada. Linear O(n).
    int posisi(const std::string& id_trip) const;

    // Sisipkan node baru di posisi pos (0 = depan; pos >= jumlah = belakang).
    // false bila id sudah ada. Dipakai undo hapus agar urutan kembali seperti semula.
    bool sisipkan(int pos, const Candidate& data);

    // Jumlah node (dihitung saat tambah/hapus, dicek ulang oleh hitungUlang()).
    int jumlah() const;

    // Traversal penuh untuk memastikan jumlah node konsisten. O(n).
    int hitungUlang() const;

    // Hapus semua node dan kembalikan list ke keadaan kosong.
    void kosongkan();

    bool kosong() const;

    // Akses node pertama/terakhir untuk traversal oleh modul lain.
    Node* kepala() const;
    Node* ekor() const;

    // Tampilkan seluruh record dalam bentuk tabel.
    void tampil(std::ostream& out) const;

    // Pindahkan seluruh isi list lain ke list ini (list lain menjadi kosong).
    // Dipakai untuk mengganti data aktif setelah load berhasil.
    void ambilAlihDari(DaftarTrip& lain);

private:
    Node* head_;
    Node* tail_;
    int jumlah_;
};

#endif
