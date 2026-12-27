# Aufbau von Genesis Flight V19

## Karriere und Wirtschaft

Die Karriere in `src/merc19.hpp` verwaltet Ruf, Auftragsphasen, Waffenstufen und die Migration des Spielstands. `src/ports18.hpp` steuert die Übergänge zwischen Vorhut, Hauptziel und Belohnung. `src/planetera.hpp` verwaltet Märkte, Handelsaufträge und Fracht. Der automatisierte Pilot in `src/balance19.hpp` nutzt die reguläre Flugphysik und Kampfsimulation. Siehe [Prüfbericht](KARRIERE.md).

## Einstieg und Simulation

`src/main.kr` ist der gemeinsame Einstieg für KR, C++20 und Rust. Der KR Compiler erzeugt die Übersetzungseinheit, baut den Rust-Anteil mit Cargo und verlinkt das Windows-Programm. `kr-gui-target.txt` wählt das grafische Ziel.

Die Flugphysik läuft in festen Schritten von 1/60 s. Jeder vierte Schritt aktualisiert den SubQG-Graphen. Die kosmische Zeitskala beeinflusst die Entwicklung der Himmelskörper. In Oberflächennähe wird sie begrenzt.

| Bereich | Einstieg | Verantwortung |
| --- | --- | --- |
| Welt | `src/gameplay_v7.hpp`, `src/evolution_v8.hpp` | Aufträge, Gegner, Sektoren, Entwicklungsstufen und Ereignisse |
| Flug | `src/flight14.hpp`, `src/dock17.hpp` | Gefahren, sichere Anflüge und Patrouillen |
| Werft | `src/yard17.hpp`, `src/yard_ui17.hpp` | Ausrüstung, Steckplätze, Preise und Hangar |
| Kampf | `src/combat17.hpp`, `src/target_hud17.hpp` | Sichtlinie, Geschosse, Schaden, Zielerfassung |
| Eingabe | `src/gamepad17.hpp`, `src/ui_font_v9.hpp` | SDL-Ereignisse, Analogachsen und Text |
| Audio | `src/sound17.hpp`, `src/music17.hpp`, `src/music_ui17.hpp` | Stereomix, Überblendungen, Bordradio |

## Grafik

Die Standardansicht nutzt OpenGL mit den Shadern in `src/shaders.hpp`. `src/mesh_rays.hpp` verwaltet die Geometrie für Strahlabfragen. Beleuchtung und Pfadverfolgung liegen in `src/pbr.glsl.hpp` und `src/path.glsl.hpp`.

Für DirectX kombiniert `scripts/build_dxr.ps1` die gemeinsamen Shaderabschnitte mit `dxr/query.hlsl`. DXC erzeugt den Shader-Header. Der C++-Backendcode in `dxr/backend.cpp` und `dxr/device.hpp` wird zur GenesisDXR.dll. Bei Änderungen am gemeinsamen Shader beide Backends testen.

`src/render_bridge.hpp` lädt die Bibliothek zur Laufzeit. `src/photo.hpp` sammelt die Bildstichproben. Mit `--gl-only` wird der OpenGL-Pfad gewählt, mit `--dxr` wird das DXR-Backend ausdrücklich verlangt.

## Daten und Tests

Die ausführbare Datei sucht die Assets in ihrem Spielverzeichnis. Spielstände, Musikoptionen und Effektlautstärke liegen unter `saves`, Bilder unter `photos`. Der V19-Spielstand enthält Simulation, Reiseziele, Flotte, Credits und Ausrüstung. Die Ladefunktion prüft die Daten vor der Übernahme in die laufende Welt.

Die Prüfungen sind in die ausführbare Datei eingebunden. Fachtests stehen unter anderem in `src/combat_tests17.hpp`, `src/yard_test17.hpp`, `src/map_test.hpp` und `src/route14.hpp`. Die [Buildanleitung](BUILD.md) beschreibt den Aufruf.
