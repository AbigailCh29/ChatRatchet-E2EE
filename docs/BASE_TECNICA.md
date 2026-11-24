# Anexo técnico para el informe — ChatRatchet

Material de apoyo a los apartados exigidos por ELC107. No sustituye el informe APA: completar carátula con datos reales, resumen de 150–250 palabras en español e inglés, palabras clave, introducción, capturas propias, conclusiones y referencias del equipo. No declarar que el sistema fue probado en Windows hasta realizar esa prueba.

## 1. Problema y justificación (para introducción y marco teórico)

Un servidor de chat convencional puede leer mensajes si el cifrado termina en él. El prototipo mueve la criptografía a los extremos y trata al relay como no confiable. Elige DH sobre un campo primo para mostrar aritmética modular explícita, frente a RSA para intercambio o ECC (más eficiente en ancho de banda pero con aritmética distinta). Usa AES-256-GCM para confidencialidad e integridad simultáneas y HMAC-SHA-256 para las cadenas de claves. El ratchet simétrico renueva la clave de mensaje; el ratchet DH incorpora nuevos secretos tras el intercambio de claves públicas. Se inspira en la especificación Double Ratchet de Signal, pero no es interoperable ni reproduce todos sus componentes.

## 2. Arquitectura modular y flujo

```mermaid
flowchart LR
  A[Cliente A: VCL + motor] --> RA[Ratchet A / claves privadas]
  RA --> EA[AES-256-GCM]
  EA <-->|TCP: tramas públicas o cifradas| S[Servidor relay sin claves]
  S <-->|TCP: tramas públicas o cifradas| EB[AES-256-GCM]
  EB --> RB[Ratchet B / claves privadas]
  RB --> B[Cliente B: VCL + motor]
  CA[CA local / huella externa] -. autentica .-> RA
  CA -. autentica .-> RB
```

El flujo es bidireccional; los dos extremos contienen los mismos módulos. El servidor asigna roles A/B y retransmite bytes; se compila únicamente con `chatnet`, sin `chatcrypto` ni OpenSSL. No guarda mensajes ni obtiene claves privadas. Sí observa metadatos de red, longitud, claves públicas y certificados. TCP no sustituye autenticación criptográfica.

```mermaid
sequenceDiagram
 participant A as Cliente A
 participant S as Servidor relay
 participant B as Cliente B
 A->>S: conexión TCP
 B->>S: conexión TCP
 S->>A: rol 0
 S->>B: rol 1
 A->>S: HELLO A (públicas + Schnorr)
 S->>B: HELLO A
 B->>S: HELLO B
 S->>A: HELLO B
 Note over A,B: Verificar firmas + huellas externas o prueba RSA/X.509 de ambos HELLO
 Note over A,B: DH efímero + HKDF; raíz y cadenas separadas
 A->>S: DH pública nueva + contador + nonce + ciphertext + tag
 S->>B: trama intacta
 Note over B: Deriva cadena, verifica GCM, entrega texto, prepara nuevo DH
 B->>S: Respuesta cifrada con nueva pública DH
 S->>A: trama intacta
 Note over A: Ratchet DH y verificación
```

```mermaid
flowchart TD
  R[Recibir trama] --> F{Formato y contador válidos?}
  F -->|No| X[Rechazar y cerrar sesión]
  F -->|Sí| D{Nueva pública DH?}
  D -->|Sí| K[Validar DH y derivar raíz/cadena candidatas]
  D -->|No| C[Usar cadena receptora actual]
  K --> M[Derivar clave de mensaje HMAC]
  C --> M
  M --> G{Etiqueta GCM válida?}
  G -->|No| X
  G -->|Sí| U[Actualizar estado; si DH nuevo, generar nueva pareja propia]
  U --> P[Mostrar texto y borrar buffers]
```

## 3. Aritmética criptográfica

### Diffie-Hellman

