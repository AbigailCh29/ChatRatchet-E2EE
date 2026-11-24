# Manual de despliegue y usuario — ChatRatchet

**Asignatura:** ELC107 Criptografía y Seguridad | **Versión:** 1.0 académica

## 1. Qué se instala

Un servidor TCP intermediario y dos clientes de consola C++17. El servidor no requiere certificados, no descifra mensajes y no guarda conversaciones. Cada cliente mantiene sus claves y estado ratchet durante la sesión. Se recomienda Windows 10/11 de 64 bits con MSYS2 UCRT64 o Ubuntu/Debian con OpenSSL 3. Se necesita conexión a Internet solo para instalar dependencias y publicar Git.

## 2. Windows — instalación desde cero

1. Extraer el ZIP en una carpeta corta, por ejemplo `C:\Proyectos\ChatRatchet`. Debe verse `CMakeLists.txt` y `src` directamente dentro de esa carpeta.
2. Instalar MSYS2 desde https://www.msys2.org/ (ruta recomendada `C:\msys64`). Abrir **MSYS2 UCRT64**, no MSYS ni MINGW64.
3. Actualizar paquetes:

```bash
pacman -Syu
```

Si solicita cerrar la terminal, hacerlo, volver a abrir UCRT64 y repetir el comando. Luego instalar:

```bash
pacman -S --needed mingw-w64-ucrt-x86_64-gcc mingw-w64-ucrt-x86_64-cmake mingw-w64-ucrt-x86_64-ninja mingw-w64-ucrt-x86_64-boost mingw-w64-ucrt-x86_64-openssl mingw-w64-ucrt-x86_64-python git
```

4. Comprobar herramientas:

```bash
g++ --version
cmake --version
openssl version
python --version
git --version
```

5. Ir a la carpeta y compilar:

```bash
cd /c/Proyectos/ChatRatchet
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build build
```

Cambiar la ruta según donde se extrajo. Los ejecutables deberían quedar como `build/servidor.exe`, `build/cliente.exe` y `build/pruebas.exe`. Mantener abierta la terminal UCRT64 para que Windows encuentre las DLL de OpenSSL y GCC.

### VS Code (opcional)

Instalar Visual Studio Code y la extensión oficial C/C++ de Microsoft. Abrir la carpeta raíz (Archivo > Abrir carpeta). Se pueden editar los fuentes en VS Code y ejecutar los comandos en terminales UCRT64 externas. No utilizar el botón Run Code sobre un único archivo: el proyecto necesita compilar varios módulos y enlazar OpenSSL/Winsock. Si el comando `code .` funciona desde UCRT64, puede abrir la carpeta directamente.

## 3. Linux — instalación alternativa

En Ubuntu 22.04/24.04 o Debian con OpenSSL 3 y Boost:

```bash
sudo apt update
sudo apt install build-essential cmake ninja-build libboost-dev libssl-dev openssl python3 git
cd ~/Proyectos/ChatRatchet
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build build
```

En adelante, los comandos son iguales en UCRT64 y Linux. Windows acepta también `./build/cliente.exe` en lugar de `./build/cliente`.

## 4. Ejecutar chat con huellas (tres terminales)

Abrir tres terminales en la carpeta del proyecto. En la primera:

```bash
./build/servidor 5050
```

Debe aparecer `SERVIDOR LISTO (esperando 2 clientes)`. En la segunda:

```bash
./build/cliente 127.0.0.1 5050
```

En la tercera, ejecutar exactamente el mismo comando. El primer cliente será A, el segundo B.

Cada cliente muestra su huella SHA-256 de 64 caracteres y la huella recibida. Comparar **MI HUELLA** de A con **HUELLA REMOTA** de B y viceversa. Hacer la comparación cara a cara o por un canal externo autenticado. A escribe la huella de B y B la de A. No copiar ciegamente la huella que el servidor retransmite. Si no coincide, cerrar la sesión: puede tratarse de un intermediario.

Cuando ambos indiquen `CHAT LISTO`, enviar `Hola, este es un mensaje privado` desde A. Verificar que B muestre `[RECIBIDO]` y la terminal del servidor muestre una trama `CIFRADO` con bytes hexadecimales, no el texto original. Enviar otro mensaje de A y luego responder desde B. Las trazas `DH local=` y `[RATCHET local]` muestran identificadores públicos abreviados (no son claves privadas).

Para salir, escribir `/salir` en cualquiera de los clientes. El servidor finaliza la sesión y el otro cliente indica que se presione Enter. Para iniciar otra conversación, reiniciar los tres procesos. Las huellas del modo manual cambian por sesión.

## 5. Certificados X.509 (demostración recomendada)

Ejecutar una sola vez desde la carpeta raíz:

```bash
bash scripts/generar_pki.sh
```

Se crea `pki_demo/` con CA local, certificados y llaves RSA de Alice y Bob. Caducan en 30 días; no se incluyen llaves privadas en la entrega. No distribuir `ca.key` ni las llaves privadas de usuarios. En dos equipos, compartir `ca.crt` por un canal seguro y entregar solo el certificado y la llave de cada persona. Esta CA es únicamente de laboratorio.

Servidor:

```bash
./build/servidor 5050
```

