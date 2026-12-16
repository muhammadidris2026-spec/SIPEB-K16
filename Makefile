# Makefile SIPEB-K16 (C++17)
# Pemakaian:
#   make data      -> compile + jalankan generator dataset (seed 42)
#   make test04    -> compile + jalankan uji tahap 04
#   make test05    -> compile + jalankan uji tahap 05
#   make test06    -> compile + jalankan uji tahap 06
#   make test07    -> compile + jalankan uji tahap 07
#   make memcheck  -> uji tahap 04-07 dengan AddressSanitizer + UBSan
#   make larangan  -> pastikan src/ tidak memakai std::sort/find/list/stack
#   make clean     -> hapus folder build/

CXX      := g++
CXXFLAGS := -std=c++17 -Wall -Wextra -pedantic -Isrc
SRC_LIB  := src/validasi.cpp src/linked_list.cpp src/csv_loader.cpp src/ranking.cpp src/skor.cpp

.PHONY: data test04 test05 test06 test07 memcheck larangan clean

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

larangan:
	@if grep -nE 'std::(sort|find|list|stack)|#include <(list|stack|algorithm)>' src/*.h src/*.cpp \
		| grep -vE ':[0-9]+:[[:space:]]*//'; then \
		echo "FAIL: ditemukan pemakaian yang dilarang"; exit 1; \
	else \
		echo "PASS: tidak ada std::sort/std::find/std::list/std::stack di src/"; \
	fi

clean:
	rm -rf build
