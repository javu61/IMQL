@echo off
setlocal

rem Compila la version QL de IMQL con xtc68 (C:\xtc68) y deja el ejecutable
rem listo para Q-emuLator / QPC2.
rem
rem Uso:   xtc68\compilar.bat [directorio_destino]
rem Salida: build\ql\imql_bin   (se copia ademas a directorio_destino si se indica)
rem Se puede lanzar desde cualquier directorio.

rem Entorno xtc68
set "PATH=C:\xtc68\bin;%PATH%"
set "QDOS=C:\xtc68\share\qdos"

rem Raiz del repositorio (este .bat esta en xtc68\)
pushd "%~dp0.."
if errorlevel 1 (
    echo ERROR: no se pudo entrar en la raiz del repositorio.
    exit /b 1
)

if not exist "build\ql\" mkdir "build\ql"

rem Fuentes: codigo comun (game\) + capa QL. Ver docs\NOTAS_QL.md.
echo Compilando IMQL para QL...
qcc -O -Igame -o "build\ql\imql" game\fb.c game\game.c platform_ql\platform_ql.c
if errorlevel 1 (
    echo ERROR: Fallo la compilacion.
    popd
    exit /b 1
)

rem Cabecera Q-emuLator y eliminacion del trailer XTcc
echo Convirtiendo...
powershell.exe -NoProfile -ExecutionPolicy Bypass -File "xtc68\Convert-QDOS.ps1" "build\ql\imql" "build\ql\imql_bin"
if errorlevel 1 (
    echo ERROR: Fallo la conversion.
    popd
    exit /b 1
)

rem Copia opcional al directorio que el emulador ve como unidad
if not "%~1"=="" (
    if not exist "%~1\" (
        echo ERROR: El directorio de destino no existe: %~1
        popd
        exit /b 1
    )
    copy /Y "build\ql\imql_bin" "%~1\" >nul
    if errorlevel 1 (
        echo ERROR: No se pudo copiar el ejecutable.
        popd
        exit /b 1
    )
    echo Copiado a %~1\imql_bin
)

echo.
echo Compilacion completada: build\ql\imql_bin
echo En el QL: EXEC_W MDV1_imql_bin  (ajusta el nombre de unidad)

popd
endlocal
