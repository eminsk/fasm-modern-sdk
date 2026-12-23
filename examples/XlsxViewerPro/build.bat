@echo off
setlocal
echo ==============================================================================
echo Building Excel Viewer Pro (FASM x64 + fasm-modern-sdk)
echo ==============================================================================

set "FASM_SDK=%~dp0..\.."
if not exist "%FASM_SDK%\include\xlsx_ooxml.inc" set "FASM_SDK=C:\proekts\fasm-modern-sdk"
set "FASM_BIN=%FASM_SDK%\bin\fasm.exe"
set "INCLUDE=%FASM_SDK%\include\core;%FASM_SDK%\include"

if not exist "%FASM_BIN%" (
    echo [ERROR] FASM compiler not found at "%FASM_BIN%"!
    exit /b 1
)

echo SDK: %FASM_SDK%
echo [1/2] Compiling xlsx_math64.asm ...
"%FASM_BIN%" "%~dp0xlsx_math64.asm" "%~dp0xlsx_math64.dll"
if %ERRORLEVEL% NEQ 0 exit /b %ERRORLEVEL%

echo [2/2] Compiling xlsx_gui64.asm ...
"%FASM_BIN%" "%~dp0xlsx_gui64.asm" "%~dp0xlsx_gui64.exe"
if %ERRORLEVEL% NEQ 0 exit /b %ERRORLEVEL%

echo.
echo [SUCCESS] Built: "%~dp0xlsx_math64.dll" and "%~dp0xlsx_gui64.exe"
