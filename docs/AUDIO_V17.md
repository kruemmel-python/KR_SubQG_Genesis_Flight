# Ton für Genesis Flight V17

**8** senkt die Effektlautstärke um zehn Prozentpunkte, **9** erhöht sie, **0** schaltet stumm und wieder ein. Die Einstellung liegt unabhängig vom Pilotenprofil in saves/sound17.cfg. Die Standardlautstärke beträgt 70 %. Das Fenster muss für die normale Tonwiedergabe den Tastaturfokus haben. Der Fotomodus verwendet eine gedämpfte Klangkulisse. Die Lautstärke vor dem Öffnen des Fotomodus einstellen.

Die Klänge geben die Perspektive an Bord wieder. Direkte Treffer, Schub und Verriegelung sind über das Schiff hörbar. Externe Geräusche sind eine akustische Anzeige des Kampfsensors. Die Simulation behauptet keine Schallausbreitung im Vakuum.

| Bereich | Reaktion |
|---|---|
| Cockpit | Reaktor und Antrieb laufen in getrennten Schleifen. Klasse, Steuerimpulse und Boost ändern Lautstärke und Tonhöhe. Der leichte Jäger klingt höher als ORION. |
| Gefecht | Zielkontakt, fehlendes Ziel, Verriegelung, gesperrter Start, Werferwechsel, Pulslaser, schwerer Laser und Raketenstart. Die beiden Raketentypen unterscheiden sich in der Tonhöhe. |
| Umgebung | Gegnerfeuer, Einschläge und Explosionen sind nach Entfernung gedämpft und in der Stereobasis des Schiffs verteilt. Eigene Schild- und Rumpftreffer haben unterschiedliche Klänge. Kollisionen und Gefahrenmeldungen sind zeitlich begrenzt. |
| Forschung | Scanimpuls, Abschluss, Sonde, SubQG-Puls, entstehende Galaxie und Auftragsprämie. |
| Navigation | Kartenwechsel, Auswahl, Ziel setzen, Sprung und Patrouillenanflug. |
| Station | Andocken, Hallenatmosphäre, Drehung und Auswahl, Bestätigung, Kauf, Einbau, Ausbau, Wechsel, Reparatur und Ablehnung. |
| Bedienung | Menüs, Hilfe, Pause, Anzeigewechsel, Speichern und Laden im Flug, Auslöser von F12 und F8 im Fotomodus. |

[Spielton aus der Testrunde](v17/spielton.wav) · [MP3](v17/spielton.mp3)

## Entwicklung

Zwei eigens für das Spiel erzeugte Sound-Aufnahmen (35 und 18 Sekunden) liegen im Entwicklerpaket als assets/fx_source/ship.wav und console.wav. Die Rohaufnahmen enthalten einzelne längere Pausen und abweichende Einsätze. Die Auswahl der Ausschnitte folgt den hörbaren Einsätzen. scripts/build_fx17.py schneidet, kombiniert, filtert und normalisiert die Aufnahmen und verbindet die Enden der drei Schleifen durch Überblendung. Für die erneute Aufbereitung werden Python, NumPy und SciPy benötigt. Für Effekte verwendet das Spiel die fertigen 26 Mono-WAVs in assets/exported/fx. Es benötigt weder Python noch Internet für die Wiedergabe.

src/sound17.hpp mischt per SDL3 maximal 25 Einzelstimmen und drei Dauerschleifen in Stereo mit 32 kHz. Die Ausgabelautstärke wird geglättet. Ein weicher Begrenzer schützt vor digitalem Überlauf. Bei fehlendem Audiogerät startet das Spiel stumm. Fehlende Einzeldateien werden übersprungen. Der Parameter --no-audio deaktiviert die Ausgabe.

* --sound-test prüft die komplette Bank, Pegel, Stereoverteilung, Schleifen, Überlast und Fokuswechsel ohne Lautsprecherausgabe. --fx-test gehört weiterhin zur Grafikprüfung.
* --fx-device-test öffnet das Standardgerät, spielt einen leisen Bestätigungston und prüft die vom Treiber angeforderten Frames.
* --record-sound zeichnet freiwillig bis zu 45 Sekunden des Spielmixes auf. In diesem ausdrücklich aktivierten Aufnahmemodus läuft der Ton auch im Hintergrund weiter. Das Spiel schreibt bei regulärem Beenden photos/mix-*.s16le als Stereo-PCM mit 32 kHz. Hierfür wird kein Mikrofon geöffnet. Für eine WAV-Datei die passende Aufnahme mit ffmpeg -f s16le -ar 32000 -ac 2 -i DATEINAME.s16le mix.wav umwandeln.


## Bordradio

Die [Spielanleitung](PLAYER_GUIDE_DE.md#ton) beschreibt Direktwahl und Gamepad. In der Automatik haben offene Menüs Vorrang. Sechs Sekunden nach der letzten Kampfaktivität klingt die Gefechtsmusik aus. Die Kategorien merken sich während der Sitzung ihre Abspielposition. Der Mixer blendet innerhalb einer Sekunde über. Die Musikauswahl und die Lautstärke (anfangs 35 %) stehen separat in saves/music17.cfg.

scripts/build_music17.ps1 konvertiert die sechs bereitgestellten M4A-Dateien aus soundtracks mit FFmpeg zu Stereo-PCM mit 32 kHz und 16 Bit. Das Spiel lädt sie aus assets/exported/music vorab in den Speicher (rund 104 MiB). Fehlende Titel erscheinen im Radio als fehlend. Die Automatik verwendet den verfügbaren Partner der Kategorie. Die Rechte der Originalaufnahmen bleiben unberührt. Vor externer Veröffentlichung die Nutzungsrechte prüfen.

--music-test prüft das Laden, beide Wechsel je Kategorie, manuelle Wiederholung und Rückkehr zur Automatik ohne Ausgabegerät. --record-sound enthält auch die Musik. Die Hörprobe spielton.wav demonstriert die Effekte allein.
