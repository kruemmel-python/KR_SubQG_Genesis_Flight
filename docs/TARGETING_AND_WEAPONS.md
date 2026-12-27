# Kampf und Sensoren in Genesis Flight V17

Alle Entfernungen, Zeitkonstanten, Preise und Schadenswerte sind Spielwerte. Eine Einheit u bezeichnet eine Strecke in der Spielwelt. Die Photonenrakete ist eine erfundene Waffe.

## Erstes Gefecht

1. In der Nähe von HELIOS-SQG die Raider suchen oder im Flug mit **4** ein Kopfgeld wählen. **L** wählt einen erreichbaren Gegner. **Z** schaltet die Kontakte in der Reihenfolge ihrer festen Kennungen durch. **U** löst das Ziel.
2. Das obere linke Kampffeld zeigt Namen, Hülle, Schild, Entfernung, Laserbereitschaft und Munition. Die Markierung am Rand hilft, den Gegner mit der eigenen Steuerung ins Bild zu bringen. Das Reiseziel bleibt davon unabhängig.
3. **K** halten oder mit der linken Maustaste eine einzelne Salve abgeben. Bei einem schräg versetzten oder sehr schnellen Gegner selbst nachsteuern. Die Laser berücksichtigen im Feuerwinkel die relative Bewegung über höchstens 0,55 Spielsekunden. Bei zu großem Vorhalt fliegen sie geradeaus.
4. Eine grüne Markierung und „Rakete bereit“ abwarten. **1** startet eine Rakete. **2** wechselt zwischen den montierten Werfertypen und beginnt die Verriegelung erneut. Munition gibt es in der Werft.
5. Mit **F8** im Flug den automatischen Wechsel nach Zielverlust ein- oder ausschalten. Im Fotomodus speichert F8 ein Bild.

## Auswahl und Verlust

Der Rundumsensor erfasst lebende Feindschiffe bis 450 u vom eigenen Schiff. Als Sichtschutz dienen Kugeln für Himmelskörper, Asteroiden und die Station. Das Spiel prüft die Verbindung vom Schiffsmittelpunkt zum Gegner. Partikel, Ringe und andere Gegner gelten für die Erfassung als durchsichtig. Der beste Kontakt minimiert die Summe aus Entfernung und 180 × (1 − Kosinus des Winkels zum Bug). Bei Gleichstand entscheidet die stabile Gegner-ID. Durch Umsortieren der Gegnerliste ändert sich die Auswahl nicht.

Fehlt die Sichtverbindung, überschreitet der Kontakt die Sensorgrenze oder wird er zerstört, endet die Erfassung. Das HUD nennt kurz den Grund. Bei aktivem automatischem Wechsel sucht der Sensor sofort einen Ersatz und startet dessen Verriegelung bei null. Manuelles Lösen setzt die Auswahl auch bei aktivierter Automatik zurück. Die Zielauswahl dreht weder Schiff noch Kamera.

Beim Laden, Andocken und bei der Schnellreise werden laufende Gefechtsobjekte, das Kampfziel und die Verriegelung verworfen. Bevorzugte Werferart und automatische Umschaltung werden im V17-Spielstand gespeichert. Bereits abgefeuerte Munition bleibt verbraucht.

## Laser

| Waffenmodul | Basisschaden | Mindestpause | Energie | Nennreichweite | Geschwindigkeit |
| --- | ---: | ---: | ---: | ---: | ---: |
| Pulslaser | 22 | 0,20 s | 4 | 300 u | 210 u/s |
| Schwerer Laser | 52 | 0,43 s | 10 | 420 u | 260 u/s |

Alle belegten Laserplätze feuern gemeinsam. Der langsamste Laser bestimmt die Mindestpause. Die Salve benötigt die Summe der Energiekosten. Die interne Waffenstufe erhöht den jeweiligen Basisschaden um 40 Prozent pro Stufe. Die Simulation prüft die Freigabe auf festen Zeitschritten. Ein Schuss kann dadurch bis zum nächsten Schritt warten.

Jeder Schuss beginnt an der lokalen Mündung des zugeordneten Moduls. Ein erfasstes Ziel innerhalb von rund 49 Grad zur Bugrichtung wird beim Abschuss anvisiert. Sonst fliegt der Schuss geradeaus. Die Geschwindigkeiten von Schiff und Schuss addieren sich. Die Nennreichweite ergibt sich aus der Flugzeit bei ruhendem Schiff ohne Gravitation. Ein freies Sensorfeld garantiert keinen Treffer. Das Ziel kann ausweichen oder der Schuss kann an einem anderen Hindernis enden.

