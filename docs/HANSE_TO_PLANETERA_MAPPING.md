# Von Hanse zu Planetera

Vergleich mit [Cloud-Hanse-Drive-Sync, HP_Game](https://github.com/kruemmel-python/Cloud-Hanse-Drive-Sync/tree/0fb3d0a0437583b68c74f19e718edef32f658799/HP_Game), Commit `0fb3d0a0437583b68c74f19e718edef32f658799`. Die im Folgenden genannten Dateipfade sind relativ zu HP_Game. Die Originalquellen stehen unter der [GNU GPL Version 3](https://github.com/kruemmel-python/Cloud-Hanse-Drive-Sync/blob/0fb3d0a0437583b68c74f19e718edef32f658799/LICENSE). Die Wirtschaft ist eine eigenständige C++20-Implementierung der hier genannten Mechaniken, ohne eingebettete Python-Quellen, Bilder oder Musik des Referenzprojekts.

Geprüft wurden Spielcode und beide Handbücher `SPIELANLEITUNG.md` sowie `SPIELHANDBUCH.md`. In diesem Commit sind unter HP_Game keine als Tests ausgewiesenen Python-Dateien vorhanden. `build/hanse_pygame.spec` ist eine Paketkonfiguration. Der Vergleich nutzt daher einen eigenen Prüfadapter gegen den unveränderten CLI-Code. Die Desktop-Variante wurde zusätzlich im Quellcode geprüft.

## Mechaniken und Entscheidungen

| Hanse-Quelle | Hanse-Verhalten | Planetera-Entsprechung | Entscheidung | Begründung |
|---|---|---|---|---|
| game_data.py, goods_for_year, city_good_bias | Waren nach Jahrhundert und Ortspräferenzen, auch deterministisch ergänzte Faktoren | goods, initial und quote | Angepasst | 18 stabile Waren für Raumfahrt, Produktion und Versorgung ohne historische Jahresgrenzen |
| game.py, _stable_stock_for, _ensure_world_state | Bestand je Stadt und Ware reproduzierbar aus Orts- und Warenname, ergänzt leere Felder und synchronisiert Betriebe | registerPlanet, initial | Angepasst | Unabhängig vom Anzeigenamen mit Welt-Seed und stabiler ID. Ein erneuter Scan lässt den Markt bestehen |
| models.py, CityEconomy.scarcity_components | Bis 40 Stück Knappheit, darüber zweite Kurve bis 119, zwischen 120 und 220 neutral, darüber Überfluss. Lokale Entlastung bis 0,55, Endfaktor auf 0,62 bis 1,60 begrenzt | quote | Angepasst | Eine stetig fallende, ganzzahlig gestufte Kurve relativ zum profilierten Soll vermeidet den Sprung an der 40er-Grenze |
| game.py, _market_prices, _market_price_breakdown | Basis × Ortspräferenz × Seegang × zufällige Drift × globale, lokale und warenbezogene Makrofaktoren × Knappheit × Insolvenzaufschlag. Der Aufschlag beträgt 10 %, ganzzahlig gekürzt, mindestens 6 Mark | quote, reprice, delta | Angepasst | Nur Basis, lokale Produkt- und Bedarfsstruktur und Bestand. Halbe Credits beim Kauf aufrunden, beim Verkauf Abschlag. Die UI zeigt Bestand, Bedarf und Änderung |
| pygame_game.py, _market_prices | Dämpft Preisniveau und Volatilität mit globalem Verlustwert, kennt Exportbonus und Fernregionen | keine gesonderten Regionalboni | Nicht übernommen | Nachfrage, Lieferkosten im Auftrag und Piratenrisiko unterscheiden die Regionen |
| game.py und pygame_game.py, _market_prices, _run_world_month_tick | Monatscache nach Jahr, Monat, Seegang und Ort, mit Cache für Preisdetails. Löschung nach NPC-Handel | Marktquote bis zum nächsten 30-Sekunden-Takt | Angepasst | Ein Spieler kann vor der nächsten Aktualisierung verlässlich kalkulieren. Einzelbuchungen ändern Bestände sofort |
| game.py, _buy_goods und _sell_goods, models.py, Ship und Player | Direkt in aktive Schiffsfracht kaufen. Bestand, Geld und Platz begrenzen Menge. Verkauf füllt Stadtlager und erhöht Geld, Ruf sowie Missionsfortschritt | trade, cargo und used | Angepasst | Vier getrennte Frachträume mit Volumen je Ware. Vollständige Buchung oder Abbruch. Kein Rufbonus oder stilles Einlösen eines Lieferauftrags |
| pygame_game.py, _buy_selected_good, _sell_selected_good, _storage_for_city, _consume_locked_lots, models.py, warehouses, warehouse_locks | Desktop-Kauf geht ins lokale Lager. Verwaltung von gebundenen Losen, Mengen und Preisen | Schiffslager und festgeschriebene Auftragsvergütung | Angepasst | Kein separates Privatdepot. Eine Lieferung wird vor Ort physisch entnommen. Kein allgemeiner Kursanspruch nach einem Sprung |
| game.py, BASE_CITY_CONSUMPTION, _tick_world_production | Verbrauch von Getreide, Salz und Hering, jeweils maximal bis null, vor Produktion | produce | Identisch übernommen für Reihenfolge und Nullgrenze | Der Verbrauch konkurriert mit den Inputs. Das Produktsortiment ist an den Weltraum angepasst |
| game.py, PRODUCTION_RECIPES, _can_building_run, models.py, ProductionRecipe und Building | Aktive Betriebe nach Epoche und Stufe. Alle Inputs vor Ausführung prüfen. Insolvenz kann einzelne Betriebe sperren, Unterhalt belastet die Kasse | lines, ready, produce | Angepasst | Eine feste Ausbaustufe, vollständiger Materialeinsatz, Kapazitätsgrenze und Produktionsstopp. Keine städtische Buchhaltung |
| game.py, _tick_world_npcs und models.py, NPCTrader | Größte positive absolute Stückmarge nach Preisvergleich. Ab 30 Stück Ausgangsbestand, 20 Reserve, höchstens 80 je Einkauf, Geld und Schiffslimit. Unmittelbare sichere Reise und Verkauf, Geld verbleibt beim Händler | freight, transit | Angepasst | Charter mit Budget 120 CR, höchstens vier Stück, Reserve aus Soll plus vier. Ein bis zwei Takte physischer Transfer mit separater Transportmenge. Keine dauerhaften NPC-Vermögen |
| game.py, _record_hanse_delivery, _record_trade_for_missions, _complete_mission_reward, _update_missions_monthly | Privileg zählt passende Ware am richtigen Ort, Einlösung gewährt Rabatt. Andere Aufträge zählen Verkaufsmenge oder Flotten- und Monatsfortschritt | offer, accept, deliver, victory, defeat | Angepasst | Konkrete Start- und Ziel-ID, Lieferung in einer Buchung, Auftragsvergütung genau einmal. Normale Verkäufe bleiben unabhängig |
| game.py, _tick_city_health und _city_health_profile, pygame_game.py, Stadtgesundheit, Kapitalbeteiligungen | Versorgung, Krankheiten, Population, Infrastruktur und Dividenden beeinflussen die Stadt | Grundbedarf, Produktionsketten und Versorgungsaufträge | Angepasst | Stationen haben realen Bedarf, die Welt simuliert keine historischen Einwohner, Epidemien oder Aktien |
| atheria_economy.py, AtheriaEconomyEngine.for_year, _fetch_live_metrics, _mobile_metrics und EconomyState | Jahreszustand für Preise, Knappheit und Wachstum. Optionaler externer Laufzeitprozess, lokale Ersatzwerte | Seed und lokale Wirtschaftsregeln | Nicht übernommen | Kein nachgewiesener Mehrwert einer externen Kopplung für dieses Spiel. Das Ergebnis ist offline nachladbar |
| pygame_game.py, _available_trade_destinations und game.py, _travel_menu | Städte, Seeentfernungen und Fernregionen | Galaxy-ID, Kartenziel, Sprung und reale Piraten-KI | Angepasst | Navigation, Zielerfassung, Kampf und Flucht bleiben im Echtzeitspiel |

## Ausgeführte Gegenproben

`tests/hanse_reference.py` erhält den Pfad zum ausgecheckten HP_Game. Der Adapter ersetzt den ATHERIA-Jahreszustand durch neutrale Faktoren, unterdrückt die Drift für die Preisprobe und kontrolliert einzelne Randbedingungen. Geprüft werden tatsächliche Hanse-Funktionen. In der Produktionsprobe läuft lokal nur eine Brauerei. In der NPC-Probe werden identische feste Ein- und Verkaufspreise eingespeist. `tests/planetera.cpp` inkludiert direkt den nativen Spielheader. Beide Proben liefen ohne einen externen Dienst.

| Fall | Hanse | Planetera | Ergebnis |
|---|---|---|---|
| Getreide, Vorrat 52, Kapital 120, Platz 14, Kurse 5 und 4 | Nach 14 Käufen 38 Bestand, 50 Mark und voller Laderaum, nach Rückverkauf 52 und 106 Mark | Identische Mengen, 50 und 106 CR. Die Zahlen sind kontrollierte Kurse | PASS |
| Knappheit, Getreide 0 und 240 | Lübeck 33 und 22 Mark, innerhalb des Monats zuerst unverändert 33 | Agrarwelt 10 und 4 CR, nach dem Kauf unveränderter Preis bis zum Takt | PASS, unterschiedliche Basis und Faktoren |
| Verbrauch und Verarbeitung | 5 Getreide und 1 Holz ergeben nach Verbrauch 6 Bier. Im nächsten Monat mangels Input kein weiterer Ausstoß. Leeres Salzlager bleibt leer | 3 Eisenerz und 2 Zellen erlauben nach Verbrauch eine Charge von 4 Barren. Ohne Zellen bleibt das Erz erhalten. Leere Versorgung bleibt leer | PASS, angepasste Rezepte |
| NPC, Getreide 52 zu 10, Kurse 5 und 12, vier Stück | Lübeck 48, Bergen 14, Händlergeld von 20 auf 48 in einem Schritt | Quelle 48, Ziel 10 und vier unterwegs, nach zwei Takten Ziel 14 | PASS, unterschiedliche Dauer |
| Takt und Zeit | Aufruf _run_world_month_tick mit Produktion, Gesundheit, NPCs und Cache-Leerung | 120 Aufrufe zu 0,25 Sekunden ergeben denselben Spielzustand wie 30 Sekunden am Stück. Produktion, NPCs, Endquote und Angebote | PASS |
| Auftrag, Verkaufsmenge vier | Vier Bier erhöhten den Braumeisterzähler auf 4 von 220 | Verkauf zählt nicht. Vier Rationen aus Auftrag 1 zwischen TERRAN-I und KRYO-II erfüllen erst bei Abgabe die volle Menge. Keine zweite Auszahlung | PASS, bewusst verschiedene Fortschrittsregeln |

Die Gegenproben prüfen die dokumentierten Invarianten und die Unterschiede. Sie sind kein Nachweis vollständiger numerischer Gleichheit oder langfristigen ökonomischen Gleichgewichts.

### Wiederholung

```powershell
py -3.12 -B tests/hanse_reference.py <Pfad-zum-Ordner-HP_Game>
g++ -std=c++20 -O2 -Wall -static tests/planetera.cpp -o check.exe
./check.exe
```

Der Compiler aus dem KR-Windows-Paket kann dafür über den Suchpfad verwendet werden. Die Vergleichsprobe mit Hanse ist optional und wird beim Spielstart nicht ausgeführt.
