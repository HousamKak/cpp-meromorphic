@echo off
echo ============================================================
echo Meromorphic Collatz Explorer - Installation Script
echo ============================================================
echo.

REM Check if MSYS2 exists
if not exist "D:\mysys\usr\bin\bash.exe" (
    echo ERROR: MSYS2 not found at D:\mysys\
    echo Please install MSYS2 from https://www.msys2.org/
    echo Or modify this script to point to your MSYS2 installation.
    pause
    exit /b 1
)

echo Step 1: Installing/updating dependencies...
echo ============================================================
"D:\mysys\usr\bin\bash.exe" -l -c "pacman -Syu --noconfirm"
"D:\mysys\usr\bin\bash.exe" -l -c "pacman -S --needed --noconfirm mingw-w64-x86_64-cmake mingw-w64-x86_64-gcc mingw-w64-x86_64-mpfr mingw-w64-x86_64-gmp mingw-w64-x86_64-sfml mingw-w64-x86_64-pkg-config"

if errorlevel 1 (
    echo WARNING: Some dependency installation warnings occurred.
    echo This is usually normal if packages are already up to date.
)

echo.
echo Step 2: Building project...
echo ============================================================
"D:\mysys\usr\bin\bash.exe" -l -c "cd '/d/Acadamics and Work/Work/Research/Collatz Conjecture/exploring extended collatz/cpp meromorphic' && rm -rf build && ./build.sh"

if errorlevel 1 (
    echo ERROR: Build failed! 
    echo Check the error messages above.
    pause
    exit /b 1
)

echo.
echo Step 3: Deploying required DLL files...
echo ============================================================
set BUILD_DIR=build
set MSYS_BIN=D:\mysys\mingw64\bin

if not exist "%BUILD_DIR%" (
    echo ERROR: Build directory not found after successful build.
    pause
    exit /b 1
)

echo Copying essential runtime libraries...
copy "%MSYS_BIN%\libgcc_s_seh-1.dll" "%BUILD_DIR%\" >nul 2>&1
copy "%MSYS_BIN%\libstdc++-6.dll" "%BUILD_DIR%\" >nul 2>&1
copy "%MSYS_BIN%\libwinpthread-1.dll" "%BUILD_DIR%\" >nul 2>&1

echo Copying mathematical libraries...
copy "%MSYS_BIN%\libgmp-10.dll" "%BUILD_DIR%\" >nul 2>&1
copy "%MSYS_BIN%\libmpfr-6.dll" "%BUILD_DIR%\" >nul 2>&1

echo Copying SFML graphics libraries...
copy "%MSYS_BIN%\libsfml-graphics-2.dll" "%BUILD_DIR%\" >nul 2>&1
copy "%MSYS_BIN%\libsfml-system-2.dll" "%BUILD_DIR%\" >nul 2>&1
copy "%MSYS_BIN%\libsfml-window-2.dll" "%BUILD_DIR%\" >nul 2>&1

echo Copying graphics support libraries...
copy "%MSYS_BIN%\libfreetype-6.dll" "%BUILD_DIR%\" >nul 2>&1
copy "%MSYS_BIN%\libbrotlicommon.dll" "%BUILD_DIR%\" >nul 2>&1
copy "%MSYS_BIN%\libbrotlidec.dll" "%BUILD_DIR%\" >nul 2>&1
copy "%MSYS_BIN%\libbz2-1.dll" "%BUILD_DIR%\" >nul 2>&1
copy "%MSYS_BIN%\libglib-2.0-0.dll" "%BUILD_DIR%\" >nul 2>&1
copy "%MSYS_BIN%\libgraphite2.dll" "%BUILD_DIR%\" >nul 2>&1
copy "%MSYS_BIN%\libharfbuzz-0.dll" "%BUILD_DIR%\" >nul 2>&1
copy "%MSYS_BIN%\libiconv-2.dll" "%BUILD_DIR%\" >nul 2>&1
copy "%MSYS_BIN%\libintl-8.dll" "%BUILD_DIR%\" >nul 2>&1
copy "%MSYS_BIN%\libpcre2-8-0.dll" "%BUILD_DIR%\" >nul 2>&1
copy "%MSYS_BIN%\libpng16-16.dll" "%BUILD_DIR%\" >nul 2>&1
copy "%MSYS_BIN%\zlib1.dll" "%BUILD_DIR%\" >nul 2>&1

echo.
echo Step 4: Verifying installation...
echo ============================================================
if exist "%BUILD_DIR%\MeromorphicCollatz.exe" (
    echo ✓ Executable found: MeromorphicCollatz.exe
) else (
    echo ✗ ERROR: Executable not found!
    pause
    exit /b 1
)

if exist "%BUILD_DIR%\libsfml-graphics-2.dll" (
    echo ✓ Graphics libraries deployed successfully
) else (
    echo ✗ WARNING: Some DLL files may be missing
)

echo.
echo ============================================================
echo Installation Complete!
echo ============================================================
echo.
echo The Meromorphic Collatz Explorer has been built and is ready to run.
echo.
echo To start the application:
echo   • Double-click "run.bat"
echo   • Or navigate to the build folder and run MeromorphicCollatz.exe
echo.
echo Interactive Controls:
echo   • Mouse wheel: Zoom in/out
echo   • Mouse drag: Pan view
echo   • A/S/D/F: Adjust parameter 'a' (real ±, imag ±)
echo   • Q/W/E/R: Adjust parameter 'm' (real ±, imag ±)
echo   • Space: Reset to origin
echo   • C: Cycle color schemes
echo   • H: Toggle help overlay
echo   • ESC: Exit
echo.
pause