Se utiliza grupo MODP 14 (RFC 3526, 2048 bits), primo seguro `p = 2q+1`, `g=2`, aritmética módulo p. Para cada pareja efímera se toma un exponente privado aleatorio de 256 bits de rango (excluye 0 y 1) y se calcula `Y = g^x mod p`. El receptor valida `2 ≤ Y ≤ p−2` y `Y^q mod p = 1`. Si Alice elige a y Bob b:

- A = g^a mod p; B = g^b mod p.
- Z_A = B^a mod p = g^(ab) mod p = A^b mod p = Z_B.
- Se codifican las públicas y Z en 256 bytes big-endian. Z nunca cruza el relay.

Ejemplo pequeño solo matemático: p=23, q=11, g=2, a=6, b=7; A=18, B=13, Z=6. No usar ese grupo para seguridad. En el programa el módulo es fijo, no generado en cada sesión; Miller-Rabin valida p y q en pruebas (16 rondas aleatorias cada uno). El valor de p es un parámetro público estandarizado, no un secreto.

Miller-Rabin descompone n−1 = 2^s d con d impar. Por ronda se elige base aleatoria a en [2,n−2], se calcula x=a^d mod n y se acepta si x es 1 o n−1 o si un cuadrado sucesivo llega a n−1; si no, n es compuesto. Para candidato impar compuesto el límite teórico de falso probable primo por 16 rondas independientes es 4^−16. No es una prueba determinista de primalidad.

### Firma Schnorr del HELLO

Con identidad privada x, pública Y=g^x mod p y nonce secreto k aleatorio en [1,q−1], se calcula R=g^k mod p, e=SHA256(dominio || Y || R || HELLO_sin_firma) mod q, s=(k+e·x) mod q. Verificar g^s mod p = R·Y^e mod p. HELLO incluye tipo, rol, identidad pública y DH efímera pública. La firma sola prueba posesión de la clave presentada, no identidad civil: se requiere confirmar huella SHA256(Y) por canal independiente o usar PKI.

### PKI y firma RSA del transcript

Una CA de laboratorio firma certificados X.509 RSA de 2048 bits con SAN `alice` o `bob`. El cliente valida cadena, vigencia, nombre exacto y que no sea certificado de CA. El certificado se vincula a ambas claves efímeras mediante prueba de posesión: se firma el transcript de los dos HELLO ordenados propio/remoto. Se codifica EMSA-PKCS1-v1_5 (RFC 8017) con SHA-256, prefijo DigestInfo y padding; firma = EM^d mod n, verificación = firma^e mod n y comparación con EM esperado. El receptor usa orden remoto/propio para comprobar. Los exponentes y módulo se leen del PEM mediante OpenSSL; la exponenciación, SHA y codificación de la firma del transcript son propios. OpenSSL CLI genera y firma los certificados; OpenSSL X509 valida su cadena. No se implementa la infraestructura CA completa desde cero ni se consultan CRL/OCSP.

### SHA-256, HMAC y HKDF

SHA-256 procesa bloques de 512 bits, agrega un bit 1, ceros y longitud de 64 bits, expande 16 palabras a 64, ejecuta 64 rondas sobre 8 palabras de 32 bits con sumas módulo 2^32, funciones Ch/Maj y rotaciones. Devuelve 256 bits. HMAC normaliza K al tamaño de bloque de 64 bytes y calcula:

`HMAC(K,m) = SHA256((K0 XOR opad) || SHA256((K0 XOR ipad) || m))`

`ipad=0x36` repetido; `opad=0x5c` repetido. HKDF-Extract: `PRK=HMAC(salt,IKM)`. HKDF-Expand: `T_i=HMAC(PRK,T_(i−1)||info||i)` con T_0 vacío, concatenación truncada a L. Se emplean etiquetas distintas para inicialización, raíz, mensaje y cadena siguiente.

### Double Ratchet simplificado

