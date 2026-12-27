# Planetera-Konsolentest

Im Quellverzeichnis mit PowerShell 7 und einem auf das KR-Stammverzeichnis gesetzten KR_HOME ausführen.

```powershell
$tc = "$env:KR_HOME/toolchain"
$env:Path = "$tc/bin;$env:Path"
& "$tc/bin/g++.exe" -std=c++20 "-I$tc/include" -Isrc tests/console18.cpp -o console18.exe "$tc/bin/SDL3.dll" -static-libstdc++ -static-libgcc
if ($LASTEXITCODE) { throw 'Build failed' }
& ./console18.exe
if ($LASTEXITCODE) { throw 'Test failed' }
```

Der Konsolentest verwendet die integrierten Header für Handelsregeln, Bedienung und Gamepad-Belegung. Er verarbeitet synthetische SDL-Tasten- und Mausereignisse, einschließlich 150 % Mauskoordinatenskalierung. Er prüft Käufe, Verkauf, blockierte Tastenwiederholungen, Auftragsannahme, Auswahl der Warenmenge, Rücknahme des Abbruchdialogs, Navigation zu Ursprung und Ziel, Abgabe und Schutz vor mehrfacher Prämie.

Für die Größen 1024 × 576, 1280 × 720, 1366 × 768 und 1920 × 1080 verifizieren Prüfaufrufe die Zeichenkoordinaten und den freien Bereich für die Modellansicht. Eine vereinfachte Schriftmessung ersetzt im Test das Treiberrendering. Der Test öffnet kein Fenster und prüft keine echte Controller-Hardware.
