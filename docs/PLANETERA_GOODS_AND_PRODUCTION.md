# Waren und Produktionsketten

Planetera, Modell und Katalog 1. Regeln in `src/planetera.hpp`, Felder `goods`, `lines`, `initial`. Die Reihenfolge ist Teil des Speicherformats. CR sind Credits, FE sind belegte Frachteinheiten je Stück. Der Bestand jedes Standorts ist auf 240 Stück **pro Ware** beschränkt.

| Index und ID | Anzeige | Kategorie | CR | FE | Modell | Betrieb und Rezept je 30 s |
|---|---|---|---:|---:|---|---|
| 0 ice | Eis | Rohstoff | 5 | 2 | Erz | Eisförderung gewinnt 6 |
| 1 water | Wasser | Rohstoff | 8 | 1 | Tank | Eisförderung wandelt 3 Eis in 4 Wasser |
| 2 ore | Eisenerz | Rohstoff | 10 | 2 | Erz | Bergbau gewinnt 6 |
| 3 copper | Kupfererz | Rohstoff | 14 | 2 | Erz | Bergbau gewinnt 5 |
| 4 crystal | Kristalle | Rohstoff | 25 | 1 | Erz | Bergbau und Außenposten gewinnen jeweils 3 |
| 5 gas | Prozessgas | Rohstoff | 12 | 2 | Tank | Gasförderung gewinnt 7 |
| 6 bio | Biomasse | Rohstoff | 9 | 1 | Erz | Agrarwelt gewinnt 5 |
| 7 cell | Energiezellen | Industrie | 21 | 1 | Tank | Gasförderung verarbeitet 3 Prozessgas zu 5 Zellen |
| 8 bar | Metallbarren | Industrie | 28 | 2 | Technik | Industrie verarbeitet 3 Eisenerz und 1 Energiezelle zu 4 Barren |
| 9 circuit | Elektronik | Industrie | 49 | 1 | Technik | Forschung verarbeitet 2 Kupfererz und 1 Kristall zu 3 Elektronik |
| 10 machine | Maschinenteile | Industrie | 66 | 3 | Technik | Industrie verarbeitet 2 Metallbarren und 1 Elektronik zu 3 Teilen |
| 11 spare | Ersatzteile | Industrie | 44 | 2 | Technik | Industrie verarbeitet 1 Metallbarren und 1 Energiezelle zu 3 Ersatzteilen |
| 12 medical | Medizintechnik | Industrie | 108 | 2 | Technik | Forschung verarbeitet 1 Elektronik und 1 Maschinenteil zu 2 Geräten |
| 13 plate | Rumpfplatten | Industrie | 56 | 3 | Technik | Industrie verarbeitet 2 Metallbarren und 1 Ersatzteil zu 3 Platten |
| 14 grain | Getreide | Versorgung | 7 | 1 | Versorgung | Agrarwelt gewinnt 6 |
| 15 food | Rationen | Versorgung | 14 | 1 | Versorgung | Agrarwelt verarbeitet 2 Getreide und 1 Wasser zu 5 Rationen |
| 16 drink | Trinkwasser | Versorgung | 13 | 1 | Versorgung | Eisförderung wandelt 2 Wasser in 4 Trinkwasser |
| 17 med | Medikamente | Versorgung | 38 | 1 | Versorgung | Forschung verarbeitet 2 Biomasse und 1 Medizintechnik zu 4 Medikamenten |

Die Modellgruppen sind `cargo_ore`, `cargo_gas`, `cargo_tech` und `cargo_food`. Der Markt bildet Versorgungs- und Industriegüter als Handelsware ab. Rumpfplatten sind dabei Ware für die Industrie. Die Schiffswerft verwendet weiterhin ihre eigenen Ausrüstungsplätze.

## Ablauf

Jeder registrierte Standort entnimmt zunächst je ein Stück Energiezellen, Maschinenteile, Ersatzteile, Rumpfplatten, Rationen, Trinkwasser und Medikamente, soweit vorhanden. Anschließend arbeiten nur die Linien des jeweiligen Profils in Tabellenreihenfolge. Pro Takt gibt es höchstens einen Durchlauf je Linie. Es gibt keine Aufwertung oder freie Auswahl der Betriebe. Input und Platz für die **gesamte** Ausgabe sind vor jeder Verarbeitung erforderlich. Fehlender Input lässt den Rest unverändert. Frisch erzeugte Waren können nachfolgende Linien sofort nutzen.

Beispiel für einen Versorgungsengpass auf ARID-II. Bei leerem Lager reichen 3 Eisenerz und 1 Energiezelle noch nicht aus, da der Standort zunächst eine Energiezelle benötigt. Mit 3 Eisenerz und 2 Zellen kann die Schmelze laufen. Ob die 4 Barren im Lager verbleiben, hängt von den Inputs der nachfolgenden Linien ab. Auch NPCs können in diesem Takt Material abholen.

Die Einheiten sind handelbare Pakete. Die Rezepte bilden Spielwerte ab, keine physikalische Massenerhaltung oder Industrievorhersage. Die Rohstoffgewinnung benötigt keine Vorprodukte. Der pro Takt begrenzte Ertrag stoppt bei vollem Lager.
