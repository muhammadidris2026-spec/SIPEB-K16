// src/linked_list.cpp
#include "linked_list.h"

#include <cmath>
#include <iomanip>
#include <ostream>

DaftarTrip::DaftarTrip() : head_(nullptr), tail_(nullptr), jumlah_(0) {}

DaftarTrip::~DaftarTrip() {
    kosongkan();
}

bool DaftarTrip::tambahBelakang(const Candidate& data) {
    if (cariNode(data.id_trip) != nullptr) {
        return false;  // duplikat ditolak, list tidak berubah
    }
    Node* baru = new Node{data, nullptr};
    if (head_ == nullptr) {
        head_ = baru;
        tail_ = baru;
    } else {
        tail_->next = baru;
        tail_ = baru;
    }
    ++jumlah_;
    return true;
}

Node* DaftarTrip::cariNode(const std::string& id_trip) const {
    Node* p = head_;
    while (p != nullptr) {
        if (p->data.id_trip == id_trip) {
            return p;
        }
        p = p->next;
    }
    return nullptr;
}

bool DaftarTrip::ubah(const std::string& id_lama, const Candidate& data_baru) {
    Node* target = cariNode(id_lama);
    if (target == nullptr) {
        return false;
    }
    if (data_baru.id_trip != id_lama) {
        Node* bentrok = cariNode(data_baru.id_trip);
        if (bentrok != nullptr) {
            return false;  // id baru sudah dipakai node lain
        }
    }
    target->data = data_baru;  // ubah lewat pointer ke node
    return true;
}

int DaftarTrip::posisi(const std::string& id_trip) const {
    int i = 0;
    for (Node* p = head_; p != nullptr; p = p->next) {
        if (p->data.id_trip == id_trip) {
            return i;
        }
        ++i;
    }
    return -1;
}

bool DaftarTrip::sisipkan(int pos, const Candidate& data) {
    if (cariNode(data.id_trip) != nullptr) {
        return false;
    }
    if (pos <= 0 || head_ == nullptr) {
        Node* baru = new Node{data, head_};
        head_ = baru;
        if (tail_ == nullptr) {
            tail_ = baru;
        }
        ++jumlah_;
        return true;
    }
    if (pos >= jumlah_) {
        return tambahBelakang(data);
    }
    Node* sebelum = head_;
    for (int i = 1; i < pos; ++i) {
        sebelum = sebelum->next;  // aman: pos < jumlah_
    }
    Node* baru = new Node{data, sebelum->next};
    sebelum->next = baru;
    ++jumlah_;
    return true;
}

bool DaftarTrip::hapus(const std::string& id_trip) {
    Node* sebelum = nullptr;
    Node* p = head_;
    while (p != nullptr && p->data.id_trip != id_trip) {
        sebelum = p;
        p = p->next;
    }
    if (p == nullptr) {
        return false;  // tidak ditemukan, list tidak berubah
    }
    if (sebelum == nullptr) {
        head_ = p->next;        // hapus di awal
    } else {
        sebelum->next = p->next;  // hapus di tengah atau akhir
    }
    if (p == tail_) {
        tail_ = sebelum;        // node terakhir dihapus
    }
    delete p;
    p = nullptr;               // cegah dangling pointer lokal
    --jumlah_;
    return true;
}

int DaftarTrip::jumlah() const {
    return jumlah_;
}

int DaftarTrip::hitungUlang() const {
    int n = 0;
    for (Node* p = head_; p != nullptr; p = p->next) {
        ++n;
    }
    return n;
}

void DaftarTrip::kosongkan() {
    Node* p = head_;
    while (p != nullptr) {
        Node* berikut = p->next;  // simpan sebelum node dibebaskan
        delete p;
        p = berikut;
    }
    head_ = nullptr;
    tail_ = nullptr;
    jumlah_ = 0;
}

bool DaftarTrip::kosong() const {
    return head_ == nullptr;
}

Node* DaftarTrip::kepala() const {
    return head_;
}

Node* DaftarTrip::ekor() const {
    return tail_;
}

namespace {

void tulisAngka(std::ostream& out, double v, int lebar, int desimal) {
    if (std::isnan(v)) {
        out << std::setw(lebar) << "-";
    } else {
        out << std::setw(lebar) << std::fixed << std::setprecision(desimal) << v;
    }
}

}  // namespace

void DaftarTrip::tampil(std::ostream& out) const {
    if (head_ == nullptr) {
        out << "(daftar kosong)\n";
        return;
    }
    out << std::left << std::setw(10) << "id_trip" << std::right
        << std::setw(10) << "jarak_km" << std::setw(12) << "volume_L"
        << "  " << std::left << std::setw(8) << "kondisi"
        << std::setw(17) << "status" << "alasan" << std::right << "\n";
    for (Node* p = head_; p != nullptr; p = p->next) {
        const Candidate& c = p->data;
        out << std::left << std::setw(10) << c.id_trip << std::right;
        tulisAngka(out, c.jarak_km, 10, 1);
        tulisAngka(out, c.volume_liter, 12, 2);
        out << "  " << std::left << std::setw(8) << (c.kondisi.empty() ? "-" : c.kondisi)
            << std::setw(17) << statusKeTeks(c.status) << c.alasan_status << std::right << "\n";
    }
    out << "Jumlah node: " << jumlah_ << "\n";
}

void DaftarTrip::ambilAlihDari(DaftarTrip& lain) {
    if (&lain == this) {
        return;
    }
    kosongkan();
    head_ = lain.head_;
    tail_ = lain.tail_;
    jumlah_ = lain.jumlah_;
    lain.head_ = nullptr;
    lain.tail_ = nullptr;
    lain.jumlah_ = 0;
}
