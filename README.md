# ChatRatchet — RAD Studio 11.3 Alexandria / C++Builder

**UAGRM · FICCT · ELC107 Criptografía y Seguridad · Proyecto 2**

Chat de dos participantes con cifrado extremo a extremo, AES-256-GCM y Double Ratchet simplificado. Esta edición incorpora dos aplicaciones gráficas Windows VCL, cliente y servidor, con formularios editables en el diseñador de C++Builder. Es un prototipo académico, no una implementación de Signal ni un producto auditado.

## Instalación rápida (Windows 10/11 de 64 bits)

1. Instalar RAD Studio 11.3 con C++Builder, Windows 64-bit y VCL. Instalar [MSYS2](https://www.msys2.org/) y abrir **UCRT64**.
2. Ejecutar `pacman -Syu`, reiniciar UCRT64 si se solicita y repetir. Instalar herramientas:

```bash
pacman -S --needed mingw-w64-ucrt-x86_64-gcc mingw-w64-ucrt-x86_64-cmake mingw-w64-ucrt-x86_64-ninja mingw-w64-ucrt-x86_64-boost mingw-w64-ucrt-x86_64-openssl mingw-w64-ucrt-x86_64-python git
```

3. Extraer el ZIP a una carpeta sencilla (p. ej. `C:\ChatRatchet_RADStudio`). En UCRT64:

```bash
cd /c/ChatRatchet_RADStudio
bash scripts/preparar_motor.sh
```

4. En RAD Studio abrir `vcl/ChatRatchet.groupproj`, seleccionar Windows 64-bit / Debug y construir ambos proyectos. Si el IDE no abre el grupo, abrir los dos `.cbproj` individualmente. También existe `scripts/compilar_vcl.cmd` (desde RAD Studio Command Prompt).
5. Ejecutar el EXE de `vcl/Servidor/Win64/Debug`, presionar Iniciar. Ejecutar dos instancias del EXE de `vcl/Cliente/Win64/Debug`, presionar Conectar, comparar y confirmar las huellas cruzadas por un canal de confianza. Enviar mensajes en ambas direcciones.

Leer **[MANUAL_DESPLIEGUE.md](MANUAL_DESPLIEGUE.md)** para detalles, PKI y pruebas.

## Arquitectura y decisión de compilación

- `vcl/Cliente/`: ventana cliente nativa VCL, formulario `.dfm`, C++Builder `.cbproj`.
- `vcl/Servidor/`: ventana servidor nativa VCL, registro y modo de alteración controlada.
- `vcl/Comun/Motor.hpp`: interfaz local mediante Win32 CreateProcess y tuberías stdin/stdout; sin shell, ventanas de consola ocultas.
- `src/`: motor C++17 original (red TCP, criptografía, ratchet y PKI).
- `runtime/`: ejecutables y DLL generados localmente por el script; no se distribuyen binarios.
- `tests/`: pruebas del motor y comprobación estática de formularios.
- `docs/`: anexo técnico, guía Git, pruebas y manual del motor de consola.

El motor conserva GCC/MinGW UCRT64, CMake, Boost (aritmética multiprecisión) y OpenSSL 3 (AES-GCM, CSPRNG, borrado, lectura/verificación X.509); las ventanas VCL se compilan con BCC64. La separación de procesos evita intentar enlazar directamente bibliotecas C++ de compiladores con ABI diferente. **No es una compilación íntegra de todo el código con BCC64 ni un proyecto VCL autónomo sin motor.** Se necesita MSYS2 una vez para compilar el motor (o cada vez que se cambie `src/`). La lógica SHA-256, HMAC, HKDF, DH, Miller-Rabin, Schnorr, prueba RSA y Ratchet permanece en el código fuente C++.

## Seguridad y pruebas

- Cada extremo comprueba la identidad (huella cruzada o certificado CA/SAN) antes de habilitar el chat. La interfaz no ofrece auto-confianza de prueba.
- El relay ve tramas cifradas y metadatos, no claves privadas de sesión ni texto plano. El texto visible en la interfaz reside en la memoria local del equipo.
- Cada mensaje tiene clave derivada nueva; DH renueva secretos durante la sesión. La variante es simplificada y no admite mensajes desordenados/offline ni grupos.
- El servidor permite alterar un tag AES-GCM una sola vez para comprobar el rechazo sin descifrado visible.
- Repetición, manipulación, DH inválido y firmas incorrectas se prueban en el motor.

```bash
python tests/validar_vcl.py
ctest --test-dir build-ucrt --output-on-failure
```

**Estado comprobado:** el motor se recompiló y las 4 suites pasaron en Linux. La estructura XML y eventos DFM se verificaron estáticamente. No se ejecutó RAD Studio ni Windows en el entorno de generación; por ello la compilación/ejecución VCL y el script Windows requieren validación local. No inventar capturas ni resultados. Ver `docs/RESULTADOS_RADSTUDIO.txt` y `docs/PRUEBAS_VCL.md`.

## Entrega y Git

El ZIP incluye fuente y documentación, repositorio local y guía de publicación. GitHub/GitLab remoto y commits reales de los dos integrantes están pendientes; ver `docs/GUIA_GIT.md`. El informe APA y video no se incluyen (se proporciona anexo técnico). La configuración de prueba usa claves efímeras y certificados demo; nunca subir archivos privados.
