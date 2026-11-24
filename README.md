# ChatRatchet — Mensajería instantánea E2EE

**ELC107 · Criptografía y Seguridad · Proyecto 2 · UAGRM / FICCT**

Prototipo académico de chat en C++17: dos clientes TCP, un servidor de retransmisión que no conoce las claves de sesión, cifrado autenticado AES-256-GCM y un Double Ratchet simplificado. Interfaz de consola, sin base de datos ni dependencia de servicios externos. No es una implementación interoperable con Signal ni un producto de seguridad de producción.

## Instalación rápida

**Windows 10/11:** instalar [MSYS2](https://www.msys2.org/), abrir **MSYS2 UCRT64** y ejecutar:

```bash
pacman -Syu
# Si solicita cerrar la terminal, abrir UCRT64 nuevamente y repetir pacman -Syu.
pacman -S --needed mingw-w64-ucrt-x86_64-gcc mingw-w64-ucrt-x86_64-cmake mingw-w64-ucrt-x86_64-ninja mingw-w64-ucrt-x86_64-boost mingw-w64-ucrt-x86_64-openssl mingw-w64-ucrt-x86_64-python git
cd /c/ruta/a/ChatRatchet
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build build
ctest --test-dir build --output-on-failure
```

**Ubuntu/Debian:**

```bash
sudo apt update
sudo apt install build-essential cmake ninja-build libboost-dev libssl-dev openssl python3 git
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build build
ctest --test-dir build --output-on-failure
```

Requiere OpenSSL 3.0+, Boost.Multiprecision (solo aritmética de enteros grandes) y C++17. Python y Bash son auxiliares para pruebas y certificados, no para el chat. No instalar paquetes con `pip`.

## Ejecutar

Abrir tres terminales en la carpeta del proyecto (UCRT64 en Windows). En Windows puede añadir `.exe` a los nombres.

```bash
# Terminal 1
./build/servidor 5050
# Terminal 2
./build/cliente 127.0.0.1 5050
# Terminal 3
./build/cliente 127.0.0.1 5050
```

Intercambiar las huellas **MI HUELLA** por un canal confiable. Cada cliente introduce la huella completa del otro, no la suya. Esperar `CHAT LISTO` en ambos, escribir mensajes, usar `/salir` para finalizar. Reiniciar servidor para otra sesión.

Para mostrar PKI, certificados X.509, ataques controlados y red local, consultar **[MANUAL_DESPLIEGUE.md](MANUAL_DESPLIEGUE.md)**.

## Organización del repositorio

| Ruta | Función |
|---|---|
| `src/crypto.*` | SHA-256, HMAC, HKDF, Miller-Rabin, exponenciación, DH, Schnorr, AES-GCM |
| `src/ratchet.*` | Handshake firmado, estado de sesión, cadenas simétricas y DH ratchet |
| `src/pki.*` | Autenticación X.509 opcional y firma RSA del transcript |
| `src/net.*` | TCP, sockets Windows/Linux y tramas con límite |
| `src/server.cpp` | Relay de dos clientes, trazas cifradas, modo de manipulación de laboratorio |
| `src/client.cpp` | Consola, autenticación, envío y recepción concurrentes |
| `tests/` | Vectores, pruebas de protocolo, integración TCP, PKI y ataque controlado |
| `scripts/generar_pki.sh` | CA y certificados de laboratorio locales |
| `docs/BASE_TECNICA.md` | Diagramas, matemáticas, trazabilidad, referencias para el informe |
| `docs/RESULTADOS_PRUEBAS.txt` | Salida real de CTest; tiempos y evidencias reproducibles |
| `docs/GUIA_GIT.md` | Publicación y commits reales de los integrantes |

## Restricción de bibliotecas

La lógica principal SHA-256, HMAC, HKDF, Miller-Rabin, DH, firma Schnorr, firma RSA del transcript y ratchet está escrita en C++. Boost proporciona operadores de enteros grandes; no se usa `powm`. OpenSSL se usa para AES-GCM, CSPRNG, limpieza de buffers, procesamiento/verificación de certificados X.509 y extracción de parámetros RSA. El script OpenSSL genera la CA y sus certificados; no implementa el ratchet ni los hashes principales. Si la docente exige también AES o toda la emisión X.509 desde cero, esta versión no satisface esa interpretación más estricta.

## Seguridad y límites

La autenticación por huellas requiere verificación externa real; la alternativa PKI exige una CA confiable y el nombre SAN esperado. Se renueva la clave de mensaje en cada envío; se renuevan claves DH al recibir una nueva pública remota. No se conserva historial ni claves saltadas. TCP ordenado, dos usuarios conectados simultáneamente, sin entrega offline, sin revocación ni protección completa de memoria. El código de aritmética propio no es de tiempo constante; no usar para conversaciones reales. El servidor observa IP, tamaño, tiempo y claves públicas, pero no recibe el secreto DH ni el contenido en claro de mensajes honestos. No se garantiza disponibilidad ante un servidor malicioso.

## Estado de la entrega

El proyecto se compiló y probó en Linux con GCC 14.2.0, OpenSSL 3.5.7 y Boost 1.83. Windows cuenta con una ruta de compilación prevista mediante Winsock/UCRT64, pero no se ejecutó en Windows en esta entrega. No hay binarios Windows, repositorio remoto ni commits atribuibles a los estudiantes todavía. Seguir `docs/GUIA_GIT.md` y probar localmente antes de presentar.
