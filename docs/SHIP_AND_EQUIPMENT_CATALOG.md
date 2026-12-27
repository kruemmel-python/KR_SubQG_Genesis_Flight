# Genesis Flight V17 · Schiffe und Ausrüstung

Alle Abstände, Kräfte, Geschwindigkeiten, Preise und Schadenswerte sind fiktive Spielwerte. Die erste Balance ist vorläufig. Als Vergleich für die Flugwerte dient die bisherige ARC. Maßgeblich für den Katalog und die Montage ist `src/yard17.hpp`.

## Die vier Schiffe

| ID und Klasse | CR | Hülle | Schild | Beschleunigung | Drehung | Masse | Kameradistanz | Kollisionsradius | Magazin je Typ |
|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| arc · ARC, Forschung | Start | 100 | 60 | 100 % | 100 % | 1 | 14 | 3,1 | 10 |
| lynx · LYNX, Jäger | 480 | 72 | 48 | 132 % | 136 % | 0,74 | 11 | 2,7 | 6 |
| atlas · ATLAS, Korvette | 1450 | 190 | 115 | 83 % | 76 % | 1,9 | 21 | 5,1 | 16 |
| orion · ORION, Schlachtschiff | 3200 | 355 | 210 | 59 % | 48 % | 3,6 | 34 | 8,7 | 24 |

Die Masse ist eine beschreibende Klassenangabe. Der Flug verwendet die angegebenen Beschleunigungsfaktoren direkt und teilt den Schub nicht erneut durch die Masse. Die Kameraangabe ist der hintere Abstand bei Nullschub. Die Kollisionskugel ist eine spielerische Näherung. Die Werte für Hülle und Schild gelten vor internen Upgrades und montierten Modulen. Ein neues Schiff kommt mit einem Pulslaser, einem Photonenrohr und vier Photonenraketen. Die Werft zeigt vor dem Kauf den Basisrumpf, danach die tatsächlich montierte Ausrüstung.

## Preise und Wirkung

| ID | Bauteil | Slot | CR | Wirkung |
|---|---|---|---:|---|
| pulse | Pulslaser | L | 95 | 22 Schaden, 4 Energie, 0,20 s, 300 u |
| ion | Schwerer Laser | L | 230 | 52 Schaden, 10 Energie, 0,43 s, 420 u |
| photon | Photonenrohr | R | 130 | 68 Schaden pro Rakete, 0,45 s Erfassung, bis 240 u |
| seeker | Sucher-Rampe | R | 270 | 88 Schaden pro Rakete, 0,70 s Erfassung, bis 330 u |
| flux | Flux-Schild | S | 105 | +35 maximale Schildpunkte |
| prism | Prisma-Schild | S | 300 | +80 maximale Schildpunkte |
| drift | Drift-Booster | B | 85 | +18 % Boostschub |
| nova | Nova-Booster | B | 245 | +38 % Boostschub |
| photon17 | Photonenrakete | Magazin | 16 | Ein Schuss für das Photonenrohr |
| seeker17 | Suchrakete | Magazin | 28 | Ein Schuss für die Sucher-Rampe |
| Service | Reparatur | aktives Schiff | 50 | Füllt Hülle und Schild vollständig auf |

Die Laser feuern als Salve. Der Energiebedarf addiert sich, die langsamste montierte Waffe bestimmt die Pause. Pro interner Waffenstufe steigt der Laserschaden um 40 % des Grundwerts. Die beiden Schilde nutzen dieselbe Bauform in unterschiedlicher Größe. Beide Booster teilen eine Bauform. Mehrere Schild- oder Boostboni addieren sich. Die Zusatzmodule haben keinen eigenen Massenzuschlag. Die internen Upgrades für Hülle, Schild, Waffe und Scanner aus der Stationskonsole gelten für die gesamte Flotte. Das externe Schild erhöht die Kapazität, die normale Regeneration lädt sie nach. Beim Ausbau sinkt eine überschüssige Ladung sofort auf das neue Maximum.

