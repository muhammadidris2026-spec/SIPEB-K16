// web/sipeb_core.js
// Logika inti demo web SIPEB-K16. Ini PORT dari source C++17 (src/validasi.cpp,
// src/skor.cpp, src/skor_akhir.cpp, src/ranking.cpp, src/riwayat.cpp).
// C++17 tetap implementasi utama; file ini hanya mencerminkan rumusnya untuk
// demo di browser. Kesamaan hasil diuji di TEST_PARITY.md (make parity).
// Tidak memakai Array.prototype.sort / find / indexOf untuk algoritma inti.
(function (global) {
  "use strict";

  // ---------------- Konstanta (sama dengan src/*.h) ----------------
  var BATAS_JARAK_MAX = 1000.0;
  var BATAS_VOLUME_MAX = 200.0;
  var SKOR_NETRAL = 50.0;
  var EPS_RENTANG = 1e-12;
  var EPS_SKOR = 1e-9;
  var TARGET_KM_PER_LITER = 12.0;
  var BOBOT_M1_JARAK = 50.0, BOBOT_M1_VOLUME = 30.0, BOBOT_M1_KONDISI = 20.0;
  var BOBOT_M2_EFISIENSI = 40.0, BOBOT_M2_KONSUMSI = 40.0, BOBOT_M2_DEVIASI = 20.0;
  var BOBOT_AKHIR_M1 = 0.5, BOBOT_AKHIR_M2 = 0.5;
  var KONDISI = ["Lancar", "sedang", "padat", "berat"];

  // ---------------- Validasi (src/validasi.cpp) ----------------
  function formatIdValid(id) {
    if (id.length !== 8) return false;
    if (id.substring(0, 5) !== "TRIP-") return false;
    for (var i = 5; i < 8; i++) {
      var ch = id.charAt(i);
      if (ch < "0" || ch > "9") return false;
    }
    return true;
  }

  function kondisiDikenal(k) {
    return k === "Lancar" || k === "sedang" || k === "padat" || k === "berat";
  }

  function nilaiKosong(t) {
    return t === "" || t === "NA" || t === "DATA_INCOMPLETE";
  }

  // Sama dengan parseAngka C++: hanya karakter desimal, tidak diawali e/E,
  // seluruh teks harus terbaca, hasil hingga. Underflow (mis. 1e-400) ditolak
  // seperti strtod yang memberi ERANGE.
  function parseAngka(t) {
    if (t === "") return null;
    for (var i = 0; i < t.length; i++) {
      var c = t.charAt(i);
      var sah = (c >= "0" && c <= "9") || c === "." || c === "-" || c === "+" || c === "e" || c === "E";
      if (!sah) return null;
    }
    if (t.charAt(0) === "e" || t.charAt(0) === "E") return null;
    var v = Number(t);
    if (!isFinite(v)) return null;
    if (v === 0) {
      var mantisa = t.split(/[eE]/)[0];
      if (/[1-9]/.test(mantisa)) return null; // underflow
    }
    return v;
  }

  function trip(id) {
    return {
      id_trip: id, jarak_km: NaN, volume_liter: NaN, kondisi: "", teks_jarak: "", teks_volume: "",
      status: "INVALID", alasan_status: "",
      skor_jarak: NaN, skor_volume: NaN, skor_kondisi: NaN, skor_efisiensi: NaN,
      skor_konsumsi100: NaN, skor_deviasi: NaN, m1: NaN, m2: NaN, skor_akhir: NaN, sudah_dihitung: false
    };
  }

  function tambahAlasan(a, t) { return a === "" ? t : a + "; " + t; }

  function tetapkanStatus(c) {
    var salah = "";
    if (!formatIdValid(c.id_trip)) salah = tambahAlasan(salah, "id_trip format bukan TRIP-NNN");
    if (!isFinite(c.jarak_km) || c.jarak_km <= 0 || c.jarak_km > BATAS_JARAK_MAX)
      salah = tambahAlasan(salah, "jarak_km di luar batas (0, 1000]");
    if (!isFinite(c.volume_liter) || c.volume_liter <= 0 || c.volume_liter > BATAS_VOLUME_MAX)
      salah = tambahAlasan(salah, "volume_liter di luar batas (0, 200]");
    if (!kondisiDikenal(c.kondisi)) salah = tambahAlasan(salah, "kondisi tidak dikenal");
    if (salah === "") { c.status = "VALID"; c.alasan_status = ""; }
    else { c.status = "INVALID"; c.alasan_status = salah; }
  }

  function buatCandidate(id, jarakTeks, volumeTeks, kondisi) {
    var c = trip(id);
    c.kondisi = kondisi;
    c.teks_jarak = jarakTeks;
    c.teks_volume = volumeTeks;
    var v;
    if (id === "" || !formatIdValid(id)) {
      c.status = "INVALID";
      c.alasan_status = "id_trip kosong atau format bukan TRIP-NNN";
      v = parseAngka(jarakTeks); if (v !== null) c.jarak_km = v;
      v = parseAngka(volumeTeks); if (v !== null) c.volume_liter = v;
      return c;
    }
    var kosong = "";
    if (nilaiKosong(jarakTeks)) kosong = tambahAlasan(kosong, "jarak_km kosong");
    if (nilaiKosong(volumeTeks)) kosong = tambahAlasan(kosong, "volume_liter kosong");
    if (nilaiKosong(kondisi)) kosong = tambahAlasan(kosong, "kondisi kosong");
    if (kosong !== "") {
      if (!nilaiKosong(jarakTeks)) { v = parseAngka(jarakTeks); if (v !== null) c.jarak_km = v; }
      if (!nilaiKosong(volumeTeks)) { v = parseAngka(volumeTeks); if (v !== null) c.volume_liter = v; }
      c.status = "DATA_INCOMPLETE";
      c.alasan_status = kosong;
      return c;
    }
    var salah = "";
    v = parseAngka(jarakTeks);
    if (v === null) salah = tambahAlasan(salah, "jarak_km bukan angka hingga"); else c.jarak_km = v;
    v = parseAngka(volumeTeks);
    if (v === null) salah = tambahAlasan(salah, "volume_liter bukan angka hingga"); else c.volume_liter = v;
    if (salah !== "") { c.status = "INVALID"; c.alasan_status = salah; return c; }
    tetapkanStatus(c);
    return c;
  }

  // ---------------- CSV (src/csv_loader.cpp) ----------------
  function pecahCsvKetat(baris) {
    var kolom = [], s = "", kutip = false;
    for (var i = 0; i < baris.length; i++) {
      var ch = baris.charAt(i);
      if (kutip) {
        if (ch === '"') {
          if (i + 1 < baris.length && baris.charAt(i + 1) === '"') { s += '"'; i++; }
          else kutip = false;
        } else s += ch;
      } else if (ch === '"' && s === "") kutip = true;
      else if (ch === ",") { kolom.push(s); s = ""; }
      else if (ch !== "\r") s += ch;
    }
    kolom.push(s);
    return kutip ? null : kolom;
  }

  function cariLinearId(daftar, id) {
    for (var i = 0; i < daftar.length; i++) {
      if (daftar[i].id_trip === id) return i;
    }
    return -1;
  }

  // Muat CSV ke array baru. Mengembalikan {berhasil, data, ditolak, pesan[]}.
  function muatCsv(teks) {
    var lap = { berhasil: false, data: [], ditolak: 0, pesan: [], valid: 0, data_incomplete: 0, invalid: 0 };
    var baris = teks.split("\n");
    if (baris.length === 0 || (baris.length === 1 && baris[0].replace("\r", "") === "")) {
      lap.pesan.push("file kosong");
      return lap;
    }
    var header = pecahCsvKetat(baris[0]) || [];
    function kol(n) { for (var i = 0; i < header.length; i++) if (header[i] === n) return i; return -1; }
    var iId = kol("id_trip"), iJ = kol("jarak_km"), iV = kol("volume_liter"), iK = kol("kondisi");
    if (iId < 0 || iJ < 0 || iV < 0 || iK < 0) {
      lap.pesan.push("baris 1: header wajib berisi id_trip, jarak_km, volume_liter, kondisi");
      return lap;
    }
    for (var n = 1; n < baris.length; n++) {
      var b = baris[n];
      if (b === "" || b === "\r") continue;
      var k = pecahCsvKetat(b);
      var no = n + 1;
      if (k === null) { lap.ditolak++; lap.pesan.push("baris " + no + ": tanda kutip tidak ditutup -> ditolak"); continue; }
      if (k.length !== header.length) {
        lap.ditolak++;
        lap.pesan.push("baris " + no + ": jumlah kolom " + k.length + ", seharusnya " + header.length + " -> ditolak");
        continue;
      }
      if (k[iId] === "") { lap.ditolak++; lap.pesan.push("baris " + no + ": id_trip kosong -> ditolak"); continue; }
      var c = buatCandidate(k[iId], k[iJ], k[iV], k[iK]);
      if (cariLinearId(lap.data, c.id_trip) >= 0) {
        lap.ditolak++;
        lap.pesan.push("baris " + no + ": id_trip duplikat " + c.id_trip + " -> ditolak (INVALID)");
        continue;
      }
      lap.data.push(c);
      if (c.status === "VALID") lap.valid++;
      else if (c.status === "DATA_INCOMPLETE") lap.data_incomplete++;
      else lap.invalid++;
    }
    lap.berhasil = true;
    return lap;
  }

  // Transaksional: gagal bila ada baris rusak/duplikat atau 0 record.
  function muatTransaksional(teks) {
    var lap = muatCsv(teks);
    if (lap.berhasil && lap.ditolak > 0) {
      lap.berhasil = false;
      lap.pesan.push("muat dibatalkan: " + lap.ditolak + " baris rusak/duplikat; data aktif tidak diubah");
    } else if (lap.berhasil && lap.data.length === 0) {
      lap.berhasil = false;
      lap.pesan.push("muat dibatalkan: file tidak berisi record; data aktif tidak diubah");
    }
    return lap;
  }

  function kutipCsv(v) {
    if (/[,"\n\r]/.test(v) || (v !== "" && (v.charAt(0) === " " || v.charAt(v.length - 1) === " "))) {
      return '"' + v.replace(/"/g, '""') + '"';
    }
    return v;
  }

  function angkaCsv(v, teksAsli) {
    if (isFinite(v)) {
      for (var p = 15; p <= 17; p++) {
        var s = String(Number(v.toPrecision(p)));
        if (Number(s) === v) return s;
      }
      return String(v);
    }
    if (teksAsli !== "" && !nilaiKosong(teksAsli)) return teksAsli;
    return "NA";
  }

  function simpanCsv(daftar) {
    var out = "id_trip,jarak_km,volume_liter,kondisi,status\n";
    for (var i = 0; i < daftar.length; i++) {
      var c = daftar[i];
      out += kutipCsv(c.id_trip) + "," + kutipCsv(angkaCsv(c.jarak_km, c.teks_jarak)) + "," +
        kutipCsv(angkaCsv(c.volume_liter, c.teks_volume)) + "," + kutipCsv(c.kondisi) + "," + c.status + "\n";
    }
    return out;
  }

  // ---------------- Skor (src/skor.cpp, src/skor_akhir.cpp) ----------------
  function normalisasiBenefit(x, mn, mx) {
    if (mx - mn <= EPS_RENTANG) return SKOR_NETRAL;
    return 100.0 * (x - mn) / (mx - mn);
  }
  function normalisasiCost(x, mn, mx) {
    if (mx - mn <= EPS_RENTANG) return SKOR_NETRAL;
    return 100.0 * (mx - x) / (mx - mn);
  }
  function batasi0sampai100(x) { return x < 0 ? 0 : (x > 100 ? 100 : x); }
  function hitungVeq(c) { return 100.0 * c.volume_liter / c.jarak_km; }
  function skorKondisi(k) {
    if (k === "Lancar") return 100.0;
    if (k === "sedang") return 75.0;
    if (k === "padat") return 50.0;
    if (k === "berat") return 25.0;
    return null;
  }
  function minMaks(a) {
    var mn = a[0], mx = a[0];
    for (var i = 1; i < a.length; i++) { if (a[i] < mn) mn = a[i]; if (a[i] > mx) mx = a[i]; }
    return [mn, mx];
  }
  function skorVolume(c, valid) {
    var V = [];
    for (var i = 0; i < valid.length; i++) if (valid[i].kondisi === c.kondisi) V.push(hitungVeq(valid[i]));
    if (V.length < 2) { V = []; for (i = 0; i < valid.length; i++) V.push(hitungVeq(valid[i])); }
    if (V.length === 0) return SKOR_NETRAL;
    var m = minMaks(V);
    return batasi0sampai100(normalisasiCost(hitungVeq(c), m[0], m[1]));
  }
  function agregasiM1(a, b, c) {
    return (BOBOT_M1_JARAK / 100.0) * a + (BOBOT_M1_VOLUME / 100.0) * b + (BOBOT_M1_KONDISI / 100.0) * c;
  }
  function hitungEfisiensi(j, v) { return (!isFinite(j) || !isFinite(v) || v <= 0) ? NaN : j / v; }
  function hitungKonsumsi100(j, v) { return (!isFinite(j) || !isFinite(v) || j <= 0) ? NaN : 100.0 * v / j; }
  function hitungDeviasi(e, t) {
    return (!isFinite(e) || !isFinite(t) || t <= 0) ? NaN : 100.0 * Math.abs(e - t) / t;
  }
  function agregasiM2(a, b, c) {
    return (BOBOT_M2_EFISIENSI / 100.0) * a + (BOBOT_M2_KONSUMSI / 100.0) * b + (BOBOT_M2_DEVIASI / 100.0) * c;
  }

  function resetSkor(daftar) {
    var f = ["skor_jarak", "skor_volume", "skor_kondisi", "skor_efisiensi", "skor_konsumsi100", "skor_deviasi",
      "m1", "m2", "skor_akhir"];
    for (var i = 0; i < daftar.length; i++) {
      for (var j = 0; j < f.length; j++) daftar[i][f[j]] = NaN;
      daftar[i].sudah_dihitung = false;
    }
  }

  // Reset -> M1 -> M2 -> S. Mengembalikan catatan normalisasi dan jejak panggilan.
  function hitungSemuaSkor(daftar, target, jejak) {
    if (target === undefined) target = TARGET_KM_PER_LITER;
    function masuk(n) { if (jejak) jejak.push("-> masuk " + n); }
    function keluar(n) { if (jejak) jejak.push("<- keluar " + n); }
    masuk("hitungSemuaSkor");
    resetSkor(daftar);
    var catatan = [], valid = [], i, c;
    for (i = 0; i < daftar.length; i++) if (daftar[i].status === "VALID") valid.push(daftar[i]);

    masuk("hitungSemuaM1");
    for (var k = 0; k < KONDISI.length; k++) {
      var n = 0, mn = 0, mx = 0;
      for (i = 0; i < valid.length; i++) {
        if (valid[i].kondisi === KONDISI[k]) {
          var e0 = hitungVeq(valid[i]);
          if (n === 0 || e0 < mn) mn = e0;
          if (n === 0 || e0 > mx) mx = e0;
          n++;
        }
      }
      if (n === 1) catatan.push("volume kondisi " + KONDISI[k] + ": stratum hanya 1 record, dibandingkan dengan semua record VALID");
      else if (n >= 2 && mx - mn <= EPS_RENTANG) catatan.push("volume kondisi " + KONDISI[k] + ": semua v_eq sama (max == min), skor volume = 50");
    }
    for (i = 0; i < valid.length; i++) {
      c = valid[i];
      c.skor_jarak = SKOR_NETRAL;
      c.skor_volume = skorVolume(c, valid);
      c.skor_kondisi = skorKondisi(c.kondisi);
      c.m1 = agregasiM1(c.skor_jarak, c.skor_volume, c.skor_kondisi);
    }
    keluar("hitungSemuaM1");

    masuk("hitungSemuaM2");
    if (valid.length > 0 && isFinite(target) && target > 0) {
      var r = null;
      for (i = 0; i < valid.length; i++) {
        c = valid[i];
        var e = hitungEfisiensi(c.jarak_km, c.volume_liter), kk = hitungKonsumsi100(c.jarak_km, c.volume_liter);
        var d = hitungDeviasi(e, target);
        if (r === null) r = { e0: e, e1: e, k0: kk, k1: kk, d0: d, d1: d };
        else {
          if (e < r.e0) r.e0 = e; if (e > r.e1) r.e1 = e;
          if (kk < r.k0) r.k0 = kk; if (kk > r.k1) r.k1 = kk;
          if (d < r.d0) r.d0 = d; if (d > r.d1) r.d1 = d;
        }
      }
      if (r.e1 - r.e0 <= EPS_RENTANG) catatan.push("efisiensi: semua nilai sama (max == min), skor = 50");
      if (r.k1 - r.k0 <= EPS_RENTANG) catatan.push("konsumsi per 100 km: semua nilai sama (max == min), skor = 50");
      if (r.d1 - r.d0 <= EPS_RENTANG) catatan.push("deviasi target: semua nilai sama (max == min), skor = 50");
      for (i = 0; i < valid.length; i++) {
        c = valid[i];
        var e2 = hitungEfisiensi(c.jarak_km, c.volume_liter), k2 = hitungKonsumsi100(c.jarak_km, c.volume_liter);
        var d2 = hitungDeviasi(e2, target);
        c.skor_efisiensi = normalisasiBenefit(e2, r.e0, r.e1);
        c.skor_konsumsi100 = normalisasiCost(k2, r.k0, r.k1);
        c.skor_deviasi = normalisasiCost(d2, r.d0, r.d1);
        c.m2 = agregasiM2(c.skor_efisiensi, c.skor_konsumsi100, c.skor_deviasi);
      }
    }
    keluar("hitungSemuaM2");

    for (i = 0; i < valid.length; i++) {
      c = valid[i];
      if (isFinite(c.m1) && isFinite(c.m2)) {
        c.skor_akhir = BOBOT_AKHIR_M1 * c.m1 + BOBOT_AKHIR_M2 * c.m2;
        c.sudah_dihitung = true;
      }
    }
    keluar("hitungSemuaSkor");
    return { catatan: catatan, dihitung: valid.length, dilewati: daftar.length - valid.length };
  }

  // ---------------- Ranking (src/ranking.cpp) ----------------
  function lebihDulu(a, b) {
    if (Math.abs(a.skor_akhir - b.skor_akhir) > EPS_SKOR) return a.skor_akhir > b.skor_akhir;
    if (Math.abs(a.m2 - b.m2) > EPS_SKOR) return a.m2 > b.m2;
    return a.id_trip < b.id_trip;
  }

  // Selection Sort manual pada salinan record VALID. Mengembalikan {data, perbandingan}.
  function bangunRanking(daftar, jejak) {
    function masuk(n) { if (jejak) jejak.push("-> masuk " + n); }
    function keluar(n) { if (jejak) jejak.push("<- keluar " + n); }
    masuk("bangunRanking");
    var v = [];
    for (var i = 0; i < daftar.length; i++) if (daftar[i].status === "VALID") v.push(daftar[i]);
    masuk("urutkanRanking");
    var perbandingan = 0;
    for (i = 0; i < v.length - 1; i++) {
      var terbaik = i;
      for (var j = i + 1; j < v.length; j++) {
        perbandingan++;
        if (lebihDulu(v[j], v[terbaik])) terbaik = j;
      }
      if (terbaik !== i) { var t = v[i]; v[i] = v[terbaik]; v[terbaik] = t; }
    }
    keluar("urutkanRanking");
    keluar("bangunRanking");
    return { data: v, perbandingan: perbandingan };
  }

  function cariKondisiLinear(daftar, k) {
    var hasil = [];
    for (var i = 0; i < daftar.length; i++) if (daftar[i].kondisi === k) hasil.push(daftar[i]);
    return hasil;
  }

  // ---------------- Stack manual (src/riwayat.cpp) ----------------
  function StackAksi(kapasitas) {
    this.kapasitas = kapasitas || 50;
    this.data = new Array(this.kapasitas);
    this.atas = 0;
  }
  StackAksi.prototype.push = function (a) {
    if (this.atas >= this.kapasitas) return false;
    this.data[this.atas] = a; this.atas++; return true;
  };
  StackAksi.prototype.pop = function () {
    if (this.atas === 0) return null;
    this.atas--; var a = this.data[this.atas]; this.data[this.atas] = undefined; return a;
  };
  StackAksi.prototype.peek = function () { return this.atas === 0 ? null : this.data[this.atas - 1]; };
  StackAksi.prototype.isEmpty = function () { return this.atas === 0; };
  StackAksi.prototype.size = function () { return this.atas; };
  StackAksi.prototype.kosongkan = function () { while (this.atas > 0) this.pop(); };

  var api = {
    BATAS_JARAK_MAX: BATAS_JARAK_MAX, BATAS_VOLUME_MAX: BATAS_VOLUME_MAX, TARGET_KM_PER_LITER: TARGET_KM_PER_LITER,
    KONDISI: KONDISI, formatIdValid: formatIdValid, kondisiDikenal: kondisiDikenal, parseAngka: parseAngka,
    buatCandidate: buatCandidate, pecahCsvKetat: pecahCsvKetat, muatCsv: muatCsv, muatTransaksional: muatTransaksional,
    simpanCsv: simpanCsv, hitungSemuaSkor: hitungSemuaSkor, bangunRanking: bangunRanking, lebihDulu: lebihDulu,
    cariLinearId: cariLinearId, cariKondisiLinear: cariKondisiLinear, StackAksi: StackAksi,
    hitungEfisiensi: hitungEfisiensi, hitungKonsumsi100: hitungKonsumsi100, hitungDeviasi: hitungDeviasi
  };
  if (typeof module !== "undefined" && module.exports) module.exports = api;
  else global.SIPEB = api;
})(this);
