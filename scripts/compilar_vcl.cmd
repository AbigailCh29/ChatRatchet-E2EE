@echo off
setlocal
if not defined BDS set "BDS=C:\Program Files (x86)\Embarcadero\Studio\22.0"
if not exist "%BDS%\bin\rsvars.bat" (
  echo No se encontro RAD Studio 11.3. Abra RAD Studio Command Prompt o configure BDS.
  exit /b 1
)
call "%BDS%\bin\rsvars.bat"
if errorlevel 1 exit /b 1
pushd "%~dp0..\vcl"
msbuild Servidor\Servidor.cbproj /t:Build /p:Config=Debug /p:Platform=Win64
if errorlevel 1 goto error
msbuild Cliente\Cliente.cbproj /t:Build /p:Config=Debug /p:Platform=Win64
if errorlevel 1 goto error
popd
echo Aplicaciones VCL compiladas. Abra los EXE generados desde sus carpetas Win64\Debug.
exit /b 0
:error
popd
exit /b 1
