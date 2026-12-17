// web/app.js — antarmuka demo. Semua rumus ada di sipeb_core.js (port C++17).
(function () {
  "use strict";
  var S = window.SIPEB;
  var aktif = [];            // data aktif (urutan seperti linked list di C++)
  var riwayat = new S.StackAksi(50);
  var jejak = [];
  var sorotId = "";

  function $(id) { return document.getElementById(id); }
  function f2(v) { return (v !== v) ? "-" : v.toFixed(2); }
  function angka(v) { return (v !== v) ? "NA" : String(v); }
  function esc(t) {
    return String(t).replace(/&/g, "&amp;").replace(/</g, "&lt;").replace(/>/g, "&gt;").replace(/"/g, "&quot;");
  }
  function salin(c) { return JSON.parse(JSON.stringify(c, function (k, v) { return (v !== v) ? "__NaN" : v; }), function (k, v) { return v === "__NaN" ? NaN : v; }); }
  function pesan(id, teks, ok) {
    var el = $(id);
    el.textContent = teks;
    el.className = "pesan " + (ok ? "ok" : "gagal");
  }

  function hitungUlang() {
    jejak = [];
    var lap = S.hitungSemuaSkor(aktif, S.TARGET_KM_PER_LITER, jejak);
    jejak.push("-> masuk tampilkanRanking");
    var r = S.bangunRanking(aktif, jejak);
    jejak.push("<- keluar tampilkanRanking");
    tampil(lap, r);
  }

  function tampil(lap, r) {
    var v = 0, di = 0, inv = 0, i;
    for (i = 0; i < aktif.length; i++) {
      if (aktif[i].status === "VALID") v++;
      else if (aktif[i].status === "DATA_INCOMPLETE") di++;
      else inv++;
    }
    $("info-skenario").innerHTML = "Seed 42 · target <strong>" + S.TARGET_KM_PER_LITER.toFixed(1) +
      " km/L</strong> (asumsi simulasi) · " + aktif.length + " record (VALID " + v + ", DATA_INCOMPLETE " + di +
      ", INVALID " + inv + ")" + (lap.catatan.length ? "<br><span class='kecil'>Catatan: " + esc(lap.catatan.join("; ")) + "</span>" : "");

    var h = "<tr><th>No</th><th class='kiri'>id_trip</th><th>M1</th><th>M2</th><th>S</th></tr>";
    for (i = 0; i < r.data.length; i++) {
      var c = r.data[i];
      h += "<tr" + (c.id_trip === sorotId ? " class='sorot'" : "") + "><td>" + (i + 1) + "</td><td class='kiri'>" +
        esc(c.id_trip) + "</td><td>" + f2(c.m1) + "</td><td>" + f2(c.m2) + "</td><td><strong>" + f2(c.skor_akhir) + "</strong></td></tr>";
    }
    if (r.data.length === 0) h += "<tr><td colspan='5' class='kiri'>Ranking kosong: tidak ada record VALID.</td></tr>";
    $("tabel-ranking").innerHTML = h;
    $("info-sort").textContent = "Selection Sort: " + r.data.length + " record VALID, " + r.perbandingan + " perbandingan.";

    var t = "";
    for (i = 0; i < aktif.length; i++) {
      if (aktif[i].status !== "VALID") {
        t += "<li><strong>" + esc(aktif[i].id_trip) + "</strong> <span class='st-" + aktif[i].status + "'>" + aktif[i].status +
          "</span> — " + esc(aktif[i].alasan_status) + "</li>";
      }
    }
    $("ditolak").innerHTML = t ? "<ul class='kecil'>" + t + "</ul>" : "<p class='kecil'>Semua record VALID; tidak ada yang dikecualikan.</p>";

    var d = "<tr><th class='kiri'>id_trip</th><th>jarak km</th><th>volume L</th><th class='kiri'>kondisi</th><th class='kiri'>status</th>" +
      "<th>Jarak</th><th>Volume</th><th>Kondisi</th><th>km/L</th><th>L/100km</th><th>Deviasi</th><th>M1</th><th>M2</th><th>S</th></tr>";
    for (i = 0; i < aktif.length; i++) {
      var a = aktif[i];
      d += "<tr" + (a.id_trip === sorotId ? " class='sorot'" : "") + "><td class='kiri'>" + esc(a.id_trip) + "</td><td>" +
        (a.jarak_km !== a.jarak_km ? "-" : a.jarak_km) + "</td><td>" + (a.volume_liter !== a.volume_liter ? "-" : a.volume_liter) +
        "</td><td class='kiri'>" + esc(a.kondisi || "-") + "</td><td class='kiri st-" + a.status + "' title='" + esc(a.alasan_status) + "'>" +
        a.status + "</td><td>" + f2(a.skor_jarak) + "</td><td>" + f2(a.skor_volume) + "</td><td>" + f2(a.skor_kondisi) +
        "</td><td>" + f2(a.skor_efisiensi) + "</td><td>" + f2(a.skor_konsumsi100) + "</td><td>" + f2(a.skor_deviasi) +
        "</td><td>" + f2(a.m1) + "</td><td>" + f2(a.m2) + "</td><td><strong>" + f2(a.skor_akhir) + "</strong></td></tr>";
    }
    $("tabel-data").innerHTML = d;

    var rw = "";
    for (i = riwayat.atas - 1; i >= 0; i--) {
      rw += "<li>" + riwayat.data[i].jenis + " " + esc(riwayat.data[i].id_trip) + (i === riwayat.atas - 1 ? " ← puncak" : "") + "</li>";
    }
    $("riwayat").innerHTML = rw || "<li style='list-style:none'>Riwayat kosong.</li>";

    var indent = 0, js = [];
    for (i = 0; i < jejak.length; i++) {
      if (jejak[i].indexOf("<-") === 0) indent--;
      js.push(new Array(indent + 1).join("  ") + jejak[i]);
      if (jejak[i].indexOf("->") === 0) indent++;
    }
    $("jejak-isi").textContent = js.join("\n");
  }

  function gantiData(teks, sumber) {
    var lap = S.muatTransaksional(teks);
    if (!lap.berhasil) {
      pesan("pesan-muat", "Gagal memuat " + sumber + ". Data aktif tidak diubah.\n" + lap.pesan.join("\n"), false);
      return;
    }
    aktif = lap.data;
    riwayat.kosongkan();
    sorotId = "";
    pesan("pesan-muat", "Dimuat dari " + sumber + ": " + aktif.length + " record (VALID " + lap.valid + ", DATA_INCOMPLETE " +
      lap.data_incomplete + ", INVALID " + lap.invalid + ").", true);
    hitungUlang();
  }

  function catat(a) {
    if (!riwayat.push(a)) pesan("pesan-crud", "Riwayat penuh (50). Aksi tetap dilakukan tetapi tidak bisa di-undo.", false);
  }

  function bacaForm() {
    return {
      id: $("f-id").value.trim(), jarak: $("f-jarak").value.trim(),
      volume: $("f-volume").value.trim(), kondisi: $("f-kondisi").value
    };
  }

  function cekAngka(t, nama) {
    if (t === "") return nama + " tidak boleh kosong. Ketik angka atau NA.";
    if (t !== "NA" && S.parseAngka(t) === null) return "\"" + t + "\" bukan angka. Ketik angka (contoh 45.5) atau NA.";
    return "";
  }

  $("btn-tambah").onclick = function () {
    var f = bacaForm();
    if (f.id === "") return pesan("pesan-crud", "id_trip tidak boleh kosong.", false);
    if (S.cariLinearId(aktif, f.id) >= 0) return pesan("pesan-crud", "Ditolak: id " + f.id + " sudah ada.", false);
    var e = cekAngka(f.jarak, "jarak_km") || cekAngka(f.volume, "volume_liter");
    if (e) return pesan("pesan-crud", e, false);
    var c = S.buatCandidate(f.id, f.jarak, f.volume, f.kondisi);
    aktif.push(c);
    catat({ jenis: "TAMBAH", id_trip: c.id_trip });
    sorotId = c.id_trip;
    pesan("pesan-crud", "Ditambahkan " + c.id_trip + " dengan status " + c.status + (c.alasan_status ? " (" + c.alasan_status + ")" : "") + ".", c.status === "VALID");
    hitungUlang();
  };

  $("btn-ubah").onclick = function () {
    var f = bacaForm();
    var i = S.cariLinearId(aktif, f.id);
    if (i < 0) return pesan("pesan-crud", "id " + f.id + " tidak ditemukan.", false);
    var lama = aktif[i];
    var j = f.jarak === "" ? angka(lama.jarak_km) : f.jarak;
    var v = f.volume === "" ? angka(lama.volume_liter) : f.volume;
    var e = cekAngka(j, "jarak_km") || cekAngka(v, "volume_liter");
    if (e) return pesan("pesan-crud", e, false);
    var baru = S.buatCandidate(f.id, j, v, f.kondisi);
    catat({ jenis: "UBAH", id_trip: f.id, sebelum: salin(lama) });
    aktif[i] = baru;
    sorotId = f.id;
    pesan("pesan-crud", "Diubah " + f.id + ", status sekarang " + baru.status + (baru.alasan_status ? " (" + baru.alasan_status + ")" : "") + ". Kosongkan jarak/volume untuk mempertahankan nilai lama.", baru.status === "VALID");
    hitungUlang();
  };

  $("btn-hapus").onclick = function () {
    var id = $("f-id").value.trim();
    var i = S.cariLinearId(aktif, id);
    if (i < 0) return pesan("pesan-crud", "id " + id + " tidak ditemukan.", false);
    if (!window.confirm("Hapus " + id + "?")) return pesan("pesan-crud", "Batal hapus.", false);
    catat({ jenis: "HAPUS", id_trip: id, sebelum: salin(aktif[i]), posisi: i });
    aktif.splice(i, 1);
    pesan("pesan-crud", "Dihapus " + id + ". Sisa " + aktif.length + " record.", true);
    hitungUlang();
  };

  $("btn-undo").onclick = function () {
    var a = riwayat.peek();
    if (a === null) return pesan("pesan-crud", "Tidak ada aksi untuk di-undo (riwayat kosong).", false);
    var i = S.cariLinearId(aktif, a.id_trip);
    if (a.jenis === "TAMBAH" && i >= 0) aktif.splice(i, 1);
    else if (a.jenis === "UBAH" && i >= 0) aktif[i] = a.sebelum;
    else if (a.jenis === "HAPUS" && i < 0) aktif.splice(a.posisi, 0, a.sebelum);
    else return pesan("pesan-crud", "Undo gagal untuk " + a.id_trip + ".", false);
    riwayat.pop();
    sorotId = a.id_trip;
    pesan("pesan-crud", "Undo " + a.jenis + ": " + a.id_trip + ". Sisa riwayat " + riwayat.size() + ".", true);
    hitungUlang();
  };

  $("btn-cari-id").onclick = function () {
    var id = $("c-id").value.trim();
    if (id === "") return pesan("hasil-cari", "Masukkan id_trip.", false);
    var diperiksa = 0, ketemu = null;
    for (var i = 0; i < aktif.length; i++) {   // linear search, dicatat jumlah langkahnya
      diperiksa++;
      if (aktif[i].id_trip === id) { ketemu = aktif[i]; break; }
    }
    sorotId = ketemu ? id : "";
    hitungUlang();
    if (!ketemu) return pesan("hasil-cari", "id " + id + " tidak ditemukan (" + diperiksa + " record diperiksa).", false);
    pesan("hasil-cari", "Ditemukan setelah " + diperiksa + " record: " + ketemu.id_trip + " | jarak " + angka(ketemu.jarak_km) +
      " km | volume " + angka(ketemu.volume_liter) + " L | " + (ketemu.kondisi || "-") + " | " + ketemu.status +
      (ketemu.alasan_status ? " (" + ketemu.alasan_status + ")" : "") +
      (ketemu.sudah_dihitung ? "\nM1 " + f2(ketemu.m1) + " | M2 " + f2(ketemu.m2) + " | S " + f2(ketemu.skor_akhir) : ""), true);
  };

  $("btn-cari-kondisi").onclick = function () {
    var k = $("c-kondisi").value;
    var h = S.cariKondisiLinear(aktif, k), ids = [];
    for (var i = 0; i < h.length; i++) ids.push(h[i].id_trip);
    pesan("hasil-cari", h.length ? h.length + " record dengan kondisi " + k + ": " + ids.join(" ") : "Tidak ada record dengan kondisi " + k + ".", h.length > 0);
  };

  $("btn-dataset").onclick = function () { gantiData(window.SIPEB_DATA.dataset, "dataset_synthetic.csv"); };
  $("btn-fixture").onclick = function () { gantiData(window.SIPEB_DATA.fixture, "test_fixture_invalid.csv"); };
  $("file-csv").onchange = function (ev) {
    var f = ev.target.files[0];
    if (!f) return;
    var rd = new FileReader();
    rd.onload = function () { gantiData(String(rd.result), f.name); };
    rd.readAsText(f);
    ev.target.value = "";
  };
  $("btn-unduh").onclick = function () {
    var blob = new Blob([S.simpanCsv(aktif)], { type: "text/csv" });
    var a = document.createElement("a");
    a.href = URL.createObjectURL(blob);
    a.download = "data_tersimpan.csv";
    document.body.appendChild(a);
    a.click();
    document.body.removeChild(a);
  };

  gantiData(window.SIPEB_DATA.dataset, "dataset_synthetic.csv");
})();
