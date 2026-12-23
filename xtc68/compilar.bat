@echo off
setlocal

rem Configurar entorno xtc68
set "PATH=C:\xtc68\bin;%PATH%"
set "QDOS=C:\xtc68\share\qdos"

rem Comprobar parametro
if "%~1"=="" (
    echo Uso: compilar nombre_programa [directorio_destino]
    exit /b 1
)

rem Obtener nombre sin extension
set "PROGRAMA=%~n1"

rem Compilar
echo Compilando %PROGRAMA%.c...
qcc -o "%PROGRAMA%" "%PROGRAMA%.c"

if errorlevel 1 (
    echo ERROR: Fallo la compilacion.
    exit /b 1
)

rem Convertir a formato Q-emuLator
echo Convirtiendo %PROGRAMA%...
powershell.exe -NoProfile -File "%~dp0Convert-QDOS.ps1" "%PROGRAMA%" "%PROGRAMA%_bin"

if errorlevel 1 (
    echo ERROR: Fallo la conversion.
    exit /b 1
)

rem Copiar al directorio de destino si se indica
if not "%~2"=="" (
    if not exist "%~2\" (
        echo ERROR: El directorio de destino no existe: %~2
        exit /b 1
    )

    echo Copiando %PROGRAMA%_bin a %~2...
    copy /Y "%PROGRAMA%_bin" "%~2\" >nul

    if errorlevel 1 (
        echo ERROR: No se pudo copiar el ejecutable.
        exit /b 1
    )
)

echo.
echo Compilacion completada.
if "%~2"=="" (
    echo Ejecutable QDOS: %PROGRAMA%_bin
) else (
    echo Ejecutable QDOS: "%~2\%PROGRAMA%_bin"
)

endlocal