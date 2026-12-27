# Beiträge zu Genesis Flight V17

1. Erstelle einen Branch für eine klar abgegrenzte Änderung.
2. Führe den [Build](docs/BUILD.md) mit `-Test` aus. Bei Grafik-, Steuerungs- oder Navigationsänderungen zusätzlich `-GraphicsTest` in einer interaktiven Windows-Sitzung ausführen.
3. Ergänze für korrigierte Spiellogik einen reproduzierbaren Test. Beschreibe bei Darstellungsfehlern Auflösung, Grafikkarte, Backend und Schritte zum Nachstellen.
4. Aktualisiere die betroffenen Dokumente. Für geänderte Tastenbelegungen auch F10, die Gamepad-Ansicht und die Quelle des Handbuchs prüfen.
5. Beschreibe im Pull Request die Auswirkung auf den Spieler, die ausgeführten Tests und verbleibende Einschränkungen.

Keine lokalen Spielstände, Zugangsdaten, Buildverzeichnisse oder Compilerarchive einchecken. OBJ-Dateien in diesem Projekt sind lesbare 3D-Modelle. Änderungen an Modellen und Materialien zusammen einreichen.
