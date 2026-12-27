#requires -Version 7.2
[CmdletBinding()]
param([string]$SourceBin, [string]$Destination)
$ErrorActionPreference='Stop'
$root=Split-Path $PSScriptRoot
if(!$SourceBin){$SourceBin="$root/build/Windows"}
if(!$Destination){$Destination="$root/dist-"+[guid]::NewGuid().ToString('N')}
$bin="$Destination/release_v19"
$dev="$Destination/developer_package_v19"
if(Test-Path $Destination){throw "Choose a new directory $Destination"}
New-Item -ItemType Directory -Path "$bin/assets","$dev/assets" -Force|Out-Null
foreach($folder in $bin,$dev){
    foreach($name in 'LICENSE','SDL3-LICENSE.txt','README.md','START_GENESIS_FLIGHT.cmd','docs'){
        Copy-Item -LiteralPath "$root/$name" -Destination $folder -Recurse
    }
    Copy-Item -LiteralPath "$root/assets/exported" -Destination "$folder/assets" -Recurse
}
foreach($name in 'src','tests','scripts','dxr','build.ps1','kr-gui-target.txt'){
    Copy-Item -LiteralPath "$root/$name" -Destination $dev -Recurse
}
Copy-Item -LiteralPath "$root/assets/blender" -Destination "$dev/assets" -Recurse
$exe=@(Get-ChildItem "$SourceBin/*.exe")
if($exe.Count -ne 1){throw 'Expected exactly one game executable'}
$version=& $exe[0].FullName --version
if($version -notmatch 'Genesis Flight V19 '){throw "Unexpected version $version"}
Copy-Item -LiteralPath $exe[0].FullName -Destination "$bin/SubQG_Genesis_Flight_V19.exe"
foreach($file in 'SDL3.dll','libiconv-2.dll','GenesisDXR.dll'){
    Copy-Item -LiteralPath "$SourceBin/$file" -Destination $bin
}
Copy-Item "$root/scripts/START_*.cmd" -Destination $bin
function Write-FlightManifest([string]$Directory){
    $items=Get-ChildItem $Directory -File -Recurse|Sort-Object FullName
    foreach($item in $items){
        $relative=[IO.Path]::GetRelativePath($Directory,$item.FullName).Replace('\','/')
        if($relative -match '(^|/)(saves|\.git|\.env|__pycache__)(/|$)|\.subqgsave|\.bak$|\.key$'){throw $relative}
        $hash=(Get-FileHash -LiteralPath $item.FullName -Algorithm SHA256).Hash
        "$hash  $relative"
    }
}
foreach($folder in $bin,$dev){
    $manifest=Write-FlightManifest $folder
    $manifest|Set-Content "$folder/SHA256SUMS.txt" -Encoding utf8
    $flavour=if($folder -eq $bin){'Windows_x64'}else{'DevPackage'}
    $file="SubQG_Genesis_Flight_${flavour}_V19.zip"
    $zip="$Destination/$file"
    [IO.Compression.ZipFile]::CreateFromDirectory($folder,$zip,[IO.Compression.CompressionLevel]::Fastest,$false)
    $extract="$Destination/verify/$flavour"
    [IO.Compression.ZipFile]::ExtractToDirectory($zip,$extract)
    foreach($row in Get-Content "$extract/SHA256SUMS.txt"){
        if((Get-FileHash -LiteralPath "$extract/$($row.Substring(66))").Hash -ne $row.Substring(0,64)){throw $row}
    }
    "$((Get-FileHash $zip).Hash)  $file"|Add-Content "$Destination/SHA256SUMS_V19.txt" -Encoding utf8
    Write-Output "PASS $file $($manifest.Count) files"
}
$launcher="$Destination/verify/Windows_x64/START_GENESIS_FLIGHT.cmd"
foreach($check in '--version','--selftest','--testpilot','--flight-test','--merc-test','--planetera-test','--sound-test','--music-test','--smoke'){
    & $launcher $check *> "$Destination/$check.txt"
    if($LASTEXITCODE){throw "Failed $check"}
    Write-Output "PASS launcher $check"
}
