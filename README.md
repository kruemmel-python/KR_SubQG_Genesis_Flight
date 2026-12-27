# KR SubQG Genesis Flight V17

**Weltraumflug für Windows x64** · KR Unified Language · C++20 · Rust · SDL3 · OpenGL · DirectX Raytracing

![ORION im Fotomodus](scripts/manual17/orion-photo.png)

Fliege mit der ARC zur ersten Forschungsmission, entdecke Planetensysteme und rüste in der Werft bis zu vier eigene Schiffe aus. Die Simulation verbindet ein dynamisches SubQG-Feld mit Raumflug, Planetendynamik und der Entstehung neuer Galaxien.

[Spielanleitung mit 34 Seiten](docs/Spielanleitung_V17.pdf) · [Build und Tests](docs/BUILD.md) · [Architektur](docs/ARCHITECTURE.md) · [Mitwirken](CONTRIBUTING.md)

## Aus dem Quellcode starten

Du brauchst Windows x64, PowerShell 7.2 oder neuer und das [Windows-Paket des KR Compilers](https://github.com/kruemmel-python/KR-Compiler-IDE/releases/tag/v4.3.2). Für den vollständigen Build kommen die C++-Buildtools von Visual Studio, das Windows SDK und DXC hinzu.

```powershell
git clone https://github.com/kruemmel-python/KR_SubQG_Genesis_Flight.git
Set-Location KR_SubQG_Genesis_Flight
$env:KR_HOME = ./scripts/install-kr.ps1
./build.ps1 -Test
./build/Windows/START_GENESIS_FLIGHT.cmd
```

Der optionale Installer lädt den Compiler aus dem verlinkten GitHub-Release und prüft die SHA-256-Summe. Mit einem vorhandenen Compiler genügt es, `KR_HOME` auf dessen entpacktes Stammverzeichnis zu setzen. Für den OpenGL-Build ohne DirectX-Modul nutze `./build.ps1 -WithoutDXR -Test` und starte aus `build/OpenGL`.

## Im Cockpit

| Aufgabe | Bedienung |
| --- | --- |
| Neues Universum starten | 1 im Hauptmenü |
| Ersten Forschungsauftrag auswählen | H, Enter, H |
| Zum Ziel springen und scannen | N, dann viermal B in Reichweite |
| Karte und Werft | M und Y |
| Gegner anfliegen, erfassen und feuern | 3, L, K und bei Freigabe 1 |
| Grafikqualität und Hilfe | F1 und F10 |
| Live-Pathtracing und Fotomodus | F11 und F7 |
| Speichern und Laden | F5 und F9 |
| Musik auswählen | Punkt |

| Zielanflug | Werft |
| --- | --- |
| ![Anflug auf UMBRA-III](scripts/manual17/b30.png) | ![Schiffswerft](scripts/manual17/b13.png) |

Das Spiel lädt Modelle, Materialien, sechs Musiktitel und 26 Effekte lokal aus `assets/exported`. Für den Spielbetrieb sind weder Netzwerkzugang noch externe Dienste nötig.

## Lizenz

Siehe [GPL-3.0](LICENSE) für den Spielcode und [Hinweise zu Bibliotheken und Medien](docs/CREDITS.md).