1. ID de sesión = SHA256(HELLO_A || HELLO_B). Inicialmente `HKDF(ID,Z,"ChatRatchet-init-v1",96)` produce raíz RK y dos cadenas de 32 bytes (A→B y B→A). A prepara inmediatamente una nueva pareja DH y actualiza la raíz y su cadena de envío.
2. Para cada mensaje i: `MK_i=HMAC(CK_i,0x01)` y `CK_(i+1)=HMAC(CK_i,0x02)`. Se usa MK una vez; se limpia el buffer MK y se reemplaza CK. Un contador de 32 bits aumenta por cadena.
3. Cuando aparece una nueva pública DH remota: `Z=DH(priv_local,pub_remota)` y `RK'||CKr=HKDF(RK,Z,"ChatRatchet-root-v1",64)`. Se verifica GCM con la candidata antes de actualizar estado. Se genera nueva pareja DH propia y se obtiene otra actualización `RK''||CKs=HKDF(RK',Z_nuevo,...,64)`. Se reinicia contador de envío. Sin respuesta del interlocutor, solo avanza la cadena simétrica, no hay renovación DH por cada mensaje.
4. Este diseño conserva cadenas separadas y elimina claves pasadas de los buffers explícitos. La confidencialidad futura es una propiedad buscada bajo supuestos de secreto, primitivas correctas y borrado efectivo, no una garantía auditada. Una cadena actual comprometida permite predecir mensajes futuros de esa cadena hasta un nuevo DH no comprometido. Las claves omitidas no se conservan; mensajes desordenados se rechazan.

### AES-256-GCM

AES cifra bloques de 128 bits con clave de 256 bits. GCM usa CTR para cifrado y GHASH para autenticación. GHASH opera sobre GF(2^128) con polinomio x^128+x^7+x^2+x+1. Para nonce de 96 bits, J0=nonce||0^31||1, H=AES_K(0^128); la etiqueta de 128 bits combina AES_K(J0) con GHASH_H de AAD y ciphertext (incluidas longitudes). En este programa se usa nonce CSPRNG de 12 bytes y clave de un solo mensaje, y se autentica el ID de sesión + encabezado. No se entrega texto hasta que `EVP_DecryptFinal_ex` valida la etiqueta.

## 4. Protocolo binario

TCP: 4 bytes de longitud big-endian, seguidos de 1–8192 bytes de carga. No confundir longitud de TCP con longitud de mensajes en caracteres UTF-8. El chat admite 1–4096 bytes de texto por envío.

| Tipo | Contenido |
|---|---|
| Rol | 1 byte (0=A, 1=B), solo al iniciar |
| HELLO | tipo 1 (1), rol (1), pública identidad (256), pública DH (256), R (256), s (256) = 1026 bytes |
| Chat | tipo 2 (1), DH pública (256), contador (4), nonce (12), ciphertext (L), etiqueta GCM (16) = 289+L bytes |
| PKI | tipo 3 (1), longitud DER (2), certificado DER, firma RSA del transcript (256–512 bytes) |

La cabecera de chat de 273 bytes y el ID de sesión son AAD. Un contador alterado o duplicado se rechaza; una clave DH no válida se rechaza; una etiqueta incorrecta impide entregar texto. La sesión se cierra en recepción si falla una validación. No se oculta longitud ni identidad pública.

## 5. Código relevante para explicar (extractos / ubicaciones)

`src/crypto.cpp`, función `modexp`: algoritmo square-and-multiply, ejecuta multiplicaciones modulares sin utilizar `boost::powm` ni una función DH externa. `sha256` incluye las 64 constantes y las rondas. `hmac` aplica pads y `hkdf` concatena los bloques de expansión. `sign`, `verify` implementan la ecuación Schnorr.

`src/ratchet.cpp`, en `encrypt`:

```cpp
Bytes mk=hmac(send_,Bytes{1}),next=hmac(send_,Bytes{2}),nonce=random_bytes(12);
Bytes header=concat({Bytes{2},encode(local_.pub),counter(ns_),nonce});
// ... seal(mk, nonce, concat({session_,header}), p) ...
wipe(mk); replace(send_,std::move(next)); ++ns_;
```