Cliente Alice:

```bash
./build/cliente 127.0.0.1 5050 --pki pki_demo/ca.crt pki_demo/alice.crt pki_demo/alice.key bob
```

Cliente Bob:

```bash
./build/cliente 127.0.0.1 5050 --pki pki_demo/ca.crt pki_demo/bob.crt pki_demo/bob.key alice
```

Ambos deben mostrar `PKI X509: VALIDA` y `CHAT LISTO`. El último argumento es el nombre SAN exacto esperado del otro usuario. Si el último argumento de Alice es `intruso` en lugar de `bob`, se rechaza la conexión aunque el certificado de Bob tenga firma válida de la CA. La firma RSA del transcript vincula el certificado y la clave DH efímera; Schnorr valida cada HELLO. No mezclar un cliente en modo PKI con uno manual.

El parámetro `--demo-auto-trust` existe solo para experimentos sin autenticación de identidad; no usar en una defensa de seguridad ni en una red real.

## 6. Ejecutar en dos computadoras de una LAN

1. Ambas deben estar en la misma red de laboratorio. Compilar en cada una.
2. En la computadora servidor, consultar `ipconfig` (Windows) o `ip -4 addr` (Linux). Elegir la IPv4 de la red privada, por ejemplo `192.168.1.20` (ejemplo, no IP fija).
3. Abrir el servidor así:

```bash
./build/servidor 5050 0.0.0.0
```

4. Autorizar el puerto TCP 5050 únicamente en red privada desde el firewall del equipo servidor, si es necesario. No desactivar el firewall ni exponer a Internet.
5. Ambos clientes ejecutan el comando con la IP real del servidor en lugar de 127.0.0.1. Se puede usar un cliente en el equipo servidor y el otro en otra PC. Verificar identidad por huellas o PKI como antes.

## 7. Pruebas de verificación

```bash
ctest --test-dir build --output-on-failure
./build/pruebas
ctest --test-dir build -V
```

CTest debe listar `criptografia`, `integracion`, `manipulacion_tcp` y `pki_x509` si Python, Bash y openssl CLI están disponibles. Las pruebas generan certificados temporales y no requieren configurar una red externa. El último comando incluye trazas y tiempos. Para guardar sus propios resultados:

```bash
ctest --test-dir build -V | tee mis_resultados.txt
```

Prueba manual de modificación (solo laboratorio propio): iniciar servidor en modo especial:

```bash
./build/servidor 5050 127.0.0.1 --demo-tamper
```

Conectar ambos clientes de forma normal, confirmar huellas, enviar el primer mensaje. El relay modifica un bit de la etiqueta GCM. Debe mostrar `[DEMO] Tag manipulado`; el receptor muestra `[RECHAZADO] AES-GCM: etiqueta incorrecta` y no presenta el contenido. La conexión termina. Reiniciar con servidor normal para volver al chat.

Para probar replay, ejecutar `./build/pruebas` y observar `replay rechazado` y `replay de epoca antigua`. No se guarda la clave de mensaje anterior, y los paquetes con contador inesperado son rechazados.

## 8. Solución de problemas

| Mensaje | Qué comprobar |
|---|---|
| `g++: command not found` | Abrir UCRT64 y completar la instalación de paquetes. |
| `Could NOT find OpenSSL/Boost` | Instalar dependencias de UCRT64, no las de otra arquitectura; borrar solo carpeta `build` y recompilar. |
| Falta DLL en Windows | Ejecutar en UCRT64, no en CMD sin PATH de dependencias. |
| `no se pudo escuchar` | Cerrar otro servidor o elegir puerto 5051 en los tres procesos. |
| `no se pudo conectar` | Iniciar servidor primero, verificar IP y puerto. Para LAN, revisar firewall. |
| Espera al otro cliente | El chat requiere dos conexiones. Abrir segunda instancia de cliente. |
| `identidad no confirmada` | Verificar la huella remota por un canal confiable; reiniciar los tres procesos. |
| Certificado no confiable/vencido | Usar CA correcta, comprobar fecha y renovar certificados de laboratorio. |
| PKI espera indefinidamente | Ambos clientes deben usar el mismo modo. Cerrar procesos y reiniciar. |
| `etiqueta incorrecta` | Mensaje alterado o sesión inconsistente: se cierra por seguridad. |
| Solo aparecen 1–3 pruebas | Comprobar Python, Bash y openssl CLI, volver a ejecutar CMake. |

## 9. Preparación de defensa

Mostrar en vivo: instalación/compilación, clientes autenticados, mensajes en ambos sentidos, ciphertext en servidor, dos mensajes seguidos y una respuesta que activa DH ratchet, rechazo de tag alterado, certificado incorrecto y pruebas unitarias. Tomar capturas propias; los registros incluidos son resultados reales de la ejecución de referencia en Linux, no capturas de Windows. No mostrar llaves privadas ni secretos de la sesión.

## 10. Repositorio

Consultar `docs/GUIA_GIT.md`. Subir código y documentación, nunca carpetas de compilación o claves privadas. Compartir con docente la URL real y verificar permisos. El proyecto no contiene el informe académico completo ni un video: esos elementos quedan a cargo de los integrantes.
