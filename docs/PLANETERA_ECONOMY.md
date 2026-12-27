# Planetera · Wirtschaft 1

## Vom Himmelskörper zum Markt

Für Standorte gilt die Objekt-ID der Simulation. Planetera vergibt dafür keine zweite ID. Ein erzeugter oder in der Karte betrachteter Körper muss noch keinen Markt besitzen. Ein erfolgreicher Körperscan schaltet den Standort frei. Die Registrierung übernimmt die aktuelle Wirtschaftszeit, die Körper- und Systemkennung, den Namen und das Profil. Eine zweite Anmeldung derselben ID wird ohne Bestandsänderung abgewiesen. Die Spielwelt führt auch die neuen Planeten als Körper. Beim Wechsel der Renderregion bleibt ihre Markttabelle erhalten. Die orbitalen Anlagen und ihre Produktion sind eigenständige Spielregeln.

Die Flotte verfügt über persönliche Frachträume. Die ARC fasst 36 FE, LYNX 14, ATLAS 80 und ORION 144. Der belegte Platz ist die Summe der Stückzahlen mal Platzbedarf aus dem [Katalog](PLANETERA_GOODS_AND_PRODUCTION.md). Der Schiffswechsel ändert nur den aktiven Frachtraum. Ein planetarer Privatbestand und Auswirkungen der Beladung auf die Flugphysik sind nicht vorgesehen. Markt und Schiff sind getrennte Lager.

## Standorte und Anfangszustand

| Profil | Regel | Einrichtung |
|---|---|---|
| Agrarwelt | TERRAN-I | Orbitalhafen |
| Industrie | ARID-II | Orbitalhafen |
| Forschung | AETHER-IV | Orbitalhafen |
| Bergbau | Gesteinswelten | Förderring |
| Eisförderung | Eiswelten | Förderring |
| Gasförderung | Gasriesen | Förderring |
| Außenposten | Mond oder neu gebildete Planeten mit ID-Präfix PL-GAL- | Automatikterminal mit Kristallförderung |

Bei weiteren Körperarten entscheidet ein stabiler, mit dem Welt-Seed initialisierter 32-Bit-Schlüssel der ID modulo sieben. Das Modell nutzt bewusst profilgebundene Sollbestände. Eigene Produkte erhalten 20, Vorprodukte 46, Verbrauchsgüter 32 und übrige Güter 14. Bei mehreren Rollen gilt die erste. Produzenten starten mit 52 Stück, übrige Güter mit der Hälfte des Solls. Pro Ware kommen 0 bis 6 Einheiten abhängig von Seed, ID und Warenkennung hinzu. Es gibt keinen gemeinsam fortschreitenden Zufallsstrom und keinen Einfluss durch die Zeichenreihenfolge des Renderers.

## Wirtschaftszeit

Ein Takt dauert 30 Sekunden zugeführter Simulationszeit. Ein großer Sprung der kosmischen Zeit multipliziert diese Sekunden nicht. Ein Aufruf von `advance` bearbeitet maximal zwei ausstehende Takte in Reihenfolge. Überhang bleibt als Sekundenwert erhalten, gedeckelt auf 30 Millionen Sekunden. Für extreme synthetische Eingaben oberhalb dieses Puffers wird der Rest verworfen. Innerhalb des Puffers gibt es keine approximierte Sammelrechnung. Bei maximal 256 Märkten umfassen die Daten jeweils 18 Warensätze, unabhängig vom Renderpool. Modellobergrenze sind eine Billion Takte.

1. Grundverbrauch abbuchen, mindestens bis null.
2. Produktionslinien in Katalogreihenfolge ausführen.
3. Vorläufige Preise für die NPC-Entscheidung berechnen.
4. Fällige Frachten zustellen und neue Verbindungen disponieren.
5. Die bis zum nächsten Takt gültigen Spielerpreise berechnen und die Differenz zur vorigen Spielerquote speichern.
6. Abgelaufene Angebote entfernen und Nachschub an Aufträgen erzeugen.

### Preise und Handel

Als Bestandsfaktor in Prozent gilt

```
Zuschlag = -10 bei eigener Produktion, sonst +10 bei Soll über 15, sonst 0
Faktor = begrenze(150 - abrunden(50 × Bestand / Soll) + Zuschlag, 50, 180)
Kauf = Maximum(2, abrunden((Basis × Faktor + 50) / 100))
Verkauf = Maximum(1, abrunden(9 × Kauf / 10))
```

Der Kaufpreis wird auf ganze Credits kaufmännisch gerundet. Der Verkaufspreis wird abgerundet. Die Handelsspanne verhindert Gewinn durch sofortigen Rückverkauf. Handel und Missionsabgabe verändern die Stückzahlen direkt. Die Preisberechnung wartet bis zum nächsten Takt. Ein angezeigter Fernkurs ist eine synchron geführte Taktquote mit dem Aktualisierungsstand des Marktes. Bis zur Ankunft kann sich der Preis ändern. Vor der Buchung werden Standort, Reichweite, Schiff, gültige Ware, positive Menge, Bestände, Platz und Geld geprüft. Der Creditrahmen für Handelsbuchungen beträgt 0 bis 1.000.000.000. Eine fehlgeschlagene Buchung verändert keine Konten. Auftrag und Marktverkauf sind getrennte Vorgänge.

