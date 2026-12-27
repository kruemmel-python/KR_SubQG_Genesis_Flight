#requires -Version 7.2
[CmdletBinding()]
param(
    [string]$KrHome = $env:KR_HOME,
    [switch]$WithoutDXR,
    [switch]$Test,
    [switch]$GraphicsTest
)
$ErrorActionPreference='Stop'
$root=$PSScriptRoot
if (!$KrHome) { throw 'Set KR_HOME or pass -KrHome with the extracted KR Compiler directory.' }
$KrHome=(Resolve-Path -LiteralPath $KrHome).Path
$java="$KrHome/runtime/jdk/bin/java.exe"
$jar="$KrHome/dist/KR-Compiler-IDE.jar"
foreach($file in $java,$jar,"$KrHome/toolchain/bin/g++.exe"){
    if(!(Test-Path -LiteralPath $file -PathType Leaf)){throw "Missing KR component $file"}
}
# An isolated source tree prevents the compiler from scanning unrelated files.
$work=Join-Path $root ("build/work-"+[guid]::NewGuid().ToString('N'))
$bin=Join-Path $work KR_BUILD
$out=Join-Path $root $(if($WithoutDXR){'build/OpenGL'}else{'build/Windows'})
New-Item -ItemType Directory -Force "$bin/.cache","$out/assets" | Out-Null
Copy-Item -LiteralPath "$root/src" -Destination $work -Recurse
Copy-Item -LiteralPath "$root/kr-gui-target.txt" -Destination $work
if(!$WithoutDXR){ & "$root/scripts/build_dxr.ps1" -BuildRoot $work }
$oldPath=$env:Path
try {
    $env:Path="$KrHome/toolchain/bin;$oldPath"
    & $java "-Djava.io.tmpdir=$bin/.cache" -cp $jar kr.compile.KrCliMain $work WINDOWS
    if($LASTEXITCODE){throw "KR compilation failed. See $bin/build.log"}
} finally { $env:Path=$oldPath }
$exe=@(Get-ChildItem -LiteralPath $bin -File -Filter '*.exe')
if($exe.Count -ne 1){throw 'Expected exactly one executable'}
$game="$out/SubQG_Genesis_Flight_V19.exe"
Copy-Item -LiteralPath $exe[0].FullName -Destination $game -Force
Copy-Item -LiteralPath "$bin/SDL3.dll","$KrHome/toolchain/bin/libiconv-2.dll" -Destination $out -Force
if(!$WithoutDXR){Copy-Item -LiteralPath "$work/dx/GenesisDXR.dll" -Destination $out -Force}
Copy-Item -LiteralPath "$root/assets/exported" -Destination "$out/assets" -Recurse -Force
foreach($file in 'START_GENESIS_FLIGHT.cmd','LICENSE','SDL3-LICENSE.txt','README.md'){
    Copy-Item -LiteralPath "$root/$file" -Destination $out -Force
}
Copy-Item -LiteralPath "$root/docs" -Destination $out -Recurse -Force
Get-ChildItem "$root/scripts/START_*.cmd" | Copy-Item -Destination $out -Force
if($Test -or $GraphicsTest){
    $checks=@('--version','--selftest','--testpilot','--flight-test','--merc-test','--planetera-test','--sound-test','--music-test','--pad-test')
    if($GraphicsTest){
        $checks+=@('--smoke','--map-test','--path-test','--noise-test','--fleet-review','--route-test','--route-resume')
    }
    foreach($check in $checks){
        & $game $check
        if($LASTEXITCODE){throw "Test failed $check"}
    }
    if($GraphicsTest){
        & $game --smoke --path-live
        if($LASTEXITCODE){throw 'Live path smoke failed'}
    }
}
Write-Host "Ready: $out/START_GENESIS_FLIGHT.cmd"
