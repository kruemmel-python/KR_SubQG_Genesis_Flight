# Quellen und Medien

Genesis Flight V17 ist ein Projekt von KR Research Labs. Für den Spielcode gilt die [GNU General Public License, Version 3](../LICENSE).

| Bestandteil | Herkunft und Verwendung |
| --- | --- |
| KR Unified Language | [KR Compiler IDE](https://github.com/kruemmel-python/KR-Compiler-IDE) für den Windows-Build |
| SDL3 | Fenster, Eingabe und Audio. Die [SDL-Lizenz](../SDL3-LICENSE.txt) wird mit dem Spiel kopiert. |
| libiconv | SDL3 lädt libiconv-2.dll aus der KR-Toolchain. Siehe [Lizenz](libiconv-LICENSE.txt) und [GNU libiconv](https://www.gnu.org/software/libiconv/). |
| Windows | OpenGL, Direct3D 12 und die installierte Schrift Segoe UI. Schriftdateien sind nicht im Repository enthalten. |
| Modelle | Projekteigene Modell- und Materialdaten im Wavefront-Format unter `assets/exported` |
| Soundeffekte | Für das Spiel erzeugte und bearbeitete Effektaufnahmen unter `assets/exported/fx` |
| Musik | Die bereitgestellten Titel Orbital Engagement, Radar Lock Engaged und Vector Strike in jeweils zwei Fassungen unter `assets/exported/music` |
| Handbuch | Aufnahmen aus dem Spiel und Modellansichten. Die Druckvorlage liegt unter `scripts/build_handbuch17.py`. |

Die Veröffentlichung der Musik im Spiel enthält keine separate Freigabe zur eigenständigen Verwertung der Aufnahmen. Rechte an Drittkomponenten verbleiben bei den jeweiligen Rechteinhabern.
