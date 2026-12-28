@echo off
setlocal

rem Compila la version QL de IMQL con xtc68 (C:\xtc68) y deja el ejecutable
rem listo para Q-emuLator / QPC2.
rem
rem Uso:   xtc68\compilar.bat [hola|scroller] [directorio_destino]
rem   sin argumento: compila el juego   -> build\ql\imql_bin
rem   con "hola": compila hola\hola.c   -> build\ql\hola_bin
rem   con "scroller": compila la demo   -> build\ql\tower_scroller_bin
rem   directorio_destino (opcional): se copia ahi el _bin.
rem Se puede lanzar desde cualquier directorio.
rem Ruta del compilador: variable XTC68 (por defecto C:\xtc68).

if "%XTC68%"=="" set "XTC68=C:\xtc68"
set "PATH=%XTC68%\bin;%PATH%"
set "QDOS=%XTC68%\share\qdos"

set "NOMBRE=imql"
set "FUENTES=game\main.c game\game_loop.c game\jugador.c game\sala_loader.c game\salas_ejemplo.c game\render.c game\fb.c game\entorno.c game\robots.c platform_ql\platform_ql.c platform_ql\main.c"
set "DESTINO=%~1"
if /i "%~1"=="scroller" (
    set "NOMBRE=tower_scroller"
    set "FUENTES=game\tower_scroller.c game\tower_scroller_main.c game\fb.c platform_ql\platform_ql.c platform_ql\scroller_main.c"
    set "DESTINO=%~2"
)
if /i "%~1"=="hola" (
    set "NOMBRE=hola"
    set "FUENTES=hola\hola.c"
    set "DESTINO=%~2"
)

rem Raiz del repositorio (este .bat esta en xtc68\)
pushd "%~dp0.."
if errorlevel 1 (
    echo ERROR: no se pudo entrar en la raiz del repositorio.
    exit /b 1
)

if not exist "build\ql\" mkdir "build\ql"

rem Fuentes: codigo comun (game\) + capa QL. Ver docs\NOTAS_QL.md.
echo Compilando %NOMBRE% para QL...
qcc -O -Igame -o "build\ql\%NOMBRE%" %FUENTES%
if errorlevel 1 (
    echo ERROR: Fallo la compilacion.
    popd
    exit /b 1
)

rem Cabecera Q-emuLator y eliminacion del trailer XTcc
echo Convirtiendo...
powershell.exe -NoProfile -ExecutionPolicy Bypass -File "xtc68\Convert-QDOS.ps1" "build\ql\%NOMBRE%" "build\ql\%NOMBRE%_bin"
if errorlevel 1 (
    echo ERROR: Fallo la conversion.
    popd
    exit /b 1
)

rem Copia opcional al directorio que el emulador ve como unidad
if not "%DESTINO%"=="" (
    if not exist "%DESTINO%\" (
        echo ERROR: El directorio de destino no existe: %DESTINO%
        popd
        exit /b 1
    )
    copy /Y "build\ql\%NOMBRE%_bin" "%DESTINO%\" >nul
    if errorlevel 1 (
        echo ERROR: No se pudo copiar el ejecutable.
        popd
        exit /b 1
    )
    echo Copiado a %DESTINO%\%NOMBRE%_bin
)

echo.
echo Compilacion completada: build\ql\%NOMBRE%_bin
echo En el QL: EXEC_W MDV1_%NOMBRE%_bin  (ajusta el nombre de unidad)

popd
endlocal
