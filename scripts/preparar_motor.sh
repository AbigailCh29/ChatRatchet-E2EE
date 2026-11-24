#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")/.."
if [[ "${MSYSTEM:-}" != UCRT64 ]]; then
  echo 'Abra MSYS2 UCRT64 (no MSYS ni MINGW64).' >&2; exit 1
fi
cmake -S . -B build-ucrt -G Ninja -DCMAKE_BUILD_TYPE=Release -DCMAKE_CXX_COMPILER=/ucrt64/bin/g++.exe
cmake --build build-ucrt
ctest --test-dir build-ucrt --output-on-failure
mkdir -p runtime
cp build-ucrt/cliente.exe build-ucrt/servidor.exe runtime/
for app in runtime/cliente.exe runtime/servidor.exe; do
  while IFS= read -r dep; do
    if [[ -f "$dep" ]]; then cp "$dep" runtime/; fi
  done < <(ldd "$app" | awk '{for(i=1;i<=NF;i++) if($i ~ /^\/ucrt64\/bin\/.*\.[dD][lL][lL]$/) print $i}' | sort -u)
done
for dep in /ucrt64/bin/libcrypto-3-x64.dll /ucrt64/bin/libstdc++-6.dll /ucrt64/bin/libgcc_s_seh-1.dll /ucrt64/bin/libwinpthread-1.dll; do
  if [[ -f "$dep" ]]; then cp "$dep" runtime/; fi
done
printf '\nMotor preparado en %s/runtime\n' "$PWD"
ls -1 runtime
