# Makefile SIPEB-K16 (C++17)
# Pemakaian:
#   make data      -> compile + jalankan generator dataset (seed 42)
#   make test04    -> compile + jalankan uji tahap 04
#   make test05    -> compile + jalankan uji tahap 05
#   make test06    -> compile + jalankan uji tahap 06
#   make test07    -> compile + jalankan uji tahap 07
#   make test08    -> compile + jalankan uji tahap 08 (skor akhir + menu e2e)
#   make test09    -> compile + jalankan uji tahap 09 (stack, undo, simpan/muat)
#   make e2e09     -> aplikasi dengan input skrip tahap 09, log ke tests/log_tahap09_e2e.txt
#   make app       -> compile aplikasi console build/sipeb
#   make run       -> compile + jalankan aplikasi (dataset default)
#   make e2e08     -> jalankan aplikasi dengan input skrip, log ke tests/log_tahap08_e2e.txt
#   make memcheck  -> uji tahap 04-09 dengan AddressSanitizer + UBSan
#   make larangan  -> pastikan src/ tidak memakai std::sort/find/list/stack
#   make clean     -> hapus folder build/

CXX      := g++
CXXFLAGS := -std=c++17 -Wall -Wextra -pedantic -Isrc
SRC_LIB  := src/validasi.cpp src/linked_list.cpp src/csv_loader.cpp src/ranking.cpp src/skor.cpp \
            src/skor_akhir.cpp src/menu.cpp src/riwayat.cpp

.PHONY: data test04 test05 test06 test07 test08 test09 app run e2e08 e2e09 memcheck larangan clean

build:
	mkdir -p build

build/generate_data: tools/generate_data.cpp | build
	$(CXX) $(CXXFLAGS) $< -o $@

data: build/generate_data
	./build/generate_data

build/test_tahap04: tests/test_tahap04.cpp $(SRC_LIB) src/*.h | build
	$(CXX) $(CXXFLAGS) tests/test_tahap04.cpp $(SRC_LIB) -o $@

test04: build/test_tahap04
	./build/test_tahap04

build/test_tahap05: tests/test_tahap05.cpp $(SRC_LIB) src/*.h | build
	$(CXX) $(CXXFLAGS) tests/test_tahap05.cpp $(SRC_LIB) -o $@

test05: build/test_tahap05
	./build/test_tahap05

build/test_tahap06: tests/test_tahap06.cpp $(SRC_LIB) src/*.h | build
	$(CXX) $(CXXFLAGS) tests/test_tahap06.cpp $(SRC_LIB) -o $@

test06: build/test_tahap06
	./build/test_tahap06

build/test_tahap07: tests/test_tahap07.cpp $(SRC_LIB) src/*.h | build
	$(CXX) $(CXXFLAGS) tests/test_tahap07.cpp $(SRC_LIB) -o $@

test07: build/test_tahap07
	./build/test_tahap07

build/test_tahap08: tests/test_tahap08.cpp $(SRC_LIB) src/*.h | build
	$(CXX) $(CXXFLAGS) tests/test_tahap08.cpp $(SRC_LIB) -o $@

test08: build/test_tahap08
	./build/test_tahap08

build/test_tahap09: tests/test_tahap09.cpp $(SRC_LIB) src/*.h | build
	$(CXX) $(CXXFLAGS) tests/test_tahap09.cpp $(SRC_LIB) -o $@

test09: build/test_tahap09
	./build/test_tahap09

build/sipeb: src/main.cpp $(SRC_LIB) src/*.h | build
	$(CXX) $(CXXFLAGS) src/main.cpp $(SRC_LIB) -o $@

app: build/sipeb

run: build/sipeb
	./build/sipeb

e2e08: build/sipeb
	./build/sipeb < tests/input_tahap08_e2e.txt > tests/log_tahap08_e2e.txt
	@echo "Log: tests/log_tahap08_e2e.txt ($$(wc -l < tests/log_tahap08_e2e.txt) baris)"

e2e09: build/sipeb
	./build/sipeb < tests/input_tahap09_e2e.txt > tests/log_tahap09_e2e.txt
	@echo "Log: tests/log_tahap09_e2e.txt ($$(wc -l < tests/log_tahap09_e2e.txt) baris)"

memcheck: | build
	$(CXX) $(CXXFLAGS) -g -fsanitize=address,undefined -fno-omit-frame-pointer \
		tests/test_tahap04.cpp $(SRC_LIB) -o build/test_tahap04_asan
	ASAN_OPTIONS=detect_leaks=1 ./build/test_tahap04_asan
	$(CXX) $(CXXFLAGS) -g -fsanitize=address,undefined -fno-omit-frame-pointer \
		tests/test_tahap05.cpp $(SRC_LIB) -o build/test_tahap05_asan
	ASAN_OPTIONS=detect_leaks=1 ./build/test_tahap05_asan
	$(CXX) $(CXXFLAGS) -g -fsanitize=address,undefined -fno-omit-frame-pointer \
		tests/test_tahap06.cpp $(SRC_LIB) -o build/test_tahap06_asan
	ASAN_OPTIONS=detect_leaks=1 ./build/test_tahap06_asan
	$(CXX) $(CXXFLAGS) -g -fsanitize=address,undefined -fno-omit-frame-pointer \
		tests/test_tahap07.cpp $(SRC_LIB) -o build/test_tahap07_asan
	ASAN_OPTIONS=detect_leaks=1 ./build/test_tahap07_asan
	$(CXX) $(CXXFLAGS) -g -fsanitize=address,undefined -fno-omit-frame-pointer \
		tests/test_tahap08.cpp $(SRC_LIB) -o build/test_tahap08_asan
	ASAN_OPTIONS=detect_leaks=1 ./build/test_tahap08_asan > /dev/null && echo "test_tahap08_asan: OK"
	$(CXX) $(CXXFLAGS) -g -fsanitize=address,undefined -fno-omit-frame-pointer \
		tests/test_tahap09.cpp $(SRC_LIB) -o build/test_tahap09_asan
	ASAN_OPTIONS=detect_leaks=1 ./build/test_tahap09_asan > /dev/null && echo "test_tahap09_asan: OK"
	$(CXX) $(CXXFLAGS) -g -fsanitize=address,undefined -fno-omit-frame-pointer \
		src/main.cpp $(SRC_LIB) -o build/sipeb_asan
	ASAN_OPTIONS=detect_leaks=1 ./build/sipeb_asan < tests/input_tahap08_e2e.txt > /dev/null && echo "sipeb_asan e2e08: OK"
	ASAN_OPTIONS=detect_leaks=1 ./build/sipeb_asan < tests/input_tahap09_e2e.txt > /dev/null && echo "sipeb_asan e2e09: OK"

larangan:
	@if grep -nE 'std::(sort|find|list|stack)|#include <(list|stack|algorithm)>' src/*.h src/*.cpp \
		| grep -vE ':[0-9]+:[[:space:]]*//'; then \
		echo "FAIL: ditemukan pemakaian yang dilarang"; exit 1; \
	else \
		echo "PASS: tidak ada std::sort/std::find/std::list/std::stack di src/"; \
	fi

clean:
	rm -rf build
