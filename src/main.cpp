// src/main.cpp
// Aplikasi console SIPEB-K16.
// Pemakaian: ./build/sipeb [--jejak] [path.csv]
//   --jejak   cetak jejak call stack saat menghitung skor/ranking
//   path.csv  dataset awal (default data/dataset_synthetic.csv)
#include <iostream>
#include <string>

#include "menu.h"
#include "ranking.h"

int main(int argc, char* argv[]) {
    std::string path = PATH_DATASET_DEFAULT;
    for (int i = 1; i < argc; ++i) {
        std::string arg = argv[i];
        if (arg == "--jejak") {
            JejakPanggilan::aktifkan(&std::cout);
        } else {
            path = arg;
        }
    }
    Aplikasi app(std::cin, std::cout);
    if (!app.muat(path)) {
        std::cout << "Mulai dengan data kosong. Jalankan `make data` atau menu 10 untuk memuat.\n";
    }
    app.jalankan();
    return 0;
}
