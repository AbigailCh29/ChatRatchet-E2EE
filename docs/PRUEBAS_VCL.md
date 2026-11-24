# Plan de aceptación Windows / RAD Studio 11.3

Pendiente de ejecución en un equipo con C++Builder. Completar con resultado real, fecha y captura. No son resultados obtenidos automáticamente.

| ID | Procedimiento | Resultado esperado |
|---|---|---|
| V01 | Abrir grupo y cada formulario en diseñador | Se ven los componentes y eventos; no faltan fuentes |
| V02 | Build Win64 Debug ambos proyectos | Compilación y enlace sin errores; dos EXE VCL |
| V03 | Iniciar servidor y dos clientes en localhost | Dos clientes conectados, huellas visibles, Enviar deshabilitado inicialmente |
| V04 | Confirmar una huella falsa y luego la verdadera | Se rechaza la falsa; con confirmación de ambos se habilita chat |
| V05 | A envía dos mensajes; B responde; A vuelve a enviar | Texto correcto, servidor registra ciphertext; cambios de DH según turnos |
| V06 | Enviar `¿Qué tal? ñ á` | Texto UTF-8 correcto en destino |
| V07 | Activar demo de manipulación y enviar | Tag inválido, rechazo, texto no aparece en receptor |
| V08 | Generar CA y usar alice/bob correctos | PKI válida y chat listo |
| V09 | Repetir con nombre remoto erróneo | Autenticación falla; no se habilita envío |
| V10 | Desconectar, cerrar las ventanas, reiniciar | Motores terminados; nueva sesión posible |
| V11 | Probar en dos equipos de red privada | Conexión con IP LAN; mismos controles y mensajes |
| V12 | Ejecutar CTest, guardar salida y capturas | Suites motor aprobadas; tiempos reales |

Registrar cada resultado como APROBADO / FALLIDO / NO EJECUTADO. No mostrar claves privadas en las capturas.
