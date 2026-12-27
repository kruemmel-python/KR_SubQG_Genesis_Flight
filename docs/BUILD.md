# Windows-Build für Genesis Flight V17

## Voraussetzungen

* Windows x64, Git und PowerShell 7.2 oder neuer (`pwsh`). Ein kurzer lokaler Pfad wie `C:\dev\Genesis` erleichtert das Entpacken der Toolchain.
* [KR Compiler IDE 4.3.2 für Windows x64](https://github.com/kruemmel-python/KR-Compiler-IDE/releases/tag/v4.3.2). Das ZIP enthält JDK, C++-Compiler, Rust, Cargo und SDL3. Das Archiv ist rund 1,08 GB groß. Plane zusätzlichen Platz für die entpackte Toolchain und Zwischenprodukte ein.
* Für den vollständigen Build Visual Studio 2022 oder die Build Tools mit „Desktopentwicklung mit C++“, MSVC x64, Windows SDK und Microsoft DirectX Shader Compiler (`dxc.exe` mit Shader Model 6.5). Das Skript sucht DXC im PATH und unter Windows Kits. `vswhere.exe` ermittelt die Visual-Studio-Installation.
* Für den Spielbetrieb einen OpenGL-Treiber mit 3.3-Kompatibilitätsprofil. DXR 1.1 wird für Hardware-Strahlabfragen benötigt. Für grafische Tests eine interaktive Desktopsitzung verwenden.

## 1. Quellen und Toolchain

```powershell
git clone https://github.com/kruemmel-python/KR_SubQG_Genesis_Flight.git
Set-Location KR_SubQG_Genesis_Flight
$env:KR_HOME = ./scripts/install-kr.ps1
```

Der Installer prüft das GitHub-Archiv gegen SHA-256 `bb25ab68cbf99e401990eb28487629c5b243eef3fbfa3530b766a791c06af7b6`. Er entpackt es lokal in `.tools`. Mit `-Destination C:\KR` lässt sich ein kurzer Zielpfad wählen.

Für einen Offline-Build das entpackte Verzeichnis direkt per `-KrHome` übergeben oder `$env:KR_HOME` darauf setzen. Darin liegen `dist`, `runtime` und `toolchain` nebeneinander. Danach läuft der Build ohne Plugin, Konto oder Schlüssel.

## 2. Kompilieren

```powershell
./build.ps1 -Test
./build/Windows/START_GENESIS_FLIGHT.cmd
```

Das Skript kopiert die KR-Quellen in einen isolierten Arbeitsordner. Es übersetzt die HLSL-Quelle und das Direct3D-Modul, ruft die KR-CLI auf und stellt die Spieldaten neben die ausführbare Datei. Das startfähige Verzeichnis ist `build/Windows`. Es enthält das Spiel, SDL3.dll, libiconv-2.dll, GenesisDXR.dll, Assets, Dokumentation und Startprofile.

Für einen Rechner ohne MSVC oder DXC lässt sich das Spiel mit OpenGL kompilieren.

```powershell
./build.ps1 -WithoutDXR -Test
./build/OpenGL/START_GENESIS_FLIGHT.cmd
```

Die Arbeitsverzeichnisse `build/work-*` enthalten Buildprotokolle und Zwischenprodukte. Sie können nach dem Build entfernt werden. Persönliche Spielstände liegen dagegen in `saves` im jeweiligen Spielverzeichnis.

## 3. Prüfen

`-Test` führt Versions-, Simulations-, Musik-, Effekt- und virtuelle Gamepad-Tests aus. `-GraphicsTest` schließt diese ein und prüft zusätzlich Fenster und Shader, Navigation, Pathtracing, Rauschen, Schiffsansichten und eine gespeicherte Route. Der Testflug verwendet eine eigene Datei. Testbilder landen im Buildverzeichnis.

```powershell
./build.ps1 -GraphicsTest
./build/Windows/START_GENESIS_FLIGHT.cmd --smoke --gl-only --path-live
./build/Windows/START_GENESIS_FLIGHT.cmd --smoke --dxr
```

Der letzte Aufruf verlangt DXR-Hardware. Bei fehlender Unterstützung den OpenGL-Test nutzen. Bei Shaderfehlern zuerst den Grafiktreiber und die gemeldete OpenGL-Version prüfen. Bei Problemen mit der KR-Kompilierung das Protokoll im jeweiligen `KR_BUILD` lesen.

## 4. Handbuch neu erzeugen

Die PDF liegt bereits im Repository. Nur für eine Neugenerierung werden Python 3.12, ReportLab, Pillow und die Windows-Schriften von Segoe UI benötigt.

```powershell
py -3.12 -m pip install reportlab pillow
py -3.12 scripts/build_handbuch17.py
```

Die Vorlage verwendet die Bilder in `scripts/manual17` und schreibt `docs/Spielanleitung_V17.pdf`.
