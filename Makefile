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
#   make test10    -> test plan tahap 10; tulis docs/hasil_uji_tahap10.md + tests/log_tahap10.txt
#   make test      -> jalankan semua uji tahap 04-10
#   make cleanbuild -> rm build lalu compile semua dengan -Werror (0 warning wajib)
#   make validate  -> validator tahap 11; tulis docs/validation_report.md + tests/log_tahap11.txt
#   make test11    -> validator: dataset harus PASS, file rusak harus FAIL
#   make parity    -> test vector C++17 vs logika web (node); log di tests/log_parity.txt
#   make web       -> buat web/data.js dari data/*.csv lalu salin demo web ke docs/ (GitHub Pages)
#   make audit     -> audit secret, data pribadi, dan layanan berbayar
#   make final     -> cleanbuild + test + test11 + parity + larangan + audit (cek akhir tahap 12)
#   make app       -> compile aplikasi console build/sipeb
#   make run       -> compile + jalankan aplikasi (dataset default)
#   make e2e08     -> jalankan aplikasi dengan input skrip, log ke tests/log_tahap08_e2e.txt
#   make memcheck  -> uji tahap 04-10 + validator dengan AddressSanitizer + UBSan
#   make larangan  -> pastikan src/ tidak memakai std::sort/find/list/stack
#   make clean     -> hapus folder build/

CXX      := g++
CXXFLAGS := -std=c++17 -Wall -Wextra -pedantic -Isrc
SRC_LIB  := src/validasi.cpp src/linked_list.cpp src/csv_loader.cpp src/ranking.cpp src/skor.cpp \
            src/skor_akhir.cpp src/menu.cpp src/riwayat.cpp

.PHONY: data test04 test05 test06 test07 test08 test09 test10 test11 validate parity web audit final test cleanbuild app run e2e08 e2e09 memcheck larangan clean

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

build/test_tahap10: tests/test_tahap10.cpp $(SRC_LIB) src/*.h | build
	$(CXX) $(CXXFLAGS) tests/test_tahap10.cpp $(SRC_LIB) -o $@

test10: build/test_tahap10
	./build/test_tahap10 > tests/log_tahap10.txt; status=$$?; tail -2 tests/log_tahap10.txt; exit $$status

UJI := 04 05 06 07 08 09 10
test: $(foreach t,$(UJI),build/test_tahap$(t))
	@gagal=0; for t in 04 05 06 07 08 09; do printf "test_tahap$$t: "; ./build/test_tahap$$t | tail -1 || gagal=1; done; \
	printf "test_tahap10: "; ./build/test_tahap10 > tests/log_tahap10.txt || gagal=1; tail -1 tests/log_tahap10.txt; exit $$gagal

build/validator: tools/validator.cpp $(SRC_LIB) src/*.h | build
	$(CXX) $(CXXFLAGS) -Isrc tools/validator.cpp $(SRC_LIB) -o $@

validate: build/validator
	./build/validator data/dataset_synthetic.csv --laporan docs/validation_report.md > tests/log_tahap11.txt; \
	status=$$?; grep -E 'Ringkasan|Laporan' tests/log_tahap11.txt; exit $$status

test11: build/validator
	@./build/validator data/dataset_synthetic.csv > /dev/null && echo "validator dataset utama: PASS (exit 0)" || { echo "validator dataset utama: FAIL"; exit 1; }
	@if ./build/validator data/test_fixture_invalid.csv > /dev/null; then echo "validator fixture rusak: FAIL (seharusnya ditolak)"; exit 1; \
	else echo "validator fixture rusak: PASS (ditolak, exit 1)"; fi
	@printf 'id_trip,jarak_km,volume_liter,kondisi,data_origin,seed\nTRIP-001,50.0,4.00,Lancar,SYNTHETIC,42\nTRIP-001,60.0,5.00,sedang,SYNTHETIC,42\n' > build/v_dup.csv
	@if ./build/validator build/v_dup.csv > /dev/null; then echo "validator id duplikat: FAIL (seharusnya ditolak)"; exit 1; \
	else echo "validator id duplikat + kurang dari 30: PASS (ditolak, exit 1)"; fi

build/parity: tools/parity.cpp $(SRC_LIB) src/*.h | build
	$(CXX) $(CXXFLAGS) -Isrc tools/parity.cpp $(SRC_LIB) -o $@

parity: build/parity
	@./build/parity > build/parity_cpp.txt
	@node tools/parity.js > build/parity_js.txt
	@{ echo "C++17: $$(wc -l < build/parity_cpp.txt) baris, web JS: $$(wc -l < build/parity_js.txt) baris"; \
	  if diff build/parity_cpp.txt build/parity_js.txt > build/parity_diff.txt; then echo "PARITY: PASS (identik)"; \
	  else echo "PARITY: FAIL"; cat build/parity_diff.txt; fi; } | tee tests/log_parity.txt
	@diff -q build/parity_cpp.txt build/parity_js.txt > /dev/null

WEB_FILES := index.html style.css app.js sipeb_core.js data.js
web:
	node tools/buat_data_js.js
	for f in $(WEB_FILES); do cp web/$$f docs/$$f; done
	touch docs/.nojekyll
	@for f in $(WEB_FILES); do cmp -s web/$$f docs/$$f || { echo "docs/$$f beda dengan web/$$f"; exit 1; }; done
	@echo "web: PASS (docs/ siap untuk GitHub Pages)"

audit:
	@bash tools/audit.sh

final: cleanbuild
	@$(MAKE) --no-print-directory test
	@$(MAKE) --no-print-directory test11
	@$(MAKE) --no-print-directory parity
	@$(MAKE) --no-print-directory larangan
	@$(MAKE) --no-print-directory audit

cleanbuild:
	rm -rf build
	$(MAKE) --no-print-directory CXXFLAGS="$(CXXFLAGS) -Werror" $(foreach t,$(UJI),build/test_tahap$(t)) build/sipeb build/generate_data build/validator build/parity
	@echo "cleanbuild: PASS (C++17, -Wall -Wextra -pedantic -Werror)"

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
		tests/test_tahap10.cpp $(SRC_LIB) -o build/test_tahap10_asan
	ASAN_OPTIONS=detect_leaks=1 ./build/test_tahap10_asan > /dev/null && echo "test_tahap10_asan: OK"
	$(CXX) $(CXXFLAGS) -g -fsanitize=address,undefined -fno-omit-frame-pointer -Isrc \
		tools/validator.cpp $(SRC_LIB) -o build/validator_asan
	ASAN_OPTIONS=detect_leaks=1 ./build/validator_asan data/dataset_synthetic.csv > /dev/null && echo "validator_asan dataset: OK"
	ASAN_OPTIONS=detect_leaks=1 ./build/validator_asan data/test_fixture_invalid.csv > /dev/null; test $$? -eq 1 && echo "validator_asan fixture: OK"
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