## In der Werft

* 1 bis 7 wählen Schiffe, Laser, Raketen, Schilde, Antrieb, Service oder Montage. Tab schaltet zur nächsten Seite. Auf oder Ab wechselt die Zeile. A und D drehen die Vorschau.
* Links oder Rechts wählt den Platz am aktiven Schiff. Die grüne Anzeige bestätigt die Kompatibilität. Enter fordert den Kauf an. Nochmals Enter bestätigt ihn, Esc bricht ihn ab. Munition geht direkt ins Magazin des aktiven Schiffs.
* Gekaufte Module liegen zunächst im gemeinsamen Lager. E setzt ein vorhandenes Modul in den gewählten Platz ein. Die Vorauswahl bevorzugt freie passende Plätze. Mit Links und Rechts wählst du einen anderen passenden Platz. Ein zweiter Druck auf E bestätigt den Austausch, Esc bricht ihn ab. Das bisherige Modul kommt ins Lager zurück. X baut es aus. Auf der Montageseite kann auch die Eingabetaste das gewählte Teil ausbauen. Ein leerer Waffenslot feuert nicht.
* Auf der Schiffseite aktiviert E ein bereits gekauftes Schiff. Seine montierten Teile, Hülle, Schild, Energie und Munition bleiben beim Wechsel erhalten. Es gibt keinen Verkauf. Bei 99 gelagerten Exemplaren eines Typs stoppt der Zukauf. Der Ausbau bleibt möglich.
* Mit 120 Startcredits kann man bereits Drift oder Flux kaufen. Der erste Scan von TERRAN-I mit M-01 bringt 60 CR für den Scan und 250 CR Auftragsprämie. Abfangjäger und schwere Korvetten bringen 120 bzw. 220 CR. Die ORION ist ein Sparziel für mehrere Aufträge und Patrouillen.

## Anschlusspunkte in Version 1

Lokale Koordinaten in der Reihenfolge X, Y, Z. Der Ursprung liegt im Schiff, Y zeigt nach oben. Die Rotation aller Sockets ist null. Bohrungen weisen nach −Z, die Auslässe des Boosters nach +Z. Zum Waffenursprung kommt der skalierte Versatz (0 / 0,34 / −1,32), zum Booster der skalierte Versatz (0 / 0,34 / 0,92). Bei Paaren steht der erste Index links auf der negativen X-Seite.

| Schiff | Faktor | Laser L | Werfer R | Schild S | Booster B |
|---|---:|---|---|---|---|
| ARC | 1 | −1,8 / 0,47 / 0,90 | 1,8 / 0,47 / 0,90 | 0 / 0,70 / 0,78 | 0 / 0,69 / 1,86 |
| LYNX | 0,85 | −1,2 / 0,26 / 0,1 | 1,2 / 0,26 / 0,1 | entfällt | 0 / 0,37 / 1,55 |
| ATLAS | 1,3 | ±2,4 / 0,65 / −0,6 | 0 / 0,96 / −1,7 | 0 / 1,1 / 1,45 | ±2,4 / 0,65 / 2,7 |
| ORION | 1,8 | ±3,4 / 1,12 / −4,2 | ±3,4 / 1,12 / −0,9 | ±3,4 / 1,12 / 2,3 | ±3,4 / 1,12 / 5,5 |

Der Speicherabschnitt `YARD17 1` enthält aktive Schiffs-ID, Lager, Besitz, Zustände, Munition und pro Socket die Slot- und Modul-ID. Die Reihenfolge und die ID müssen zusammenpassen. Unbekannte IDs, unpassende Module, ungültige Bestandswerte und unvollständige Einträge führen zum Abbruch, bevor der eingelesene Werftzustand übernommen wird. Credits und interne Upgrades stehen im allgemeinen Spielstand.
