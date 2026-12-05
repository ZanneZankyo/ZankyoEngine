@echo off
setlocal EnableExtensions DisableDelayedExpansion

if not defined VULKAN_SDK (
    >&2 echo VULKAN_SDK is not set.
    exit /b 1
)

set "SLANGC=%VULKAN_SDK%\Bin\slangc.exe"
if not exist "%SLANGC%" (
    >&2 echo Slang compiler not found at "%SLANGC%".
    exit /b 1
)

set "SHADER_DIR=%~dp0..\Shaders"
set "OUTPUT_DIR=%~dp0..\Temp\CompiledShaders"
if not exist "%SHADER_DIR%\." (
    >&2 echo Shader directory not found at "%SHADER_DIR%".
    exit /b 1
)

call :CompileDirectory || exit /b 1
exit /b 0

:CompileDirectory
setlocal
set "SOURCE_DIR=%SHADER_DIR%"
set "DEST_DIR=%OUTPUT_DIR%"
if not exist "%DEST_DIR%\." (
    mkdir "%DEST_DIR%" || exit /b 1
)

set "COMPILE_FAILED=0"
rem Slang discovers entry points from shader attributes.
for %%F in ("%SOURCE_DIR%\*.slang") do (
    "%SLANGC%" "%%~fF" -target spirv -profile spirv_1_4 -emit-spirv-directly -fvk-use-entrypoint-name -o "%DEST_DIR%\%%~nF.spv" || set "COMPILE_FAILED=1"
)

for /d %%D in ("%SOURCE_DIR%\*") do (
    set "SHADER_DIR=%%~fD"
    set "OUTPUT_DIR=%DEST_DIR%\%%~nxD"
    call :CompileDirectory || set "COMPILE_FAILED=1"
)
exit /b %COMPILE_FAILED%
