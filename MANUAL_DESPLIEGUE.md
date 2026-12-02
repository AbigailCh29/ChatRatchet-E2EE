# Manual de despliegue y usuario — ChatRatchet RAD Studio 11.3

**ELC107 · Proyecto 2 · UAGRM / FICCT**  
Edición VCL, Windows de 64 bits. Prototipo académico.

## 1. Requisitos previos

- Windows 10/11 x64, RAD Studio 11.3 Alexandria con C++Builder, VCL y plataforma Windows 64-bit (BCC64). Comprobar en Tools > Manage Platforms que C++ y Win64 estén instalados. No se requiere Delphi como lenguaje del proyecto.
- MSYS2 UCRT64 para compilar el motor C++17, CMake, Ninja, Boost y OpenSSL 3. Ambas interfaces son C++ VCL nativo; el núcleo separado sigue siendo C++ GCC/MinGW.
- Para pruebas: Python 3, Git, Bash y CLI OpenSSL. Red TCP local (puerto 5050 por defecto). No se necesita Internet para conversar después de instalar dependencias.
- Usar una ruta sin caracteres especiales ni tildes para este laboratorio, especialmente los certificados: el motor recibe rutas a través de argumentos estrechos `char**`. No usar secretos reales.

## 2. Instalar y compilar el motor

1. Descomprimir el ZIP en `C:\ChatRatchet_RADStudio` (ajustar la ruta si se utiliza otra). No abrirlo dentro del ZIP.
2. Instalar MSYS2 desde https://www.msys2.org/. Abrir **MSYS2 UCRT64** (no MSYS ni MINGW64).
3. Actualizar paquetes:

```bash
pacman -Syu
```

Si pide cerrar la ventana, abrir UCRT64 de nuevo y repetir. Instalar:

```bash
pacman -S --needed mingw-w64-ucrt-x86_64-gcc mingw-w64-ucrt-x86_64-cmake mingw-w64-ucrt-x86_64-ninja mingw-w64-ucrt-x86_64-boost mingw-w64-ucrt-x86_64-openssl mingw-w64-ucrt-x86_64-python git
```

4. Ejecutar desde UCRT64:

```bash
cd /c/ChatRatchet_RADStudio
bash scripts/preparar_motor.sh
```

El script compila `cliente.exe`, `servidor.exe`, `pruebas.exe`, ejecuta CTest y copia los dos motores y DLL a `runtime/`. Revisar el resultado de las pruebas. Si aparece un error, conservar la salida completa y resolverlo antes de ejecutar las ventanas. No copiar DLL de sitios desconocidos. Si Windows informa que falta una DLL, verificar dependencias con `ldd runtime/cliente.exe` desde UCRT64 y copiar las DLL requeridas desde `/ucrt64/bin` a `runtime/`.

## 3. Abrir y compilar las interfaces en RAD Studio 11.3

1. Abrir RAD Studio. File > Open Project (Ctrl+O) y seleccionar `vcl/ChatRatchet.groupproj`.
2. En Project Manager expandir Servidor y Cliente. Para cada uno seleccionar Target Platforms > Windows 64-bit, y configuración Debug. Si el grupo no se abre, usar `vcl/Servidor/Servidor.cbproj` y `vcl/Cliente/Cliente.cbproj` por separado. Los proyectos XML se suministran como configuración inicial, no como archivos exportados de una ejecución real del IDE.
3. En Project Manager abrir `UnitServidor.cpp` o `UnitCliente.cpp`; F12 alterna diseñador de formularios y código. Los `.dfm` contienen controles VCL reales, no imágenes. No renombrar controles sin actualizar código y eventos.
4. Ejecutar Project > Build (o clic derecho en cada proyecto > Build). Se espera encontrar los EXE de las ventanas en `vcl/Servidor/Win64/Debug/Servidor.exe` y `vcl/Cliente/Win64/Debug/Cliente.exe`; si el IDE usa otra salida, revisar Project > Options > C++ > Output / Final output directory o buscar los EXE bajo `vcl`.
5. Alternativa de compilación: abrir RAD Studio Command Prompt y ejecutar `scripts\compilar_vcl.cmd` desde la raíz. El script llama MSBuild para ambos proyectos, Win64 / Debug.
6. Si hay incompatibilidad del formato de proyecto, conservar la fuente: crear en RAD Studio dos proyectos nuevos **C++Builder > VCL Forms Application**, guardarlos en `vcl/Servidor` y `vcl/Cliente` (en una copia de trabajo), retirar la Unit1 inicial, agregar mediante Project > Add to Project las unidades existentes `UnitServidor.cpp` / `UnitCliente.cpp` con sus `.h` y `.dfm`; usar el archivo principal `Servidor.cpp` / `Cliente.cpp` correspondiente, con `USEFORM` y `Application->CreateForm`, y guardar el `.cbproj` generado. Comprobar Win64 y que el formulario principal sea FormServidor o FormCliente. Mantener el directorio `vcl/Comun` para los includes relativos.