`decrypt`: obtiene pública y contador, prepara cadena candidata, autentica `open_gcm`, solo entonces reemplaza las cadenas y raíz. `src/pki.cpp`: codifica DigestInfo y calcula firma y verificación RSA modular. `src/server.cpp`: relay de bytes, sin lógica de descifrado. Copiar al informe solo fragmentos esenciales, explicar los pasos y no llenar páginas con código de consola.

## 6. Casos de prueba y resultados experimentales

Consultar `RESULTADOS_PRUEBAS.txt` para la salida auténtica completa. Entorno de referencia: Linux x86_64, CPU AMD EPYC 9V74 (entorno virtualizado), GCC 14.2.0, CMake 3.31.6, OpenSSL 3.5.7, Boost 1.83, Release; una ejecución. No extrapolar estos tiempos a otros equipos ni presentarlos como medidas propias del equipo de estudiantes.

| Caso | Resultado observado |
|---|---|
| SHA-256, HMAC RFC 4231, HKDF RFC 5869, vector GCM | Valores esperados coinciden |
| Miller-Rabin p y q; ejemplo exponenciación | Correcto en pruebas |
| DH de ambos lados / públicas 1 y p−1 | Secreto igual; públicas inválidas rechazadas |
| Firma Schnorr y HELLO modificados | Alteración rechazada |
| Mensajes iguales / contadores / replay | Cifrados distintos; replay y desorden rechazados |
| GCM tag o nonce alterados | Rechazados; estado unitario intacto |
| DH nuevo y mensajes en ambas direcciones | Correcto; ID público cambia al rotar |
| Integración TCP (huellas) | Dos clientes intercambian mensajes; log relay en hexadecimal |
| Modificación sobre TCP | Receptor rechaza tag y no imprime texto |
| PKI X.509 | Certificados correctos aceptados; SAN incorrecto rechazado |

Los tiempos concretos están en el registro. Para comparar en el informe, ejecutar `ctest --test-dir build -V` en el equipo de la defensa al menos 5 veces, medir mediana y dispersión. Las pruebas unitarias cronometran Miller-Rabin (32 rondas totales), inicialización de los dos estados, 100 mensajes de 1024 bytes cifrados/descifrados en una cadena y 10 mensajes alternados con DH. El benchmark no mide latencia TCP. La sobrecarga del formato por mensaje es de 289 bytes más 4 de longitud TCP de aplicación (no incluye cabeceras IP/TCP). La exponenciación usa O(log e) multiplicaciones modulares de enteros grandes, SHA/HMAC/GCM procesan datos en tiempo lineal con la longitud del mensaje; los cambios DH son más costosos que el ratchet simétrico. La complejidad en bits depende del algoritmo de multiplicación de Boost.

## 7. Límites, conclusiones y recomendaciones

- Alcance: dos usuarios, conexión activa, TCP ordenado, sin persistencia, reenvío offline, grupos, interfaz gráfica ni recuperación de claves perdidas.
- Zero-Trust: no confiar en el relay, validar claves/firmas, certificados o huellas, longitud, contador, tag. No es una arquitectura Zero Trust empresarial completa.
- Memoria: se limpian buffers explícitos de claves y texto con `OPENSSL_cleanse`; `cpp_int`, copias temporales, pila, memoria del proceso y consola pueden conservar datos. No hay `mlock` ni garantía de borrado. Las operaciones modulares propias no son constant-time ni tienen blinding; esto expone canales laterales. La emisión de certificados usa OpenSSL, el archivo privado RSA de laboratorio no está cifrado.
- Un atacante que controle un extremo, la CA, o el canal externo de huellas puede comprometer la seguridad. No hay revocación, key confirmation explícita antes del primer mensaje GCM ni prevención de denegación de servicio; no hay protección de metadatos. Un servidor puede cortar, retrasar o descartar tramas. El modo `--demo-auto-trust` carece de autenticación de identidad.
- Mejoras: biblioteca criptográfica auditada para producción, X25519/Ed25519, AEAD estándar, borrado robusto, confirmación mutua, claves saltadas acotadas, CA con revocación y almacenamiento de claves seguro, pruebas formales, fuzzing y auditoría. No usar este prototipo para datos sensibles.

