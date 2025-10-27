@echo off
REM ============================================
REM compile.bat - Windows
REM ============================================

echo.
echo ================================================
echo   Compilation Atelier 2 - Automate Cellulaire
echo ================================================
echo.

g++ --version >nul 2>&1
if %ERRORLEVEL% NEQ 0 (
    echo ERREUR: g++ non trouvé!
    echo Installez MinGW: https://www.mingw-w64.org/
    pause
    exit /b 1
)

echo Compilation en cours...
g++ -std=c++17 -O2 cellular_automaton.cpp -o ca_test.exe

if %ERRORLEVEL% EQU 0 (
    echo.
    echo ================================================
    echo   Compilation réussie!
    echo ================================================
    echo.
    echo Exécution:
    echo   ca_test.exe
    echo.
    
    set /p run="Exécuter maintenant? (o/n): "
    if /i "%run%"=="o" (
        echo.
        ca_test.exe
    )
) else (
    echo.
    echo ERREUR: Compilation échouée!
    pause
    exit /b 1
)

pause