## Raketen

| Typ | Modell | Schaden | Verriegelung | Startfreigabe | Pause | Flugzeit | Solltempo |
| --- | --- | ---: | ---: | ---: | ---: | ---: | ---: |
| Photon | photon17 | 68 | 0,45 s | bis 240 u | 1,0 s | 3,6 s | 95 u/s |
| Sucher | seeker17 | 88 | 0,70 s | bis 330 u | 1,6 s | 5,5 s | 82 u/s |

Der Werfer braucht die passende Munition und freie Sicht von seinem eigenen Startpunkt. Ist eine Bedingung nicht erfüllt oder sind bereits acht Raketen aktiv, gibt es keinen Start und keinen Verbrauch. Werfer derselben Art wechseln sich ab. Ein Start verbraucht genau eine Rakete des aktiven Schiffs. Der Vorrat der anderen Schiffe bleibt im Hangar.

Die Rakete übernimmt beim Start die Bewegung des Schiffs. Sie dreht ihre Sollrichtung im Spiel mit höchstens 2,9 bzw. 4,8 Radiant pro Simulationssekunde. Die Geschwindigkeit folgt dieser Richtung verzögert. Das sichtbare Modell zeigt in Bewegungsrichtung. Photon ist schneller, der Sucher wendet enger. Das Modell wird bis 420 u Kameraabstand gezeichnet. Der Leuchtschweif folgt dem Heck.

Ein Zielwechsel im Cockpit ändert das Ziel einer bereits gestarteten Rakete nicht. Wird deren Gegner zerstört, verschwindet er oder entfernt er sich über 450 u von der Rakete, fliegt sie mit letzter Sollrichtung weiter. Ein Hindernis stoppt sie auch nach Zielverlust. Bei Ablauf ihrer Flugzeit verschwindet sie.

## Treffer und Grenzen

Die Trefferprüfung verfolgt jedes Flugsegment bis zum ersten Eintritt in eine Kollisionskugel. So kann auch ein schnelles Geschoss ein kleines Ziel zwischen zwei Simulationsschritten treffen. Feindschiffe und der Spieler werden über ihre Geschwindigkeit im letzten Schritt angenähert. Himmelskörper, Station und Asteroiden werden während des einzelnen Segments als ruhend behandelt. Der Stationsradius für Geschosse beträgt 7 u. Flugkörper treffen keine anderen Geschosse. Eigene Schüsse und Raketen prüfen den Spieler nicht als Trefferziel.

Bolzen und Raketen verwenden bei aktiver Gravitation dieselbe Feldabfrage wie die KI. Die Lenkung bleibt eine zusätzliche Spielregel. Die Schadensroutine zieht zuerst Schild, dann Hülle ab. Ein Abschuss gewährt 120 Credits für einen Abfangjäger bzw. 220 für eine schwere Korvette sowie gegebenenfalls die bestehende Auftragsprämie. Raketen verursachen direkten Schaden am ersten getroffenen Gegner. Die Explosion hat keinen zusätzlichen Flächenschaden.

## Nachprüfung

Mit `--selftest` laufen die V17-Prüfungen aus `src/combat_tests17.hpp`. Dazu gehören stabile Ziel-IDs, Reichweite, Sichtschutz, Auslösen und Wechsel der Werfer, Energie, Fehlschuss, Schadenswerte, aktive Raketen, Zielverlust und Kollision bei hoher Geschwindigkeit. Die Laserprüfung variiert die isolierten Integrationsschritte zwischen 1/30, 1/60 und 1/144 Sekunde. Sie ist keine FPS-Messung.

Die vier kontrollierten KI-Duelle verwenden eine leere Testarena ohne Gravitation mit 62 u Startabstand. ARC und LYNX kämpfen gegen einen Abfangjäger. ATLAS und ORION tragen einen schweren Laser und kämpfen gegen die schwere Korvette. Der Test prüft unter anderem Schildreaktion, Raketenstart, Abschuss und Credits. Die Ergebnisse im integrierten Spiel stehen im [Prüfbericht](TEST_REPORT.md).
