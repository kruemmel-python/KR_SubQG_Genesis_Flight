# Genesis Flight V19 · Karriereprüfung

[Freiflug, Raumstationen, neue Piratenschiffe und Kampftaktiken](FREIFLUG.md) · Die folgenden Zeit- und Siegstatistiken stammen aus der Messreihe vor Einführung der wechselnden Taktiken. Die Rufschwellen bleiben gleich.


52 automatisierte Karrieren, 7088 Auftragsversuche, 6960 abgeschlossene Kopfgelder und 10832 Abschüsse. Der Test wertet jeden Versuch aus, einschließlich Flucht, Zerstörung und Zeitlimit.

## Weg zum Platinrang

| Stufe | Aufträge ohne Nebenruf | Davon Duelle / Geleite / Staffeln | Ziele | Ruf am Ende |
|---|---:|---:|---:|---:|
| Abenteurer | 10 | 10 / 0 / 0 | 10 | 300 |
| Bronze | 25 | 17 / 8 / 0 | 33 | 1300 |
| Silber | 48 | 26 / 13 / 9 | 79 | 3700 |
| Gold | 80 | 43 / 21 / 16 | 133 | 8500 |

Die früheren zwölf Kopfgelder werden durch 163 Aufträge ersetzt. Erfolgreiche Läufe zählen bis zum Erreichen von Platin. Zeiten und Credits sind Mittelwerte der erfolgreichen Läufe ohne Menüs, Anreise und die anschließenden Platinaufträge. Die letzte Spalte zählt die tatsächlich gewonnenen Aufträge im Verhältnis zu den Versuchen nach dem Aufstieg.

## Mit Zielverfolgung

| Profil | Platin erreicht | Minuten bis Platin | Ausgaben CR | Rest CR | Platinaufträge gewonnen |
|---|---:|---:|---:|---:|---:|
| ARC ohne Ausbau | 0/4 | – | – | – | – |
| ARC mit Ausbau | 4/4 | 16,2 | 18600,0 | 86405,0 | 8/24 |
| ARC mit Raketen | 4/4 | 10,0 | 20031,5 | 84973,5 | 12/12 |
| LYNX mit Raketen | 4/4 | 10,0 | 20267,0 | 84738,0 | 12/12 |
| ATLAS und ORION | 4/4 | 9,9 | 25053,5 | 79951,5 | 12/12 |

[Messdaten track](evidence/career-track.csv) · 3016 Auftragsversuche

## Mit Zielverfolgung und seitlichem Schub

| Profil | Platin erreicht | Minuten bis Platin | Ausgaben CR | Rest CR | Platinaufträge gewonnen |
|---|---:|---:|---:|---:|---:|
| Seitenschub normal | 4/4 | 16,2 | 17375,0 | 87630,0 | 12/12 |
| Seitenschub schnell | 4/4 | 10,5 | 16850,0 | 88155,0 | 12/12 |
| Seitenschub, später Ausbau | 4/4 | 33,4 | 18600,0 | 86405,0 | 0/16 |

[Messdaten strafe](evidence/career-strafe.csv) · 1996 Auftragsversuche

## Ohne Drehung des Schiffs

| Profil | Platin erreicht | Minuten bis Platin | Ausgaben CR | Rest CR | Platinaufträge gewonnen |
|---|---:|---:|---:|---:|---:|
| ARC ohne Ausbau | 0/4 | – | – | – | – |
| ARC mit Ausbau | 0/4 | – | – | – | – |
| ARC mit Raketen | 4/4 | 10,0 | 20031,5 | 84973,5 | 0/16 |
| LYNX mit Raketen | 4/4 | 10,0 | 20479,5 | 84525,5 | 0/16 |
| ATLAS und ORION | 4/4 | 9,9 | 25053,5 | 79951,5 | 0/16 |

[Messdaten fixed](evidence/career-fixed.csv) · 2076 Auftragsversuche

## Was die Ergebnisse zeigen

40 der 52 Läufe erreichten Platin. Mit aktiver Zielverfolgung und regelmäßigem Ausbau gelang das allen vier ARC-Piloten auch ohne Raketen. Ohne Ausbau scheiterte das langsame Profil ab Gold. Bei mittlerer Schussfolge erhöhte Seitenschub die Zahl der gewonnenen Platinaufträge von 8 aus 24 auf 12 aus 12. Diese Quoten beschreiben die festen Testmuster.

Die aufgerüstete ARC mit Raketen brauchte im Mittel 10,0 Minuten reine Kampfzeit bis Platin. Im vorigen Durchlauf waren es 29,8 Sekunden. Das entspricht ungefähr der zwanzigfachen Kampfzeit. Die schnelleren Piloten haben beim Aufstieg rund 80.000 CR oder mehr übrig. Damit begrenzen auf höheren Stufen vor allem Rang und Flugkönnen den Fortschritt. Der Handel bleibt freiwillig.

## Versuchsaufbau

Jeder Pilot beginnt mit 120 CR, einer ARC, vier Raketen und null Ruf. Die Tests wählen immer die höchste verfügbare Stufe. Die aktive Flugphysik, Energie, Munition, Schiffskäufe, Waffenverbesserungen, Reparaturen, Zielerfassung und Geschosse laufen mit 60 Schritten pro Sekunde. Eine Staffel wird als einzelner Auftrag mit bis zu drei Gegnern gezählt. Vor dem nächsten Auftrag wird bei Bedarf und Deckung repariert. Während eines Auftrags gibt es keine Reparatur. Die Raketenprofile verwenden höchstens eine Rakete pro Auftrag. Die Schiffsprofile wechseln erst nach Erwerb des neuen Schiffes. Die letzte Variante kauft Waffenstufen erst ab Gold.

Die Profile verwenden vier feste Startwerte von 42 bis 45. Die Reaktionszeit variiert dabei ebenfalls. Langsame Piloten reagieren nach 1,43 bis 1,73 Sekunden und feuern alle 42 Schritte. Mittlere Piloten reagieren nach 0,77 bis 1,07 Sekunden und feuern alle 22 Schritte. Schnelle Piloten reagieren nach 0,40 bis 0,70 Sekunden und feuern alle 14 Schritte. Profile mit Seitenschub wechseln alle 1,75 Sekunden die Richtung. Der Lauf endet nach drei Platin-Siegen, vier aufeinanderfolgenden Fehlschlägen oder 190 Aufträgen. Pro Auftrag sind maximal 60 Sekunden vorgesehen.

Die Messungen sind reproduzierbare Steuerungsmuster, keine Prognose menschlicher Spielzeiten. Die festen Profile passen nach Niederlagen ihre Taktik nicht an. Handel und Systemwachen werden im Karrierelauf nicht zur Rufgewinnung genutzt. Die Schadensspalte misst die beobachtete Abnahme von Schild und Hülle. Der letzte Treffer bei einem unmittelbaren Wiedereinstieg kann fehlen.

## Wiederholen

Die EXE schreibt mit `--balance19 track`, `--balance19 strafe` und `--balance19 fixed` CSV auf die Standardausgabe. Die Dateien unter `docs/evidence/career-<Modus>.csv` ablegen und `python scripts/career_report.py` ausführen. Das Skript kontrolliert die Auftragsfolge, Zielzahl, Rufwerte und Rangübergänge für jeden Versuch.

[Spielanleitung](SOELDNER.md) · [Piratenschiffe](korsar19/Flotte.jpg)
