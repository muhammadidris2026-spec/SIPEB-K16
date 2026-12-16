# Makefile SIPEB-K16 (C++17)
# Pemakaian:
#   make data      -> compile + jalankan generator dataset (seed 42)
#   make test04    -> compile + jalankan uji tahap 04
#   make memcheck  -> uji tahap 04 dengan AddressSanitizer + UBSan
#   make clean     -> hapus folder build/

CXX      := g++
CXXFLAGS := -std=c++17 -Wall -Wextra -pedantic -Isrc
SRC_LIB  := src/validasi.cpp src/linked_list.cpp src/csv_loader.cpp

.PHONY: data test04 memcheck clean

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

memcheck: | build
	$(CXX) $(CXXFLAGS) -g -fsanitize=address,undefined -fno-omit-frame-pointer \
		tests/test_tahap04.cpp $(SRC_LIB) -o build/test_tahap04_asan
	ASAN_OPTIONS=detect_leaks=1 ./build/test_tahap04_asan

clean:
	rm -rf build
