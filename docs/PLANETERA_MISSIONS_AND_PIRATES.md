# Aufträge und Piraten

Registriere mindestens zwei Standorte. Das lokale Brett berücksichtigt den Überschuss am Start und das Defizit am Ziel. Mehrere Angebote können dieselbe Ware betreffen. Vergleiche Prämie, Einkauf und Flugrisiko vor der Annahme.

| Typ | Zusätzliche Bedingung |
| --- | --- |
| Lieferung | Jede Ware im Überschuss mit Bedarf am Ziel |
| Beschaffung | Verbrauchs- oder Produktionsmaterial aus Rohstoffen und Industrie |
| Versorgung | Wasser, Getreide, Rationen, Trinkwasser oder Medikamente |
| Produktion | Eingangsware eines Betriebs am Ziel |
| Handelsroute | Verkaufskurs am Ziel liegt über dem Einkauf am Start |
| Geleitschutz | Vor der Abgabe auf der Strecke vom Start zum Ziel einen Korsaren besiegen |

![Angenommener Geleitschutz](screenshots/12.jpg)

Der Generator bevorzugt hohe Fehlmengen. Der feste Seed, die beiden IDs, Ware, Typ und Takt lösen die Auswahl reproduzierbar auf. Er begrenzt die Menge auf vier Stück, tatsächlichen Überschuss, Bedarf und Platz im kleinsten Schiff. Maximal zwölf aktive Aufträge sind erlaubt. Offene Angebote gelten bis zum Beginn des dritten Folgetakts. Angenommene Aufträge bleiben bestehen. Die stabile Nummer und der Status werden gespeichert. Die Prämie in CR beträgt zweimal Basiswert der Lieferung plus 30, Streckenrisiko und abgerundete Distanz durch 100 (höchstens 180 Distanzbonus). Geleitschutz bringt 100 zusätzlich.

Ein Auftrag reserviert keine Ware. Die Abgabe prüft Standort, Status, Fracht, freien Marktbestand, Schutz und Creditlimit gemeinsam. Nur bei Erfolg wechselt die Gesamtmenge den Besitzer und die Prämie wird einmal ausgezahlt. Ein Einzelverkauf zählt dafür nicht. X zweimal bricht einen Auftrag ohne Auszahlung ab. Du behältst die Ladung.

## Überfall

Der letzte nahe Hafen und der registrierte Zielhafen bestimmen die Route. Der Grundwert beträgt 5 Prozentpunkte im gleichen System und 21 sonst, dazu 0 bis 27 aus der gerichteten Route und 8 bei Zielprofil Außenposten. Der Frachtbasiswert erhöht das Risiko um einen Punkt je volle 60 CR, höchstens 25. Die normale Obergrenze ist 80 Prozent. Ohne Fracht oder auf einer Reise zum selben Hafen ist die gewöhnliche Gefahr null. Das Brett zeigt den Streckenwert. Das HUD berücksichtigt die aktuelle Ladung. Eine offene Schutzverpflichtung erzwingt auf ihrer Route einen Überfall. Während der 60 Sekunden Erholung wartet diese Route, andere Reisen sind sicher. Seed, Reisezahl und IDs entscheiden den Wurf. Ein Überfall wird beim Stationssprung ausgelöst. Es gibt keine zufällige Piratenflotte im freien Raum.

![Kontakt im Anflug](screenshots/final2.jpg)

Der Gegner beginnt 84 u entfernt mit zwei Sekunden Feuerverzögerung. Die Wespe hat 51 Hülle, 19 Schild und bis zu 47 u/s. Die Bastion hat 118 Hülle, 52 Schild und bis zu 31 u/s. L erfasst, K feuert und 1 startet nach Zielbindung eine Rakete. Nutze Schub zum Ausweichen. Bei 200 u Abstand endet der Kontakt als Flucht. Ein ungesicherter Schutzauftrag dieser Route scheitert, die Fracht bleibt erhalten. Während der Begegnung sind Sprünge und Terminalzugriff gesperrt. Nach dem Kampf erneut N drücken. Die Abschussprämie des Kampfsystems ist unabhängig von der Übergabe.

![Übergabe am Ziel](screenshots/final3.jpg)

Auf der Karte steht P für den Hafen, A für den Ausgangspunkt und Z für das Ziel aktiver Transporte. Die Anzeige am ausgewählten Ort enthält den Kurstakt. Die Karte fragt die Weltwirtschaft direkt ab. Es gibt keine entfernungsbedingte Verzögerung.
