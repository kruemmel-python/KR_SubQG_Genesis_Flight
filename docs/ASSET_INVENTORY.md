# Planetera · Modelle und Laufzeitkosten

[Karriereprüfung, Aufstiegszeiten und Messdaten](KARRIERE.md)

## Modellübersicht

Jede Zeile bezeichnet ein in Blender 5.3.1 erstelltes Modell. Im Entwicklerpaket liegen die bearbeitbaren Szenen unter `assets/blender/<Name>.blend`. Das Spiel liest `assets/exported/<Name>.obj` mit der gleichnamigen MTL-Datei. Ein Klick auf eine Modellansicht öffnet die Vorschau. Die Bilder stammen aus Blender. Die Aufnahmen der Spielgrafik sind im Testbericht dokumentiert.

| Ansicht | Name | Dreiecke nah / fern | Radius in u | Materialgruppen nah | Erkennung und Funktion |
| --- | --- | ---: | ---: | ---: | --- |
| [Ringhafen](planetera_art/trade_hub_three_quarter.png) | trade_hub | 5.864 / 684 | 8 | 8 | Umlaufende Hangars, radiale Brücken, türkisfarbene Segmente und ein zentraler Turm |
| [Förderanlage](planetera_art/trade_rig_three_quarter.png) | trade_rig | 3.336 / 412 | 7 | 9 | Vier vertikale Tanks, orangefarbene Verladeausleger und Warnleuchten |
| [Außenposten](planetera_art/trade_post_three_quarter.png) | trade_post | 2.204 / 264 | 5 | 9 | Kompakter Mast mit zwei Solarflächen und Drucktanks |
| [Jäger](planetera_art/pirate_wasp_three_quarter.png) | pirate_wasp | 1.912 | 3,8 | 10 | Sichelflügel mit vorgezogenen Spitzen, zwei Kanonen und heiße Düsen |
| [Schwerer Pirat](planetera_art/pirate_barge_three_quarter.png) | pirate_barge | 2.152 | 5,4 | 7 | Gepanzerte Doppelzange, Kühllamellen, rückseitige Flossen und Doppelgeschütze |
| [Rohstoff](planetera_art/cargo_ore_three_quarter.png) | cargo_ore | 916 | 1 | 4 | Offener Ockerbehälter mit facettiertem Erz |
| [Technik](planetera_art/cargo_tech_three_quarter.png) | cargo_tech | 924 | 1 | 5 | Blaue Gerätebox mit fünf leuchtenden Kühlrippen |
| [Versorgung](planetera_art/cargo_food_three_quarter.png) | cargo_food | 688 | 1 | 4 | Grün-weiße Kiste mit erhabenem Keimlingszeichen |
| [Energie](planetera_art/cargo_gas_three_quarter.png) | cargo_gas | 728 | 1 | 7 | Doppelzylinder mit Spannbändern, Druckanzeige und Ventilen |

![Handelsstation und leuchtender Einflug](planetera_art/trade_hub_front.png)

## Gestaltung und Geometrie

Die V17-Vergleichsmodelle spaceship, enemy_interceptor, enemy_heavy und research_station umfassen 8.944, 7.912, 11.468 und 7.240 exportierte Dreiecke. Planetera übernimmt deren keramische Verkleidungen, Graphit, farbige Funktionsflächen und leuchtende Markierungen. Piraten tragen Aubergine und Gelb. Der Anflug ist an einer cyanfarbenen Torumrandung mit Vorfeld und Richtungspfeil erkennbar.

Die OBJ-Dateien verwenden Y als Hochachse, Piratennasen zeigen auf −Z und die Hafeneinfahrten auf +Z. Blender erzeugt die Geometrie in endgültiger Größe. Die Mesh-Transformationen stehen auf Identität. Stationen tragen den Blender-Hilfspunkt `DockApproach`, Piraten je zwei `Muzzle`- und `Drive`-Punkte. [Koordinaten, Radien und Materialnamen](planetera_art/models.json) liegen zusätzlich in Spielachsen vor. Die Hilfspunkte dienen der Bearbeitung. Der Spielcode verwendet die vorhandenen Waffen- und Kollisionsregeln.

Die Kollisionsradien der Piraten und Stationen beschreiben konservative Kugeln. Die Station wird über die Interaktionsdistanz angesprochen. Ihr Tor ist kein durchfliegbarer Tunnel. Frachtstücke sind reine Modellvorschauen. Die Schiffsmodelle übernehmen Orientierung und Bewegung der KI. Eine Skelettanimation ist dafür nicht erforderlich.

## Materialien und Ladepfad

Der Loader in `src/main.kr` gruppiert Dreiecke nach `usemtl` und sucht die MTL-Datei neben dem OBJ. Alle Namen sind einteilig. Die Flächen verwenden positive Indizes und explizite Normalen im Format `v//vn`. Das Material liefert Farbe über Kd, Glanz über Ks, Emission über Ke, Rauheit über Pr und Metallanteil über Pm. Die sichtbaren Markierungen sind Geometrie. Zusätzliche Bildtexturen, externe URLs und Laufzeit-Plugins entfallen. `src/mesh_rays.hpp` übernimmt Materialparameter in die Strahlenszene. Die Warenanzeige nutzt den separaten Mesh-Viewport der Bedienoberfläche.

## Budgets und Prüfungen

