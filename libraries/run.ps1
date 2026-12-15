# Builds the libraries into build\, then the programs that use them, and runs each.
#
#   .\run.ps1 [-Hklc path\to\hklc.exe]
#
# clang has to be on the PATH. Python is used if it is there.

param([string]$Hklc = 'hklc')

$ErrorActionPreference = 'Stop'

# Runs a program and stops at the first one that fails.
function Invoke-Step {
    $program, $rest = $args
    # What a program writes to the error output is not a failure of the script.
    $ErrorActionPreference = 'Continue'
    & $program @rest
    if ($LASTEXITCODE -ne 0) { throw "failed: $args" }
}

Push-Location $PSScriptRoot
try {
    New-Item -ItemType Directory -Force build | Out-Null

    Write-Host '== the libraries'
    # A dynamic library is ledger.dll, with ledger.lib to link with; --header writes ledger.h.
    Invoke-Step $Hklc build ledger\lib.hkl -o build\ledger.dll --header
    Invoke-Step $Hklc build checksum\lib.hkl -o build\checksum.lib --header
    Invoke-Step $Hklc build plugins\shout\lib.hkl -o build\shout.dll
    Invoke-Step clang -shared plugins\rot13.c -o build\rot13.dll

    Write-Host '== C programs'
    Invoke-Step clang -Ibuild from_c\use_ledger.c build\ledger.lib -o build\use_ledger.exe
    Invoke-Step build\use_ledger.exe
    Invoke-Step clang -Ibuild from_c\use_checksum.c build\checksum.lib -o build\use_checksum.exe
    Invoke-Step build\use_checksum.exe

    Write-Host '== hkl, linked with libraries'
    Invoke-Step $Hklc build linked\main.hkl -o build\linked.exe
    Invoke-Step build\linked.exe

    Write-Host '== hkl, loading libraries while it runs'
    # Windows finds shout.dll and the others beside the program.
    Invoke-Step $Hklc build plugins\host.hkl -o build\host.exe
    Invoke-Step build\host.exe shout rot13 ledger no_such_plugin

    Write-Host '== bindings of C'
    Invoke-Step $Hklc build bindings\app\main.hkl -o build\app.exe
    Invoke-Step build\app.exe
    Invoke-Step $Hklc build bindings\sorting.hkl -o build\sorting.exe
    Invoke-Step build\sorting.exe

    if (Get-Command python -ErrorAction SilentlyContinue) {
        Write-Host '== Python'
        # The library reads this when it is first called.
        $env:LEDGER_CURRENCY = 'USD'
        Invoke-Step python python\use_ledger.py build\ledger.dll
        Remove-Item Env:LEDGER_CURRENCY
    }
} finally {
    Pop-Location
}