En la laptop se abrió el grupo de proyectos en RAD Studio 11.3, se seleccionó Windows 64-bit y se ejecutaron ambas ventanas con F9. La versión publicada corrige el error de compilación en las funciones actualizar() de UnitServidor.cpp y UnitCliente.cpp mediante asignaciones individuales a cada propiedad Enabled.

## 4. Primera conversación — autenticación por huellas

1. Ejecutar **la ventana VCL Servidor** (no el motor de consola del mismo nombre). Debe detectar `runtime/servidor.exe`; si no, Examinar y elegirlo. IP de escucha `127.0.0.1`, puerto `5050`; dejar desmarcada la demo de manipulación. Pulsar Iniciar. El registro debe indicar `SERVIDOR LISTO`.
2. Abrir dos instancias de **la ventana VCL Cliente** (desde el Explorador, no hace falta abrir el IDE dos veces). Examinar `runtime/cliente.exe` si no se encuentra automáticamente. IP `127.0.0.1`, puerto `5050`, PKI desmarcado. Pulsar Conectar en ambas.
3. Tras el intercambio se mostrarán las huellas SHA-256 local y remota y la validación de la firma. En A, comparar la huella remota con la huella propia de B; en B, comparar con la propia de A. En dos equipos, hacerlo mediante un canal independiente confiable. Solo si coinciden, copiar la huella propia del otro equipo al campo Huella verificada y pulsar Confirmar identidad, en ambos clientes.
4. Esperar `CHAT LISTO` / `E2EE autenticado`. Escribir `Hola, prueba A` y Enviar en A. Ver el texto en B, y responder desde B. La conversación aparece en cada cliente; en el servidor solo se registran tramas hexadecimales y metadatos. El panel de eventos muestra tamaño, validación y el identificador público de DH.
5. Enviar varios mensajes seguidos y alternar interlocutores para observar la cadena por mensaje y rotación DH. El botón Enviar queda temporalmente deshabilitado hasta que el motor confirma el envío local (no es confirmación de entrega remota). Máximo 4096 bytes UTF-8 por mensaje, una sola línea.
6. Pulsar Desconectar. El cierre de un cliente finaliza la sesión para ambos; volver a iniciar el servidor y conectar los dos clientes para otra sesión. La ventana no almacena conversaciones en disco. Los textos del historial quedan en memoria local hasta limpiar la vista o cerrar la aplicación; no garantiza borrado seguro total.

## 5. Dos computadoras (prueba opcional pendiente)

En una red privada controlada, consultar `ipconfig` en el equipo servidor. Configurar IP de escucha con la IPv4 LAN del equipo (o `0.0.0.0` solo dentro del laboratorio y con firewall restringido). Usar esa IPv4 en ambos clientes, puerto 5050. Autorizar el motor servidor en el firewall solo para la red privada y el puerto correspondiente. No desactivar el firewall ni abrir el puerto a Internet. Comprobar conexión con `Test-NetConnection IP_DEL_SERVIDOR -Port 5050` en PowerShell antes de iniciar la sesión (esta prueba abre una conexión TCP; reiniciar el servidor después, pues acepta dos clientes por sesión).

## 6. Autenticación por certificados X.509

Generar certificados de laboratorio en UCRT64, desde la raíz:

```bash
bash scripts/generar_pki.sh
```

Se crea `pki_demo/` con CA, certificados y claves RSA de `alice` y `bob`. No reutilizar claves demo fuera del laboratorio ni subirlas a Git. Distribuir a cada participante únicamente su propia clave privada, su certificado y el certificado CA confiable. Guardar `ca.key` de forma privada. Los certificados tienen vigencia corta.