* Die zwölf OBJ/MTL-Paare belegen zusammen 1.168.500 Byte. Alle Detailstufen ergeben zusammen 20.084 Dreiecke. Das ist der Bestand der Ressourcen und keine Messung der gleichzeitig sichtbaren Geometrie.
* Bis einschließlich 170 u Kameradistanz erscheint die detaillierte Station. Darüber bis 950 u kommt ihr Modell mit dem Suffix `_lod` zum Einsatz. Dahinter entfällt die Darstellung. Die drei Fernmodelle benötigen zusammen 1.360 statt 11.404 Dreiecke. Die Anflugentfernung und die Wirtschaft bleiben davon unabhängig.
* Die [OBJ-Prüfung](planetera_art/audit.txt) überprüfte alle zwölf Ausgaben auf gültige Indizes, geschlossene Kanten je Teil, Fläche, endliche Koordinaten, Orientierung der Normalen, Radius und Materialzuordnung. Geschlossene Einzelteile dürfen sich konstruktiv überschneiden. Der Test bescheinigt keine verschweißte Gesamtoberfläche.
* Eine [native Ladeprobe](planetera_art/loader.txt) extrahierte den unveränderten Dateileser aus dem Quellcode und setzte ihn ohne Grafikkontext ein. Alle zwölf OBJ-Dateien wurden eingelesen. Jede Materialgruppe war belegt, die Ersatzgruppe blieb leer. Gemessen wurden 301,672 ms verstrichene Zeit insgesamt bei paralleler Rechnerlast. Die Einzelwerte stehen in Mikrosekunden im Protokoll. Die Messung erfasst weder GPU-Zeiten noch Bilder pro Sekunde.
* Die 36 finalen Workbench-Vorschauen wurden aus drei Ansichten pro Modell in 520 × 390 Pixeln erzeugt und visuell geprüft. Das Blender-Protokoll verzeichnet die letzte gespeicherte Ansicht bei 9,500 s seit Prozessstart. Die tatsächliche Laufzeitmessung im Spiel gehört zum Testbericht.

## Reproduktion

Das lokale KR Blender Studio 1.0.0 wurde über den JSON-RPC-Server aus der Installation auf H: genutzt. Für isolierte Ausgaben kopiert der Treiber die Server- und Worker-Quellen in einen temporären Projektordner. Die Kopie erhält einen eigenen Arbeitsbereich. Die Plugin-Installation bleibt unverändert. Im [MCP-Protokoll](planetera_art/plugin.json) stehen Parameter und Ergebnisse. Die absoluten Jobpfade bezeichnen die lokalen Originalaufrufe und werden für den Export aus dem Entwicklerpaket nicht benötigt.

Der Ablauf begann mit `initialize`, `tools/list` und `new_scene`. `create_mesh` baute die rechte Flügelklinge aus 16 Punkten und 14 Flächen. Nach `inspect_scene` rundete `mesh_modifier` die Kanten. `create_material` belegte die Klinge, `setup_scene` richtete die Szene ein. Nach erneuter Inspektion meldete `validate_mesh` 112 Punkte und 113 Flächen ohne offene oder nichtmannigfaltige Kanten, degenerierte Flächen oder lose Punkte. `export_asset` gab das Bauteil als OBJ aus. `render_preview` erzeugte [Front](planetera_art/Blade_front.png), [Seite](planetera_art/Blade_side.png) und [Schrägansicht](planetera_art/Blade_three_quarter.png).

Die native Szene `WaspBlade.blend` ist im Entwicklerpaket enthalten. Das lokale Blender-Skript bindet dieses Bauteil für beide Flügel ein, spiegelt eine Seite, korrigiert die Normalen und erzeugt die vollständigen Baugruppen, Hilfspunkte, maßstäblichen Detailstufen und PBR-Exporte gemeinsam. Die MCP-Schemata bieten für diese kombinierte Stapeloperation mit gekoppelten Skalierungen und Blender-Empties keinen eigenen Aufruf.

Aus dem Projektstamm in PowerShell mit Blender 5.3, Python 3.12 und g++ im Suchpfad lassen sich die Modelle und Prüfungen neu erzeugen.

```powershell
blender -b --factory-startup --threads 3 --python-exit-code 1 --python scripts/planetera_art.py
py -3.12 scripts/planetera_verify.py
py -3.12 scripts/planetera_loader.py g++.exe
```

Der optionale Aufruf `py -3.12 scripts/planetera_mcp.py H:/KR-Blender-Studio` erzeugt vor dem Blender-Schritt die Flügelquelle und das MCP-Protokoll neu. Er setzt eine funktionierende lokale Studio-Installation voraus. Vor der Neugenerierung eigene Änderungen an den Ausgabedateien sichern.


## Piratenflotte V19

Mit Blender 5.3 im Projektordner erzeugen.

```powershell
blender -b --factory-startup --python-exit-code 1 -P scripts/korsar19.py
python scripts/check_korsar19.py
```

Die fünf Schiffe sind eigene parametrische Konstruktionen. OBJ und MTL sind die Laufzeitdateien. Die Blender-Dateien liegen unter assets/blender. Die GLB-Exporte und Prüfprotokolle stehen unter docs/korsar19. Für geänderte Modelle die Prüfnachweise mit game-dev asset inspect und game-dev asset validate gemäß policy.json erneuern. Nach Änderungen an Waffenanschlüssen das Spiel mit dem neu erzeugten Header kompilieren. Die alten Modelle pirate_wasp und pirate_barge bleiben als Quelldateien erhalten und werden im Flug nicht mehr geladen.
