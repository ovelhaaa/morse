param([Parameter(Mandatory)][ValidateSet('Generic','GUI')][string]$Variant)
$ErrorActionPreference = 'Stop'
$gui = $Variant -eq 'GUI'
$id = $Variant.ToLowerInvariant()
$backend = if ($gui) { 'VSTGUI' } else { 'NONE' }
$build = (New-Item -ItemType Directory "build-vst3-win64-$id").FullName
. "$PSScriptRoot/configure-toolchain.ps1"
function Stage([string]$name,[string[]]$targets) {
    $log = "$logs/$name.log"
    Invoke-Checked cmake (@('--build',$build,'--parallel','2','--target') + $targets)
}
function Binary([string]$name) {
    $file = Get-Content "$build/paths/Release/$name.txt" -Raw
    if (!(Test-Path -LiteralPath $file -PathType Leaf)) { throw "Missing $name at $file" }
    return $file
}
$log = "$logs/configure.log"
$sdk = (Resolve-Path vst3sdk).Path
Invoke-Checked cmake @('-S','plugin','-B',$build,'-G','Ninja','-DCMAKE_BUILD_TYPE=Release',
    '-DCMAKE_C_COMPILER=clang-cl','-DCMAKE_CXX_COMPILER=clang-cl','-DCMAKE_EXPORT_COMPILE_COMMANDS=ON',
    '-DMORSE_BUILD_VST3=ON','-DMORSE_BUILD_TESTS=ON',"-DMORSE_BUILD_BENCHMARKS=$gui",
    '-DMORSE_RUNTIME_COMPACT=ON','-DMORSE_RUN_VST_VALIDATOR=OFF',
    "-DMORSE_GUI_BACKEND=$backend","-DMORSE_VST3_SDK_DIR=$sdk")
Copy-Item "$build/compile_commands.json" $logs
Stage runtime @('morse_c_api','morse_native_parity')
Stage engine @('morse_plugin_host_tests','morse_m32_tests')
Invoke-Checked (Binary morse_plugin_host_tests) @()
$log = "$logs/morse_m32_tests.log"
Invoke-Checked (Binary morse_m32_tests) @()
Stage steinberg @('sdk','validator','morse_vst3_layer_e_test')
if ($gui) { Stage vstgui @('vstgui_support') }
Stage plugin @('MORSE')
$bin = Binary MORSE
if ($bin -notmatch '/MORSE\.vst3/Contents/x86_64-win/MORSE\.vst3$') { throw "Unexpected target $bin" }
$bundle = (Get-Item $bin).Directory.Parent.Parent.FullName
$log = "$logs/pe.log"
Invoke-Checked dumpbin @('/headers','/exports','/dependents',$bin)
if (!(Select-String -Path $log -Pattern '8664 machine')) { throw 'Expected AMD64 PE' }
$log = "$logs/validator-windows-$id.log"
"$env:MORSE_VST3_SDK_TAG Windows x64 $Variant" | Out-File $log
Invoke-Checked (Binary validator) @($bundle)
$log = "$logs/layer-e.log"
Invoke-Checked (Binary morse_vst3_layer_e_test) @($bin)
if ($gui) {
    Stage hwnd @('morse_vstgui_host_window_test')
    Invoke-Checked (Binary morse_vstgui_host_window_test) @($bin)
    $suites = 'morse_m321_tests','morse_m271_articulation_tests','morse_m271_e2e_audio_tests','morse_m27_gui_concurrency_tests','morse_m271_benchmarks','morse_m32_benchmarks'
    Stage suites $suites
    foreach ($t in $suites) {
        $log = "$logs/$t.log"
        $params = @()
        if ($t -match 'concurrency|benchmarks') { $params += "$logs/$t.json" }
        Invoke-Checked (Binary $t) $params
    }
}
$log = "$logs/parity.log"
Invoke-Checked node @('--import','tsx','tools/parity/run-parity.ts','--suite','full','--binary',(Binary morse_native_parity))
$log = "$logs/package.log"
Invoke-Checked python @('tools/package-plugin.py',$Variant,$bundle,(Binary morse_vst3_layer_e_test))
