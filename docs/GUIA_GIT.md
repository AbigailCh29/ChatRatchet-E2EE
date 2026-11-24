# Punto 3 — Repositorio Git y publicación

La carpeta incluye un repositorio Git local con commits de base generada y adaptación VCL, sin atribuirlos a los estudiantes. No existe todavía repositorio remoto ni historial real de los dos integrantes. No modificar autorías retroactivamente ni hacer commits ficticios. El objetivo es que ambos colaboren realmente, entiendan el código, prueben y documenten sus aportes.

1. Entrar a la carpeta raíz en UCRT64 o Git Bash y revisar:

```bash
git status
git log --oneline
```

Si al extraer el ZIP no se conservó `.git`, se puede inicializar:

```bash
git init -b main
git add .
git commit -m "Iniciar base del proyecto ChatRatchet"
```

Antes de realizar commits propios, cada integrante configura **sus propios datos** (reemplazar los ejemplos):

```bash
git config user.name "Nombre real del integrante"
git config user.email "correo asociado a su GitHub"
```

2. Crear un repositorio vacío en https://github.com/new con nombre `chat-ratchet-e2ee` (no marcar README ni licencia al crearlo). Puede ser público o privado según indique la docente. Si es privado, dar acceso a la docente y al compañero. Copiar la URL HTTPS verdadera.

3. Vincular el repositorio y subir la base (reemplazar USUARIO por su cuenta):

```bash
git remote add origin https://github.com/USUARIO/chat-ratchet-e2ee.git
git push -u origin main
```

GitHub solicita autenticación mediante navegador/credential manager, token o SSH según configuración. No poner contraseñas ni tokens dentro del código o del README. Si ya existe `origin`, usar `git remote -v` y verificar antes de cambiarlo.

4. El integrante A crea rama, realiza aportes reales (por ejemplo, comentarios matemáticos, pruebas adicionales de DH, capturas propias y correcciones que detecte) y hace commit:

```bash
git switch -c aportes-criptografia
# Editar y comprobar archivos reales.
git add src tests docs
git diff --cached
git commit -m "Agregar pruebas de criptografia y documentar resultados propios"
git push -u origin aportes-criptografia
```

Abrir Pull Request en GitHub, revisar, integrar a `main`.

5. El integrante B debe aceptar la invitación a colaborar y clonar con su propia cuenta. Realiza aportes reales (por ejemplo, pruebas Windows, mejoras de manual, resolución de errores de red o experiencia de usuario):

```bash
git clone https://github.com/USUARIO/chat-ratchet-e2ee.git
cd chat-ratchet-e2ee
git config user.name "Nombre real del integrante B"
git config user.email "correo real de GitHub del integrante B"
git switch -c aportes-red-despliegue
# Editar y ejecutar las pruebas.
git add src tests MANUAL_DESPLIEGUE.md docs
git diff --cached
git commit -m "Mejorar despliegue y validar red en equipo propio"
git push -u origin aportes-red-despliegue
```

Abrir Pull Request, revisar e integrar. Cada commit debe contener modificaciones reales, no simplemente cambiar de autor. Si los integrantes reparten tareas de otra forma, adaptar ramas y mensajes. No subir claves privadas, tokens, certificados de laboratorio ni ejecutables.

6. Verificar la entrega:

```bash
git switch main
git pull
git log --format="%h %an %s" --all
git remote -v
```

En GitHub comprobar `README.md`, `/src`, `MANUAL_DESPLIEGUE.md`, pruebas, historial y nombres de ambos. En el PDF de enlaces de entrega colocar URL verdadera del repositorio; no usar URL de ejemplo. Si es privado, verificar acceso de la docente antes de entregar.

Para los aportes a la interfaz añadir `vcl/`, scripts y pruebas de aceptación a los commits reales. No subir `runtime/`, salidas Win64 ni claves.
