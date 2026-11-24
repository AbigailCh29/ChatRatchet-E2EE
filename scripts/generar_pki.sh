#!/usr/bin/env bash
# CA and two short-lived demo certificates; run from project root.
set -euo pipefail
umask 077
DIR="${1:-pki_demo}"
if [[ -n "${MSYSTEM:-}" ]] && command -v cygpath >/dev/null; then DIR="$(cygpath -u "$DIR")"; fi
if [[ -e "$DIR" ]]; then echo "La carpeta ya existe; no se sobrescriben llaves."; exit 1; fi
mkdir -p "$DIR"
# MSYS2 automatically converts slash-prefixed strings into paths; disable for -subj.
export MSYS2_ARG_CONV_EXCL='/CN='
openssl req -x509 -newkey rsa:2048 -nodes -sha256 -days 30 \
  -keyout "$DIR/ca.key" -out "$DIR/ca.crt" -subj '/CN=ChatRatchet Demo CA' \
  -addext 'basicConstraints=critical,CA:TRUE' -addext 'keyUsage=critical,keyCertSign,cRLSign'
for NAME in alice bob; do
  openssl req -new -newkey rsa:2048 -nodes -keyout "$DIR/$NAME.key" \
    -out "$DIR/$NAME.csr" -subj "/CN=$NAME"
  printf 'basicConstraints=critical,CA:FALSE\nkeyUsage=critical,digitalSignature\nsubjectAltName=DNS:%s\n' "$NAME" > "$DIR/$NAME.ext"
  openssl x509 -req -in "$DIR/$NAME.csr" -CA "$DIR/ca.crt" -CAkey "$DIR/ca.key" \
    -CAcreateserial -out "$DIR/$NAME.crt" -days 30 -sha256 -extfile "$DIR/$NAME.ext"
done
openssl verify -CAfile "$DIR/ca.crt" "$DIR/alice.crt" "$DIR/bob.crt"
echo "PKI generada. No compartir archivos .key ni subirlos a Git."
