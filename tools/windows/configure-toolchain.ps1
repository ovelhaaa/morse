$ErrorActionPreference = 'Stop'
$PSNativeCommandUseErrorActionPreference = $false
$logs = (New-Item -ItemType Directory -Force ci-logs).FullName
$log = "$logs/windows-toolchain.txt"
function Invoke-Checked([string]$exe, [string[]]$arguments) {
    "$exe $arguments" | Tee-Object -Append -FilePath $log
    & $exe @arguments 2>&1 | Tee-Object -Append -FilePath $log
    $code = $LASTEXITCODE
    "exit=$code" | Tee-Object -Append -FilePath $log
    if ($code -ne 0) { throw "$exe $arguments failed ($code)" }
}
try {
    "$( [Environment]::OSVersion ) $env:PROCESSOR_ARCHITECTURE $env:ImageOS $env:ImageVersion $env:GITHUB_SHA" | Tee-Object -FilePath $log
    $vs = Join-Path ${env:ProgramFiles(x86)} 'Microsoft Visual Studio/Installer/vswhere.exe'
    if (!(Test-Path $vs)) { $vs = (Get-Command vswhere.exe -ErrorAction Stop).Source }
    $query = @('-latest','-products','*','-requires','Microsoft.VisualStudio.Component.VC.Tools.x86.x64')
    Invoke-Checked $vs $query
    $root = & $vs @query -property installationPath
    if ($LASTEXITCODE -or !$root) { throw 'Missing Visual Studio or Build Tools with VC.Tools.x86.x64' }
    $dev = Join-Path $root 'Common7/Tools/VsDevCmd.bat'
    if (!(Test-Path $dev)) { throw "Missing $dev" }
    Push-Location (Split-Path -Parent $dev)
    try {
        $vars = & $env:ComSpec /d /c "call VsDevCmd.bat -no_logo -arch=x64 -host_arch=x64 && set"
    } finally { Pop-Location }
    if ($LASTEXITCODE) { throw "VsDevCmd failed ($LASTEXITCODE)" }
    foreach ($line in $vars) {
        if ($line -match '^([^=]+)=(.*)$') { [Environment]::SetEnvironmentVariable($Matches[1],$Matches[2],'Process') }
    }
    foreach ($key in 'PATH','INCLUDE','LIB','LIBPATH','WindowsSdkDir','WindowsSDKVersion','VCToolsInstallDir','VCToolsVersion','VSCMD_ARG_TGT_ARCH') {
        $value = [Environment]::GetEnvironmentVariable($key)
        if (!$value) { throw "VsDevCmd missing $key" }
        "$key=$value" | Tee-Object -Append -FilePath $log
    }
    if ($env:VSCMD_ARG_TGT_ARCH -ne 'x64') { throw 'Expected x64 developer environment' }
    # VS 18.13's STL rejects Clang <22. The standalone LLVM on PATH may
    # predate the compiler shipped with the selected Visual Studio instance.
    $llvm = $null
    $candidates = @("$root\VC\Tools\Llvm\x64\bin\clang-cl.exe")
    $candidates += @(Get-Command clang-cl.exe -All -ErrorAction SilentlyContinue | ForEach-Object Source)
    foreach ($candidate in ($candidates | Select-Object -Unique)) {
        if (!(Test-Path $candidate)) { continue }
        $info = (& $candidate --version) -join ' '
        "$candidate $info" | Tee-Object -Append -FilePath $log
        if (!$LASTEXITCODE -and $info -match 'Target: x86_64-.*windows-msvc' -and
            $info -match 'clang version (\d+)' -and [int]$Matches[1] -ge 22) {
            $llvm = Split-Path -Parent $candidate
            break
        }
    }
    if (!$llvm -and $env:GITHUB_ACTIONS) {
        $archive = "$build/LLVM-22.1.8-win64.exe"
        Invoke-WebRequest 'https://github.com/llvm/llvm-project/releases/download/llvmorg-22.1.8/LLVM-22.1.8-win64.exe' -OutFile $archive
        if ((Get-FileHash $archive).Hash -ne '16e5709785fef73c854646241c4a92c5cd574318d1b33c63330dd7721903e55c') {
            throw 'LLVM 22.1.8 SHA-256 mismatch'
        }
        Invoke-Checked 7z @('x', $archive, "-o$build/llvm", '-y')
        $llvm = "$build/llvm/bin"
    }
    if (!$llvm -or !(Test-Path "$llvm/clang-cl.exe")) { throw 'Install LLVM x64 22 or later for the VS 2026 STL' }
    $env:PATH = "$llvm;$env:PATH"
    foreach ($name in 'clang-cl','clang','clang++','lld-link','cl','link','dumpbin','rc','mt','cmake','ninja','node','npm.cmd','python','git') {
        $tool = Get-Command $name -CommandType Application -ErrorAction SilentlyContinue | Select-Object -First 1
        if (!$tool) {
            if ($name -in 'clang','clang++','lld-link') { "Optional $name unavailable" | Tee-Object -Append -FilePath $log; continue }
            throw "Missing $name in developer PATH"
        }
        "$name $($tool.Source) $($tool.Version)" | Tee-Object -Append -FilePath $log
        if ($name -notin 'cl','link','dumpbin','rc','mt') { Invoke-Checked $tool.Source @('--version') }
    }
    Invoke-Checked cmake @('--help')
    $triple = clang-cl /clang:-dumpmachine
    if ($LASTEXITCODE -or $triple -notmatch '^x86_64-.*windows-msvc') { throw "Unexpected target $triple" }
    "Target $triple" | Tee-Object -Append -FilePath $log
    Push-Location (New-Item -ItemType Directory -Path "$build/smoke").FullName
    try {
        $opts = @('/nologo','/std:c++20','/EHsc','/MD','/c',"$PSScriptRoot/smoke.cpp")
        Invoke-Checked clang-cl ($opts + '/DBUILD_DLL' + '/Foprobe.obj')
        Invoke-Checked clang-cl ($opts + '/Fohost.obj')
        Invoke-Checked link.exe @('/DLL','/MACHINE:X64','probe.obj','/OUT:probe.dll')
        Invoke-Checked link.exe @('/MACHINE:X64','host.obj','kernel32.lib','/OUT:host.exe')
        Invoke-Checked dumpbin @('/dependents','host.exe','probe.dll')
        Invoke-Checked .\host.exe @()
    } finally { Pop-Location }
} catch { "$_" | Out-File -Append $log; throw }