## 8. Referencias (formato APA orientativo)

Cooper, D., Santesson, S., Farrell, S., Boeyen, S., Housley, R., & Polk, W. (2008). *Internet X.509 public key infrastructure certificate and certificate revocation list (CRL) profile* (RFC 5280). IETF. https://www.rfc-editor.org/rfc/rfc5280

Dworkin, M. (2007). *Recommendation for block cipher modes of operation: Galois/Counter Mode (GCM) and GMAC* (NIST SP 800-38D). NIST. https://doi.org/10.6028/NIST.SP.800-38D

Kivinen, T., & Kojo, M. (2003). *More modular exponential (MODP) Diffie-Hellman groups for Internet Key Exchange (IKE)* (RFC 3526). IETF. https://www.rfc-editor.org/rfc/rfc3526

Krawczyk, H., & Eronen, P. (2010). *HMAC-based extract-and-expand key derivation function (HKDF)* (RFC 5869). IETF. https://www.rfc-editor.org/rfc/rfc5869

National Institute of Standards and Technology. (2015). *Secure hash standard (SHS)* (FIPS PUB 180-4). https://doi.org/10.6028/NIST.FIPS.180-4

National Institute of Standards and Technology. (2023). *Advanced encryption standard (AES)* (FIPS PUB 197-upd1). https://doi.org/10.6028/NIST.FIPS.197-upd1

Schaad, J., & Housley, R. (2005). *Identifiers and test vectors for HMAC-SHA-224, HMAC-SHA-256, HMAC-SHA-384, and HMAC-SHA-512* (RFC 4231). IETF. https://www.rfc-editor.org/rfc/rfc4231

Moriarty, K., Kaliski, B., Jonsson, J., & Rusch, A. (2016). *PKCS #1: RSA cryptography specifications version 2.2* (RFC 8017). IETF. https://www.rfc-editor.org/rfc/rfc8017

Signal. (2025). *The Double Ratchet algorithm* (Rev. 4). https://signal.org/docs/specifications/doubleratchet/

Schnorr, C. P. (1991). Efficient signature generation by smart cards. *Journal of Cryptology, 4*, 161–174. https://doi.org/10.1007/BF00196725

OpenSSL Project. (s. f.). *OpenSSL documentation*. https://docs.openssl.org/

MSYS2. (s. f.). *Using CMake in MSYS2*. https://www.msys2.org/docs/cmake/


## Anexo de arquitectura VCL (RAD Studio 11.3)

La interfaz C++Builder controla el motor C++17 mediante tuberías locales Win32, con entrada de texto y lectura de eventos. Las claves privadas y el Ratchet residen en el proceso cliente; la interfaz contiene texto claro local, no añade un nuevo cifrado. El servidor VCL controla únicamente el relay. Los ejecutables se compilan por separado para no mezclar ABI de GCC y BCC64.

```mermaid
flowchart LR
  VA[Ventana VCL A] <-->|IPC local| A[Motor cliente A]
  A <-->|TCP cifrado| S[Motor servidor]
  S <-->|TCP cifrado| B[Motor cliente B]
  B <-->|IPC local| VB[Ventana VCL B]
  VS[Ventana VCL servidor] <-->|IPC local| S
```

Se volvieron a ejecutar las suites de núcleo en Linux; la compilación y pruebas VCL en Windows están pendientes. Ver RESULTADOS_RADSTUDIO.txt y PRUEBAS_VCL.md. No confundir verificación estática de los formularios con ejecución. La interfaz local no está diseñada para proteger contra malware con acceso al equipo, y el cierre forzado puede impedir la limpieza de memoria explícita.
