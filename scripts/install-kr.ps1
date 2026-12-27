#requires -Version 7.2
[CmdletBinding()]
param([string]$Destination = (Join-Path (Split-Path $PSScriptRoot) '.tools'))
$ErrorActionPreference='Stop'
$package='KR-Compiler-Windows-x64-v4.3.2'
$expected='bb25ab68cbf99e401990eb28487629c5b243eef3fbfa3530b766a791c06af7b6'
$url="https://github.com/kruemmel-python/KR-Compiler-IDE/releases/download/v4.3.2/$package.zip"
$dir=(New-Item -ItemType Directory -Force -Path $Destination).FullName
$zip=Join-Path $dir "$package.zip"
$target=Join-Path $dir $package
if(!(Test-Path -LiteralPath $zip)){
    Write-Host "Downloading $package (1.08 GB)"
    $tmp=Join-Path $dir ([guid]::NewGuid().ToString('N')+'.part')
    $ProgressPreference='SilentlyContinue'
    Invoke-WebRequest -Uri $url -OutFile $tmp
    if((Get-FileHash -LiteralPath $tmp).Hash -ne $expected){throw 'Unexpected compiler download checksum'}
    Move-Item -LiteralPath $tmp -Destination $zip
}
if((Get-FileHash -LiteralPath $zip).Hash -ne $expected){throw "Check the compiler archive: $zip"}
if(!(Test-Path -LiteralPath $target)){
    Write-Host "Extracting $package"
    $tempFolder=Join-Path $dir ([guid]::NewGuid().ToString('N'))
    [IO.Compression.ZipFile]::ExtractToDirectory($zip,$tempFolder)
    Move-Item -LiteralPath (Join-Path $tempFolder $package) -Destination $target
    [IO.Directory]::Delete($tempFolder,$false)
}
foreach($entry in 'runtime/jdk/bin/java.exe','dist/KR-Compiler-IDE.jar','toolchain/bin/g++.exe','toolchain/rust/bin/cargo.exe'){
    if(!(Test-Path -LiteralPath (Join-Path $target $entry))){throw "Missing $entry in $target"}
}
Write-Output $target
