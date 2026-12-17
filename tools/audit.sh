#!/usr/bin/env bash
# tools/audit.sh — audit final tahap 12: secret, data pribadi, dan layanan berbayar.
# Dijalankan dari root repo: make audit. Exit 1 bila ada temuan.
set -u
gagal=0
FILES=$(git ls-files 2>/dev/null; git ls-files --others --exclude-standard 2>/dev/null)
FILES=$(printf '%s\n' $FILES | grep -vE '^tools/audit\.sh$' | sort -u)

cek() {  # cek <nama> <regex>
  local hasil
  hasil=$(printf '%s\n' $FILES | xargs -r grep -nIE "$2" 2>/dev/null | head -5)
  if [ -n "$hasil" ]; then
    echo "FAIL: $1"; echo "$hasil" | sed 's/^/   /' | cut -c1-120; gagal=1
  else
    echo "PASS: $1"
  fi
}

cek "token GitHub (ghp_/gho_/github_pat_)" '(ghp|gho|ghu|ghs|ghr)_[A-Za-z0-9]{20,}|github_pat_[A-Za-z0-9_]{20,}'
cek "kunci AWS / Google / OpenAI / Anthropic" 'AKIA[0-9A-Z]{16}|AIza[0-9A-Za-z_-]{30,}|sk-[A-Za-z0-9_-]{20,}'
cek "private key" '-----BEGIN [A-Z ]*PRIVATE KEY-----'
cek "penugasan password/secret/token/api_key" '(password|passwd|secret|api[_-]?key|access[_-]?token)[[:space:]]*[:=][[:space:]]*["'"'"'][^"'"'"']{6,}'
cek "alamat email pribadi" '[A-Za-z0-9._%+-]+@(gmail|yahoo|outlook|hotmail)\.com'

if printf '%s\n' $FILES | grep -qE '(^|/)\.env($|\.)|credentials\.json|id_rsa'; then
  echo "FAIL: file kredensial (.env / credentials.json / id_rsa) ada di repository"; gagal=1
else
  echo "PASS: tidak ada file .env / credentials.json / id_rsa"
fi

# Layanan/dependency berbayar atau eksternal: demo web harus mandiri (tanpa CDN, API, analytics).
ext=$(grep -nIE 'https?://' web/*.html web/*.js web/*.css 2>/dev/null | head -5)
if [ -n "$ext" ]; then echo "FAIL: demo web memanggil URL eksternal"; echo "$ext" | sed 's/^/   /'; gagal=1
else echo "PASS: demo web tidak memuat CDN/API/layanan eksternal"; fi
if printf '%s\n' $FILES | grep -qE '(^|/)(package\.json|requirements\.txt|Gemfile|Dockerfile)$'; then
  echo "FAIL: ada file dependency/hosting tambahan"; gagal=1
else
  echo "PASS: tidak ada package.json/requirements.txt/Dockerfile (tanpa dependency berbayar)"
fi

[ $gagal -eq 0 ] && echo "AUDIT: PASS" || echo "AUDIT: FAIL"
exit $gagal
