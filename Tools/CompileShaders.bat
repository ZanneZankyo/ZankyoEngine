@echo off
setlocal EnableExtensions DisableDelayedExpansion

if "%~1"=="" goto :Usage
if "%~2"=="" goto :Usage
if not "%~3"=="" goto :Usage

if not defined VULKAN_SDK (
    >&2 echo VULKAN_SDK is not set.
    exit /b 1
)

set "SLANGC=%VULKAN_SDK%\Bin\slangc.exe"
if not exist "%SLANGC%" (
    >&2 echo Slang compiler not found at "%SLANGC%".
    exit /b 1
)

set "SHADER_DIR=%~f1"
set "OUTPUT_DIR=%~f2"
if not exist "%SHADER_DIR%\." (
    >&2 echo Shader directory not found at "%SHADER_DIR%".
    exit /b 1
)

set "COMPILE_SHADERS_BATCH=%~f0"
"%SystemRoot%\System32\WindowsPowerShell\v1.0\powershell.exe" -NoProfile -NonInteractive -Command ^
    "$parts = [IO.File]::ReadAllText($env:COMPILE_SHADERS_BATCH) -split '(?m)^# PowerShell\r?$', 2; & ([ScriptBlock]::Create($parts[1]))" || exit /b 1
exit /b 0

:Usage
>&2 echo Usage: %~nx0 ^<input-directory^> ^<output-directory^>
exit /b 2

# PowerShell
$ErrorActionPreference = 'Stop'
$slangc = $env:SLANGC
$targetArgs = '-target', 'spirv', '-profile', 'spirv_1_4', '-emit-spirv-directly', '-fvk-use-entrypoint-name'

function Test-MainCS([string] $shaderPath) {
    $ErrorActionPreference = 'Continue'
    $diagnostics = & $slangc $shaderPath @targetArgs -entry MainCS -stage compute -no-codegen 2>&1
    if ($LASTEXITCODE -eq 0) { return $true }

    $details = $diagnostics -join [Environment]::NewLine
    if ($details -match "(?m)^error(?:\[E38000\]| 38000):[^\r\n]*'MainCS'") { return $false }
    throw $details
}

$shaderPrefix = $env:SHADER_DIR.TrimEnd('\') + '\'
$shaders = Get-ChildItem -LiteralPath $env:SHADER_DIR -Filter '*.slang' -File -Recurse -Force
[void][IO.Directory]::CreateDirectory($env:OUTPUT_DIR)

$failed = $false
$reflectionPath = [IO.Path]::GetTempFileName()
try {
    foreach ($shader in $shaders) {
        try {
            $entryArgs = @()
            if (Test-MainCS $shader.FullName) {
                # Explicit entry arguments replace Slang's automatically discovered entry list.
                & $slangc $shader.FullName @targetArgs -no-codegen -reflection-json $reflectionPath
                if ($LASTEXITCODE -ne 0) { throw "Could not discover entry points in '$($shader.FullName)'." }
                $reflection = [IO.File]::ReadAllText($reflectionPath) | ConvertFrom-Json
                foreach ($entry in $reflection.entryPoints) {
                    if ($entry.name -cne 'MainCS') {
                        $entryArgs += '-entry', $entry.name, '-stage', $entry.stage
                    }
                }
                $entryArgs += '-entry', 'MainCS', '-stage', 'compute'
            }

            $relativeShader = $shader.FullName.Substring($shaderPrefix.Length)
            $destination = Join-Path $env:OUTPUT_DIR ([IO.Path]::ChangeExtension($relativeShader, '.spv'))
            [void][IO.Directory]::CreateDirectory([IO.Path]::GetDirectoryName($destination))
            & $slangc $shader.FullName @targetArgs -o $destination @entryArgs
            if ($LASTEXITCODE -ne 0) { throw "Compilation failed for '$($shader.FullName)'." }
        } catch {
            [Console]::Error.WriteLine($_.Exception.Message)
            $failed = $true
        }
    }
} finally {
    [IO.File]::Delete($reflectionPath)
}

if ($failed) { exit 1 }
exit 0