En ambos clientes seleccionar **Autenticacion PKI X.509** antes de conectar. En A, elegir `ca.crt`, `alice.crt`, `alice.key`, nombre remoto `bob`. En B, elegir `ca.crt`, `bob.crt`, `bob.key`, nombre remoto `alice`. Conectar ambos. Debe aparecer `PKI X509: VALIDA` y `CHAT LISTO` sin confirmación manual. Una CA no confiable, SAN incorrecto o prueba de posesión alterada debe rechazar la sesión. La firma Schnorr del intercambio sigue comprobándose.

## 7. Pruebas para la defensa y el informe

### Pruebas automáticas del motor

```bash
ctest --test-dir build-ucrt --output-on-failure
python tests/validar_vcl.py
```

La segunda es solo una comprobación estática de archivos y eventos, no compila VCL. Para resultados detallados, `ctest --test-dir build-ucrt -V > mis_resultados.txt`. Ejecutar también `./build-ucrt/pruebas.exe` para ver vectores y tiempos. Los resultados obtenidos en Linux se guardan en `docs/RESULTADOS_RADSTUDIO.txt` y los anteriores en `docs/RESULTADOS_PRUEBAS.txt`.

### Prueba de manipulación controlada

Desconectar ambos clientes, detener el servidor, activar **DEMO: modificar etiqueta AES-GCM del primer mensaje** e iniciar. Conectar y autenticar ambos clientes. Enviar un mensaje desde A. El servidor muestra `[DEMO] Tag manipulado`; B debe mostrar `[RECHAZADO] AES-GCM: etiqueta incorrecta` y no presentar el mensaje recibido. Se cierra la sesión. Desactivar la demo para volver a usar el chat normal.

### Evidencias de interfaz

Seguir `docs/PRUEBAS_VCL.md`, registrar fecha, versión del compilador, resultado, capturas propias y problemas. En Windows se probó la conversación local con tres ventanas, la autenticación por huellas y certificados, el rechazo de una identidad incorrecta y el rechazo de un mensaje manipulado.

## 8. Solución de problemas

| Problema | Solución |
|---|---|
| Motor no encontrado | Ejecutar script UCRT64 y seleccionar el EXE dentro de `runtime`, no el EXE VCL. |
| Falta libcrypto o libstdc++ | Revisar `runtime` y ejecutar `ldd` desde UCRT64; copiar solo DLL oficiales de la instalación. |
| No aparece Windows 64-bit | Instalar/activar plataforma C++ Windows 64-bit en RAD Studio. |
| Error de `.cbproj` o de diseñador | Abrir proyecto individual, revisar rutas y aplicar el procedimiento de recreación en el apartado 3; guardar errores reales. |
| Puerto ocupado | Cerrar motores anteriores o cambiar a otro puerto igual en los tres programas. |
| Conexión pendiente | Iniciar servidor antes de los dos clientes; se requieren exactamente dos. |
| Enviar deshabilitado | Esperar CHAT LISTO, confirmar identidad en ambas ventanas o completar PKI. |
| Huella no coincide | No aceptar; verificar independientemente y reiniciar si es necesario. |
| La sesión termina | Revisar eventos del cliente y servidor. Cada sesión es de dos clientes; reiniciar servidor para otra. |

## 9. Repositorio y seguridad

Ver `docs/GUIA_GIT.md` para publicar y hacer contribuciones reales de los integrantes. No incluir binarios, datos sensibles ni llaves privadas. El proyecto es demostrativo; no es un sustituto de protocolos auditados. OpenSSL se usa como apoyo para AES-GCM, RNG, borrado y PKI; la lógica matemática principal está en `src`. El manual original de consola se conserva en `docs/MANUAL_MOTOR_CONSOLA.md` como alternativa de diagnóstico.

## Resultado de la verificación en Windows

Desde MSYS2 UCRT64, en la carpeta del proyecto, ejecutar:

```bash
CHATRATCHET_BASH="$(cygpath -m /usr/bin/bash.exe)" ctest --test-dir build-ucrt --output-on-failure

```

| Prueba | Resultado local | Tiempo |
|---|---|---|
| criptografia | Aprobada | 0,82 s |
| integracion | Aprobada | 0,25 s |
| manipulacion_tcp | Aprobada | 0,19 s |
| pki_x509 | Aprobada | 1,52 s |

CTest registró cuatro pruebas aprobadas en 2,91 segundos de tiempo total.
La variable CHATRATCHET_BASH indica a Python la ruta del Bash de MSYS2
para generar los certificados. Con el commit `1dc62f8`, la ejecución 4
de GitHub Actions completó los trabajos de Linux y Windows.
