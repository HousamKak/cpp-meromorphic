@echo off
echo ============================================================
echo Meromorphic Collatz Explorer - Runtime Launcher
echo ============================================================
echo.

set BUILD_DIR=build

REM Check if build directory exists
if not exist "%BUILD_DIR%" (
    echo ERROR: Build directory not found!
    echo.
    echo Please run "install.bat" first to build the project.
    echo This will:
    echo   1. Install required dependencies
    echo   2. Build the application  
    echo   3. Deploy necessary runtime libraries
    echo.
    pause
    exit /b 1
)

REM Check if executable exists
if not exist "%BUILD_DIR%\MeromorphicCollatz.exe" (
    echo ERROR: Application executable not found!
    echo.
    echo Please run "install.bat" to build the application.
    echo.
    pause
    exit /b 1
)

REM Check if essential DLLs exist
if not exist "%BUILD_DIR%\libsfml-graphics-2.dll" (
    echo WARNING: Runtime libraries may be missing.
    echo If the application fails to start, please run "install.bat" again.
    echo.
    echo Attempting to deploy missing DLLs now...
    
    set MSYS_BIN=D:\mysys\mingw64\bin
    
    if exist "%MSYS_BIN%\libsfml-graphics-2.dll" (
        echo Copying essential runtime libraries...
        copy "%MSYS_BIN%\libgcc_s_seh-1.dll" "%BUILD_DIR%\" >nul 2>&1
        copy "%MSYS_BIN%\libstdc++-6.dll" "%BUILD_DIR%\" >nul 2>&1
        copy "%MSYS_BIN%\libwinpthread-1.dll" "%BUILD_DIR%\" >nul 2>&1
        copy "%MSYS_BIN%\libgmp-10.dll" "%BUILD_DIR%\" >nul 2>&1
        copy "%MSYS_BIN%\libmpfr-6.dll" "%BUILD_DIR%\" >nul 2>&1
        copy "%MSYS_BIN%\libsfml-graphics-2.dll" "%BUILD_DIR%\" >nul 2>&1
        copy "%MSYS_BIN%\libsfml-system-2.dll" "%BUILD_DIR%\" >nul 2>&1
        copy "%MSYS_BIN%\libsfml-window-2.dll" "%BUILD_DIR%\" >nul 2>&1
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
        echo DLL deployment complete.
    ) else (
        echo ERROR: MSYS2 libraries not found.
        echo Please ensure MSYS2 is installed at D:\mysys\ or run "install.bat"
    )
    echo.
)

echo Launching Meromorphic Collatz Explorer...
echo.
echo Interactive Controls:
echo   • Mouse wheel: Zoom in/out
echo   • Mouse drag: Pan view  
echo   • A/S/D/F: Adjust parameter 'a' (real ±, imag ±)
echo   • Q/W/E/R: Adjust parameter 'm' (real ±, imag ±)
echo   • +/- keys: Zoom in/out
echo   • Space: Reset to origin
echo   • C: Cycle color schemes
echo   • P/O: Increase/decrease precision
echo   • I: Cycle iteration counts
echo   • H: Toggle help overlay
echo   • ESC: Exit
echo.
echo Starting application...

cd "%BUILD_DIR%"
start "" "MeromorphicCollatz.exe"

REM Wait a moment for process to initialize
timeout /t 3 /nobreak >nul

tasklist /fi "imagename eq MeromorphicCollatz.exe" 2>nul | find /i "MeromorphicCollatz.exe" >nul
if errorlevel 1 (
    echo.
    echo WARNING: Application may have failed to start.
    echo.
    echo Common issues and solutions:
    echo   1. Missing Visual C++ Redistributables
    echo   2. Missing DLL files - run "install.bat" again
    echo   3. Graphics driver issues - update your graphics drivers
    echo   4. Antivirus blocking execution - add exception
    echo.
    echo If problems persist, try running from command line:
    echo   cd build
    echo   MeromorphicCollatz.exe --help
    echo.
    pause
) else (
    echo.
    echo ✓ Application launched successfully!
    echo You can close this window. The fractal explorer is now running.
    echo.
)