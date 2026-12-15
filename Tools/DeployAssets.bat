@echo off
setlocal EnableExtensions DisableDelayedExpansion

if "%~1"=="" goto :Usage
if "%~2"=="" goto :Usage
if not "%~3"=="" goto :Usage

for %%D in ("%~1\.") do set "ASSET_SOURCE=%%~fD"
for %%D in ("%~2\.") do set "ASSET_DESTINATION=%%~fD"
if not exist "%ASSET_SOURCE%\." (
    >&2 echo Asset source directory not found at "%ASSET_SOURCE%".
    exit /b 1
)

rem Exclude the destination if it is nested under the source.
"%SystemRoot%\System32\robocopy.exe" "%ASSET_SOURCE%\." "%ASSET_DESTINATION%\." /E /R:2 /W:1 /NP /XD "%ASSET_DESTINATION%"
rem Robocopy exit codes below 8 indicate success or informational results.
if errorlevel 8 exit /b 1
exit /b 0

:Usage
>&2 echo Usage: %~nx0 ^<input-directory^> ^<output-directory^>
exit /b 2