## NPC-Transport

Es gibt bis zu acht abstrakte Charterflüge gleichzeitig und höchstens einen je Ausgangsort. Bei über acht Märkten kommt je Takt eine von drei deterministischen Gruppen für den Versand infrage. Die Prüfung folgt der sortierten Standort-ID. Die Reihenfolge bevorzugt unter Auslastung frühe IDs. Der Versand benötigt mehr als vier Einheiten Überschuss über Soll. Zur Wahl steht die größte positive Marge aus Zielverkauf minus Quellkauf, sofern am Ziel auch nach vorgemerkten Eingängen Bedarf besteht. Bei gleicher Marge entscheiden Katalogreihenfolge und Standort-ID. Je Flug stehen 120 CR Einkaufsbudget und vier Stück Platz zur Verfügung. Dies ist ein Charterbudget je Fahrt, keine dauerhafte Simulation privater NPC-Vermögen.

Beim Start sinkt der Quellbestand. Im selben System ist die Ware einen Takt unterwegs, sonst zwei. Erst bei Ankunft steigt der Zielbestand. Reicht der Lagerplatz nicht, wartet die Fracht einen weiteren Takt. Die Preise einer angefangenen Spielerlieferung werden dadurch nicht garantiert. Die Charter bewegen sich ausschließlich in den Wirtschaftsdaten.

## Auftragsregeln

Der Generator prüft registrierte Standorte mit positivem Quellüberschuss und Zieldefizit. Je Quellort und Typ existiert höchstens ein offenes Angebot oder ein aktiver Auftrag. Bei Neuregistrierung werden die neuen Verbindungen sofort geprüft. Später betrachtet der Generator rotierend bis zu drei Ziele pro Start und Takt. Über zwölf Standorten ist ein Drittel der Ausgangsorte pro Takt an der Reihe. Die Auswahl bevorzugt Defizite mit einem stabilen, zeitabhängigen Zusatzwert. Die Menge beträgt höchstens vier Stück und passt selbst in eine leere LYNX. Offene Angebote gelten drei Takte. Maximal zwölf angenommene Aufträge bleiben ohne Zeitlimit aktiv.

Lieferungen verwenden beliebige passende Güter, Beschaffungen industrielle und rohe Bedarfswaren, Versorgung die letzte Kataloggruppe oder Wasser. Produktionsaufträge benötigen einen Rezeptinput, Handelsrouten eine positive Marge. Geleitschutz erfordert zusätzlich den Sieg auf der Route. Alle beginnen am Überschussstandort. Der Spieler beschafft die Ware selbst. Es wird keine Fracht reserviert. Erst die explizite Abgabe am Ziel nimmt die Waren aus dem aktiven Schiff, erhöht den Marktbestand und vergütet die Lieferung einmalig. Die Vergütung umfasst den Warenwert. Ein zusätzlicher Verkauf derselben Stücke ist ausgeschlossen.

Die Gesamtgutschrift entspricht dem doppelten Basiswert der Menge plus 30, dem Risikowert und dem abgerundeten Abstand der Systemzentren geteilt durch 100 bis maximal 180. Geleitschutz bringt 100 zusätzlich. Im selben System fällt kein Entfernungszuschlag an. Der Risikowert ist 5 bei gleichem oder 21 bei unterschiedlichem System plus 0 bis 27 aus dem gerichteten Routenschlüssel und weiteren 8 bei Außenposten als Ziel.

## Speicherung und Sprachwahl

Die Wirtschaft wird als Unterabschnitt des Spielstands gespeichert. Der Block mit Modellnummer, Länge und FNV-1a-Prüfsumme umfasst Zeit und Überhang, Seed, registrierte Marktstände und ihre Quotes, letzte Produktionsmengen und Ereignisse, Frachten je Schiff, laufende NPC-Lieferungen sowie Aufträge einschließlich Status. Abgeleitete Daten werden aus Katalog und Profil rekonstruiert. Die Prüfsumme dient der Erkennung zufälliger Dateischäden. Für den Import gelten Aufwandsschranken von 32 MiB und 200.000 Auftragsdatensätzen. Fehler bei der Dekodierung verwerfen den neuen Kandidaten.

Das Spiel verwaltet seine Welt, die Flotte und SDL-Ereignisse in C++20. Planetera nutzt diese Laufzeit direkt und behält die bestehenden Rust-Funktionen des KR-Projekts. Zusätzliche Go-Dienste oder Python im Spielerprozess würden Datentransfers und Auslieferung verkomplizieren. Python wird für Vergleichstests und die Asset-Werkzeuge verwendet. Die Referenzvergleiche und ihre Grenzen stehen im [Hanse-Mapping](HANSE_TO_PLANETERA_MAPPING.md).
