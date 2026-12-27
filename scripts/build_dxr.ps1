param([Parameter(Mandatory)][string]$BuildRoot)
$ErrorActionPreference='Stop'
$root=Split-Path $PSScriptRoot
$work=Join-Path $BuildRoot dx
New-Item -ItemType Directory -Force $work | Out-Null
$lighting=Get-Content "$root/src/pbr.glsl.hpp" -Raw
$path=Get-Content "$root/src/path.glsl.hpp" -Raw
$body=$lighting.Substring($lighting.IndexOf('vec3 schlick')).Split(')";')[0]+$path.Substring($path.IndexOf('uint rng;')).Split(')";')[0]
$body=$body.Replace('uint rng;', 'static uint rng;').Replace('void main(){',@'
[numthreads(8,8,1)]
void main(uint3 tid:SV_DispatchThreadID){
    if(any(tid.xy>=uint2(uFrame.xy)))return;
    float2 gl_FragCoord=float2(tid.xy)+.5;
'@)
$body=$body.Replace('gl_FragColor=', 'outputImage[tid.y*uint(uFrame.x)+tid.x]=').Replace('=Hit(', '=makeHit(')
$body=$body.Replace('uRing[i]','params[22+i].xyz').Replace('uRing[int(-h.id-2.)]','params[22+int(-h.id-2.)].xyz').Replace('uRadius[i]','params[6+i].w').Replace('uCenter[i]','params[6+i].xyz').Replace('uCenter[int(-h.id-2.)]','params[6+int(-h.id-2.)].xyz')
$body=$body -replace 'vec3\(([0-9.]+(?:/[0-9.]+)?)\)', '($1).xxx'
(Get-Content "$root/dxr/query.hlsl" -Raw)+"`n"+$body | Set-Content "$work/path.hlsl" -Encoding ascii
$dxc=(Get-Command dxc.exe -ErrorAction SilentlyContinue).Source
if(!$dxc){
    $dxc=Get-ChildItem "${env:ProgramFiles(x86)}/Windows Kits/10/bin/*/x64/dxc.exe" -ErrorAction SilentlyContinue | Sort-Object FullName -Descending | Select-Object -First 1 -ExpandProperty FullName
}
if(!$dxc){ throw 'Install DXC or run build.ps1 -WithoutDXR.' }
& $dxc -T cs_6_5 -E main -O3 -Fh "$work/path.h" -Vn codeDXR "$work/path.hlsl"
if($LASTEXITCODE){throw 'DXIL compile failed'}
$vs=& "${env:ProgramFiles(x86)}\Microsoft Visual Studio\Installer\vswhere.exe" -latest -products * -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath
& "$vs/Common7/Tools/Launch-VsDevShell.ps1" -Arch amd64 -HostArch amd64 -SkipAutomaticLocation | Out-Null
Push-Location $work
try {
    & cl /nologo /EHsc /std:c++17 /MT /O2 /LD /I. "$root/dxr/backend.cpp" /link /out:GenesisDXR.dll d3d12.lib dxgi.lib
    if($LASTEXITCODE){throw 'DXR library build failed'}
}finally{Pop-Location}
