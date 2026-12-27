# SUBQG — Genesis Flight V19 · Söldner

[Freiflug, Raumstationen, neue Piratenschiffe und Kampftaktiken](docs/FREIFLUG.md) · [Vorher-Nachher-Vergleich der sieben Modelle](docs/frontier19/Vorher-Nachher.jpg)

[Karriereprüfung, Aufstiegszeiten und Messdaten](docs/KARRIERE.md)

Starte als Abenteurer und verdiene dir den Platinrang im Raumkampf. Mit **4** wählst du ein Kopfgeld. **Enter** springt direkt zum Gegner. Erfasse ihn mit **L**, schieße mit **K** und starte mit **1** eine Rakete. Mit **S** im Söldnermenü investierst du Credits in die Waffen des aktuellen Schiffs. Der Handel bleibt freiwillig.

* [Ränge, Abzeichen und Systemzugang](docs/SOELDNER.md)

![Söldnerzentrale](docs/screenshots/soeldner.jpg)

## Vom Abenteurer zum Platinpiloten

Für Platin brauchst du 8.500 Ruf und Kampferfahrung auf jeder Stufe. Die reguläre Laufbahn umfasst 163 Kopfgelder mit Duellen, Geleiten und Staffeln. Nebenaufträge, Patrouillen und Handel verkürzen den Weg. [Die fünf Piratenmodelle im Spiel](docs/korsar19/Flotte.jpg)

## Windows x64

Das vollständige Spielpaket in einen eigenen beschreibbaren Ordner entpacken und START_GENESIS_FLIGHT.cmd ausführen. Für den ersten Flug 1 wählen. F10 öffnet die Hilfe. B scannt, 6 fliegt den Handelshafen an und öffnet in Reichweite den Markt. 7 zeigt die Fracht. Mit F5 im Flug speichern. Für schwächere Grafik START_FLUESSIG.cmd oder den Parameter --low verwenden.

* [Spielanleitung und Spielstandübernahme](docs/PLAYER_GUIDE_DE.md)
* [Handelskonsole und Gamepad](docs/PLANETERA_CONTROLS.md)
* [Katalog und Produktion](docs/PLANETERA_GOODS_AND_PRODUCTION.md)
* [Aufträge und Piraten](docs/PLANETERA_MISSIONS_AND_PIRATES.md)
* [Testergebnisse](docs/TEST_REPORT.md)
* [Herkunft und Lizenzen](docs/CREDITS.md)

## Aus dem Entwicklerpaket bauen

Windows x64, PowerShell ab 7.2 und die vollständige entpackte KR-Toolchain 4.3.2 verwenden. Für DXR werden die Visual Studio C++ Build Tools, ein Windows-SDK und DXC benötigt. Ohne DXR entfällt dieser zusätzliche Buildschritt.

```powershell
./build.ps1 -KrHome 'H:/Tools/KR-Compiler-Windows-x64-v4.3.2' -Test
./build/Windows/START_GENESIS_FLIGHT.cmd
```

Alternativ -WithoutDXR für build/OpenGL oder -GraphicsTest für die zusätzlichen Fenstertests verwenden. Beim erneuten Bauen die eigenen Spielstände sichern. Der Build übernimmt die vorhandenen Exporte. Das Spiel benötigt weder Blender noch Python oder einen Netzwerkdienst. Die [Modellübersicht](docs/ASSET_INVENTORY.md) erklärt die Neuerzeugung. Weitere Tests stehen im [Prüfbericht](docs/TEST_REPORT.md).
