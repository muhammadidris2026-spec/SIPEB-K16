// tools/buat_data_js.js — menyalin dataset dan fixture ke web/data.js (dipakai demo web).
"use strict";
var fs = require("fs");
var isi = "// web/data.js — DIBUAT OTOMATIS oleh `make web` dari data/*.csv. Jangan diedit manual.\n" +
  "window.SIPEB_DATA = {\n  dataset: " + JSON.stringify(fs.readFileSync("data/dataset_synthetic.csv", "utf8")) +
  ",\n  fixture: " + JSON.stringify(fs.readFileSync("data/test_fixture_invalid.csv", "utf8")) + "\n};\n";
fs.writeFileSync("web/data.js", isi);
console.log("web/data.js ditulis (" + isi.length + " byte)");
