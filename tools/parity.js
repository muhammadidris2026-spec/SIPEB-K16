// tools/parity.js
// Tahap 12: mencetak test vector paritas dari logika web (web/sipeb_core.js).
// Output harus identik dengan ./build/parity (C++17). Jalankan dari root repo:
//   node tools/parity.js > build/parity_js.txt
"use strict";
var fs = require("fs");
var S = require("../web/sipeb_core.js");

function f10(v) { return (v !== v) ? "NaN" : v.toFixed(10); }

function cetakList(tag, data) {
  S.hitungSemuaSkor(data);
  var out = [];
  for (var i = 0; i < data.length; i++) {
    var c = data[i];
    out.push(tag + "|" + c.id_trip + "|" + c.status + "|" + c.alasan_status + "|" + f10(c.m1) + "|" + f10(c.m2) + "|" + f10(c.skor_akhir));
  }
  var r = S.bangunRanking(data);
  var ids = [];
  for (i = 0; i < r.data.length; i++) ids.push(r.data[i].id_trip);
  out.push(tag + "|RANKING|" + ids.join(",") + "|perbandingan=" + r.perbandingan);
  return out;
}

var baris = [];
var V1 = S.muatCsv(fs.readFileSync("data/dataset_synthetic.csv", "utf8")).data;
baris = baris.concat(cetakList("V1", V1));
var V2 = S.muatCsv(fs.readFileSync("data/test_fixture_invalid.csv", "utf8")).data;
baris = baris.concat(cetakList("V2", V2));

var v3 = "id_trip,jarak_km,volume_liter,kondisi\n" +
  "TRIP-101,80,6.4,Lancar\n" +
  "TRIP-102,80,6.4,Lancar\n" +
  "TRIP-103,45.5,4.1,sedang\n" +
  "TRIP-104,30,3.75,berat\n" +
  "TRIP-105,120,9,Lancar\n" +
  "TRIP-106,NA,4,padat\n" +
  "TRIP-107,50,4,Padat\n";
var V3 = S.muatCsv(v3).data;
baris = baris.concat(cetakList("V3", V3));
var simpan = S.simpanCsv(V3).split("\n");
for (var i = 0; i < simpan.length; i++) if (simpan[i] !== "") baris.push("V7|" + simpan[i]);

var V4 = S.muatCsv("id_trip,jarak_km,volume_liter,kondisi\nTRIP-201,60,5,sedang\nTRIP-202,60,5,sedang\n").data;
baris = baris.concat(cetakList("V4", V4));

var kasus = [
  ["TRIP-301", "1000", "50", "Lancar"], ["TRIP-302", "1000.01", "50", "Lancar"],
  ["TRIP-303", "0", "5", "sedang"], ["TRIP-304", "900", "200", "padat"],
  ["TRIP-305", "900", "200.01", "padat"], ["TRIP-306", "NA", "5", "sedang"],
  ["TRIP-307", "45", "", "Lancar"], ["TRIP-308", "abc", "3.5", "sedang"],
  ["TRIP-309", "0x10", "2", "sedang"], ["TRIP-310", " 45", "3", "sedang"],
  ["TRIP-311", "1e2", "8", "sedang"], ["TRIP-312", "40", "3.5", "lancar"],
  ["TRIP-12", "40", "3.5", "sedang"], ["TRIP-313", "1e-400", "3", "sedang"],
  ["TRIP-314", "-12", "1.5", "padat"], ["TRIP-315", "inf", "nan", "berat"]
];
for (i = 0; i < kasus.length; i++) {
  var c = S.buatCandidate(kasus[i][0], kasus[i][1], kasus[i][2], kasus[i][3]);
  baris.push("V5|" + kasus[i][0] + "|" + c.status + "|" + c.alasan_status);
}

var d6 = S.muatCsv(fs.readFileSync("data/dataset_synthetic.csv", "utf8")).data;
S.hitungSemuaSkor(d6);
var r6 = S.bangunRanking(d6).data;
var ids = ["TRIP-005", "TRIP-006", "TRIP-030", "TRIP-023", "TRIP-999", ""];
for (i = 0; i < ids.length; i++) baris.push("V6|id|" + ids[i] + "|" + S.cariLinearId(r6, ids[i]));
var ks = ["Lancar", "sedang", "padat", "berat", "macet"];
for (i = 0; i < ks.length; i++) baris.push("V6|kondisi|" + ks[i] + "|" + S.cariKondisiLinear(d6, ks[i]).length);

process.stdout.write(baris.join("\n") + "\n");
