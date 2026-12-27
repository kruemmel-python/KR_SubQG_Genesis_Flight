# Build with Python 3, reportlab and Pillow on Windows.
from pathlib import Path
from reportlab.pdfgen.canvas import Canvas
from reportlab.pdfbase import pdfmetrics as fm
from reportlab.pdfbase.ttfonts import TTFont
from reportlab.lib.colors import HexColor
from reportlab.lib.utils import simpleSplit
from PIL import Image
root=Path(__file__).resolve().parents[1]
imgs=root/'scripts'/'manual17'
doc=root/'docs'
for name,file in [('R','segoeui'),('B','segoeuib'),('L','segoeuil')]:
    fm.registerFont(TTFont(name,str(Path(__import__('os').environ['WINDIR'])/'Fonts'/(file+'.ttf'))))
W,H=595,842
navy='#08182B';ink='#142B40';teal='#006E71';aqua='#58E7D7';grey='#425D72';gold='#FFCA63'
c=Canvas(str(doc/'Spielanleitung_V17.pdf'),pagesize=(W,H),pageCompression=1)
c.setTitle('SubQG • Genesis Flight V17 | Pilotenhandbuch')
c.setAuthor('KR Research Labs')
def box(x,y,w,h,col):
    c.setFillColor(HexColor(col));c.rect(x,H-y-h,w,h,stroke=0,fill=1)
def txt(x,y,s,size=11,font='R',col=ink,right=False):
    width=fm.stringWidth(s,font,size)
    assert (x-width>=0 if right else x+width<W+1),(s,width)
    c.setFillColor(HexColor(col));c.setFont(font,size)
    (c.drawRightString if right else c.drawString)(x,H-y,s)
def link(n,x,y,w,h):
    c.linkRect('',str(n),(x,H-y-h,x+w,H-y),relative=0,thickness=0)
def pic(f,x,y,w,h,cover=False):
    if type(f)==int:p=imgs/f'b{f:02}.png'
    elif f.startswith('*'):p=imgs/(f[1:]+'_three_quarter.png')
    elif f.startswith('+'):p=imgs/(f[1:]+'_three_quarter.png')
    else:p=imgs/(f+'.png')
    with Image.open(p) as im:
        a,b=im.size
        if type(f)==str and f.startswith(('+','*')):
            box(x,y,w,h,'#%02x%02x%02x'%im.convert('RGB').getpixel((0,0)))
            if f.startswith('+'):cover=False
    k=(max if cover else min)(w/a,h/b)
    c.saveState();clip=c.beginPath();clip.rect(x,H-y-h,w,h);c.clipPath(clip,stroke=0)
    c.drawImage(str(p),x+(w-a*k)/2,H-y-(h+b*k)/2,a*k,b*k,mask='auto');c.restoreState()
pages=[]
def p(ch,title,photos,cap,body,tip):
    pages.append((ch,title,photos,cap,body.strip().splitlines(),tip))
def head(n,title):
    c.bookmarkPage(str(n));c.addOutlineEntry(title,str(n))
def draw(n,d):
    ch,title,photos,cap,body,tip=d
    head(n,title)
    box(0,0,W,7,teal);txt(36,35,'GENESIS  /  V17     +     '+ch.upper(),10,'B',teal)
    txt(559,35,'INHALT    /    02',10,'B',teal,True);link(2,450,15,115,31)
    txt(35,79,title,27,'B')
    if type(photos)!=list:photos=[photos]
    m=len(photos);cols=1 if m==1 else 2 if m in (2,4) else 3
    w=(523-7*(cols-1))/cols
    h=294 if m==1 else 145 if m in (2,4) else 96
    for i,f in enumerate(photos):
        x=36+i%cols*(w+7);y=100+i//cols*(h+7)
        box(x,y,w,h,navy);pic(f,x,y,w,h,m>1 and type(f)==str and f.startswith(('*','+')))
    if title=='Steuerung im Flug':
        for j,(kind,keys) in enumerate([('Nintendo  /  Rock Candy','XYAB'),('Xbox','YXBA')]):
            x=36+j*265
            box(x,100,258,145,navy)
            txt(x+13,120,kind,11,'B',aqua)
            for letter,label,dx,dy in zip(keys,['Wechsel','Erfassen','Lösen','Rakete'],[0,-35,35,0],[-32,0,0,32]):
                xx=x+129+dx
                yy=180+dy
                c.setFillColor(HexColor(aqua if dx else gold))
                c.circle(xx,H-yy,12,stroke=0,fill=1)
                txt(xx-fm.stringWidth(letter,'B',13)/2,yy+4,letter,13,'B',navy)
                tw=fm.stringWidth(label,'B',10)
                txt(xx+18 if dx>0 else xx-18-tw if dx<0 else xx-tw/2,yy+3 if dx else yy-16 if dy<0 else yy+24,label,10,'B','#FFFFFF')
    t=y+h+17
    assert fm.stringWidth(cap,'R',9.4)<522,cap
    txt(36,t,cap,9.4,'R',grey)
    top=t+18
    tl=simpleSplit(tip,'B',10.8,487);bottom=791-22-15*len(tl)
    for size in (12,11.6,11.2,10.8,10.4,10):
        data=[(s.split('|')[0],simpleSplit(s.split('|')[1],'R',size,367)) for s in body]
        free=bottom-top-sum(len(lines)*size*1.35 for _,lines in data)
        if free>=len(body)*10:break
    pad=min(24,free/len(body))
    assert pad>=8,(title,free)
    print(n,title,round(pad),size)
    for label,lines in data:
        box(36,top,523,.65,'#BED4DB')
        yy=top+size+pad/2-1
        txt(37,yy,label,min(11.6,141/fm.stringWidth(label,'B',1)),'B',teal)
        for line in lines:txt(190,yy,line,size);yy+=size*1.35
        top+=len(lines)*size*1.35+pad
    box(36,bottom,523,791-bottom,navy);box(36,bottom,4,791-bottom,aqua)
    for i,line in enumerate(tl):txt(52,bottom+20+i*15,line,10.8,'B','#FFFFFF')
    txt(36,818,'KR RESEARCH LABS     /     PILOTENHANDBUCH',9,'B',grey)
    txt(559,818,f'{n:02}    /    {len(pages)+2}',10,'B',teal,True)
    if n>3:link(n-1,36,795,210,41)
    if n<len(pages)+2:link(n+1,470,795,95,41)
    c.showPage()
p('Einstieg','Dein erster Start',0,'Das Hauptmenü mit Welt-Seed. Gelbe Schrift markiert die Startbedingungen.',"""
Installation|Entpacke das Windows-Paket vollständig. Starte START_GENESIS_FLIGHT.cmd im entpackten Ordner. Lass die Ordner assets, saves und photos beim Spiel.
1  ·  Neues Universum|Links und rechts wählen einen Welt-Seed von 1 bis 999. Vorgabe ist 42. Mit 1 beginnst du eine neue Runde. Enter aktiviert den markierten Eintrag.
2  ·  Laden|Lädt den letzten gespeicherten Stand. Wähle im ersten Flug stattdessen 1. Du erhältst die ARC, 120 CR, einen Pulslaser, ein Photonenrohr und vier Raketen.
Auswählen|Klicke auf eine Schaltfläche oder gehe mit Pfeil hoch/runter, Tab oder Umschalt+Tab durch die Einträge. Enter bestätigt. F4 ändert die Größe der Oberfläche.
Esc  ·  Menü|Im Flug öffnet Esc das Menü. Wähle dort den Eintrag zum Fortsetzen. Im Hauptmenü beenden 3 oder Esc das Spiel. Sichere deinen Flug zuvor mit F5.""","Erstes Ziel in wenigen Tastenfolgen — 1 zum Start, H, Enter, H für TERRAN-I, N zum Sprung und viermal B zum Scannen. Danach F5 drücken.")
p('Einstieg','Die Anzeigen im Cockpit',1,'Die ARC im Verfolgerblick. Das Reiseziel bleibt auch dann sichtbar, wenn du ein Kampfschiff erfasst.',"""
Links oben|Grün zeigt die Hülle, Blau den Schild. Darunter stehen Geschwindigkeit in u/s und Vorwärtsschub. Seitwärtsflug oder Trägheit können dich auch bei 0 % Schub bewegen.
Bilanz|CR sind Credits. Scans zählt untersuchte Objekte, Kills die Abschüsse. Der Zähler sagt nicht, welcher Auftrag gerade aktiv ist. Prüfe das mit H.
Kampfbereich|Unter dem Schiffszustand stehen Ziel, Laserbereitschaft und Munition des gewählten Werfers. Bei einer Erfassung siehst du zusätzlich Entfernung, Hülle und Schild des Gegners.
Rechts oben|Gelb markiert das Navigationsziel. Darunter stehen Abstand in Spieleinheiten u, Flug- oder Forschungsansicht, Bildrate und das aktuelle Feldmodell.
Unten|Meldungen bestätigen Käufe, Sprünge, Einstellungen und Scans. Bei Gefahr erscheint eine eigene Warnleiste. F10 blendet die Kurzbelegung ein und aus.""","Die Distanz zum Ziel bezieht sich auf dessen Position. Für die Scanreichweite zählt dagegen der Abstand zur nächstgelegenen Oberfläche.")
p('Flugschule','Schub, Drehung und Kamera','hybrid12','Schub verändert deine Geschwindigkeit. Beim Drehen allein behältst du zunächst die bisherige Flugrichtung.',"""
W / S  ·  A / D|W gibt Vorwärtsschub, S Gegenschub. A und D verschieben das Schiff seitlich. Zum Ausweichen kannst du so weiter auf einen Gegner zielen.
Leertaste / R  ·  Strg / F|Leertaste oder R führt aufwärts. Linke Strg-Taste oder F führt abwärts. Im Flug beziehen sich die Achsen auf die Ausrichtung deines Schiffs.
Pfeile  ·  Q / E|Oben und unten nicken, links und rechts drehen. Halte alternativ die rechte Maustaste und bewege die Maus. Q und E rollen das Schiff um seine Längsachse.
Umschalt  ·  X|Halte Umschalt beim Beschleunigen. Die Geschwindigkeitsgrenze steigt von 95 auf 240 u/s. X schaltet die Dämpfung ein oder aus. Ohne sie gleitest du weiter.
C  ·  Freie Kamera|C löst die Kamera. Fliege mit den Schubtasten und richte sie mit der rechten Maustaste aus. Umschalt beschleunigt. C kehrt zum Schiff zurück. Die Simulation läuft weiter.""","Zum Bremsen die Stabilisierung mit X aktivieren oder gezielt Gegenschub geben. P hält die Simulation an. Ein zweites P setzt den Flug fort.")
p('Flugschule','Gefahren und sichere Rückkehr',[25,32],'Zwei unterschiedliche Risiken — ein naher Gasriese und der direkte Anflug auf SOLIS-MINOR.',"""
Kollisionskurs|Nimm Schub zurück und weiche seitlich aus. Planeten und Asteroiden können das Schiff ablenken. Bei einem Stern droht zusätzlich direkter Hüllenschaden.
Hülle bis 20 %|Drücke P, prüfe die Umgebung und entscheide, ob du reparieren musst. Unter H repariert R für 50 CR. Alternativ bringt dich Y zur Werft. Dort liegt der Service auf Register 6.
Sternnähe|Fliege vom Stern weg. Hohe Strahlung kann die Hülle trotz vorhandenem Schild beschädigen. Das gelbe Reiseziel kann weiter hinter dem Stern liegen.
Gravitation ab 9 u/s²|Gib gegen die Beschleunigung Schub oder springe zu einem anderen Ziel. G schaltet den Einfluss der Gravitation auf dein Schiff um.
Schild bis 15 %|Löse dich vom Gegner. Nach 2,6 Sekunden ohne weiteren Beschuss lädt der Schild mit 12 Punkten pro Sekunde bis zum Maximum.
Abgeschossen|Ein tödlicher gegnerischer Treffer setzt das Schiff bei SQG-OUTPOST-01 wieder ein. Du kannst auch einen zuvor gesicherten Stand mit F9 laden.
Pos1 / Rücktaste|Außerhalb der Karte setzt du das Schiff bei der ersten Galaxie zurück. Geschwindigkeit und Ausrichtung werden zurückgesetzt, Hülle, Schild und Energie aufgefüllt.""","Die Warnleiste kann mehrere Gefahren gleichzeitig nennen. Nach der letzten Warnung erscheint kurz „Gefahr vorüber“. In der Karte haben Pos1 und Rücktaste andere Aufgaben.")
p('Navigation','Die 3D-Karte bedienen',7,'Universumsansicht. Die rechte Spalte zeigt das betrachtete Objekt und die verfügbaren Aktionen.',"""
M  ·  Öffnen|Die Karte übernimmt das gewählte Reiseziel. M oder Esc schließt sie. P vor dem Öffnen hält den Flug während der Planung an. Nach dem Schließen wieder P drücken.
Drehen und verschieben|Ziehe mit der linken Maustaste oder nutze die Pfeile zum Drehen. Rechts ziehen oder WASD verschiebt die Karte. Das Mausrad oder Plus und Minus zoomen von 0,25× bis 16×.
Objekt wählen|Klicke auf ein Objekt oder gehe mit Tab vorwärts und mit Umschalt+Tab zurück. Doppelklick oder Enter öffnet das System bzw. fokussiert das gewählte Objekt.
Orientierung|Rücktaste führt aus dem System ins Universum. Pos1 zentriert die Ansicht auf dein Schiff. F4 passt die Oberfläche an. Die Schaltflächen rechts sind anklickbar.
T  ·  N|T übernimmt das betrachtete Objekt als Reiseziel. Erst dann springst du mit N. Wenn die Auswahl vom gesetzten Ziel abweicht, fordert das Spiel zuerst T an.""","Beispiel — Wähle VELA-SQG-02, öffne das System mit Enter, markiere AETHER-IV und drücke T, dann N. Für M-03 wählst du stattdessen KRYO-II.")
p('Navigation','Ziel setzen und springen',9,'Systemansicht mit Umlaufbahnen. Erst T übernimmt die Auswahl für den Flug.',"""
Im freien Flug|T wechselt der Reihe nach durch Galaxien und Himmelskörper. Lies rechts oben den Namen, bevor du mit N springst. L, Z und U steuern separat die Gegnererfassung.
Über einen Auftrag|H öffnet das Stationsmenü. Wähle einen Forschungsauftrag und drücke Enter. Bei einem passenden Karteneintrag setzt das Spiel das Ziel. Schließe H und prüfe den Namen.
Ankunft|N sucht einen freien Punkt, stoppt die bisherige Bewegung und richtet das Schiff zum Ziel aus. Die Karte schließt sich. Aktive Geschosse und die gegnerische Zielbindung werden gelöscht.
Blockierter Anflug|Bei „Kein sicherer Anflug möglich“ bleibst du am bisherigen Ort. Die Zielanzeige kann trotzdem den neuen Namen tragen. Wähle ein benachbartes Objekt und fliege von dort weiter.
Nach dem Sprung|Ein Galaxiensprung bringt dich in ihre Umgebung. Zum Scannen den Planeten selbst wählen. Gravitation und Umlaufbewegung verändern nach der Ankunft wieder die Distanz.""","Für ein ruhiges Kartenstudium P verwenden. Karte, Auftragsfenster, F10-Hilfe und Forschung können bei laufender Simulation sichtbar sein.")
p('Sternatlas','NGC-SQG-01  /  HELIOS-SQG',[20,23,24,25,26,'+research_station'],'Oben TERRAN-I, LUNA-I und ARID-II. Unten BOREAS-III, GLACIA-IV und die Forschungsstation.',"""
GAL-01|Die erste Galaxie ist eine Spirale. HELIOS-SQG ist ihr Stern. Hier liegen die Startmission, zwei Raider, die schwere Korvette und die Station.
TERRAN-I|Erstes Forschungsziel. Auf der Aufnahme ist rechts die kleine LUNA-I sichtbar. Für den Auftrag muss der Scan tatsächlich TERRAN-I nennen.
LUNA-I|Der Mond ist ein eigenes Ziel. Fliege ihn gezielt mit N an, um ihn unabhängig von TERRAN-I zu untersuchen.
ARID-II|Der zweite Planet kann dir beim Anflug seine Nachtseite zeigen. Nutze das Ziel im HUD zur Orientierung.
BOREAS-III|Der große Gasriese mit Ringen eignet sich für einen ersten Fotoflug. Wechsle mit C die Perspektive und öffne dann F7.
GLACIA-IV|Die äußere Eiswelt liefert wie die anderen erstmals gescannten Körper 60 CR. Prüfe die Meldung vor dem Weiterspringen.
SQG-OUTPOST-01|Die Station ist ein dreidimensionales Hindernis. Y übernimmt den Anflug zur Werft. Das Auftragsfenster erreichst du unabhängig von der Position mit H.""","Alle Objekte dieser Seite außer dem Stern und der Station sind über den Körperscan zugänglich. Der Mond besitzt einen eigenen Eintrag in der Karte.")
p('Sternatlas','VELA und AURORA',[28,29,30,31,33,34],'Oben PYRO-I, KRYO-II, UMBRA-III. Unten AETHER-IV, EMBER-I und CINDER-II.',"""
GAL-02  ·  VELA-SQG-02|Die Ringgalaxie um VELA-PRIME enthält vier Planeten. Achte beim Anflug auf den Abfangjäger VELA-CORSAIR. Die ersten beiden Raider für M-02 findest du in GAL-01.
PYRO-I|Gesteinswelt in Sternnähe. Bei einer Warnung Abstand gewinnen. Ein Sprung zu einem Körper richtet dich auf dessen Zentrum aus.
KRYO-II|Eiswelt und Ziel von M-03. Wähle in der Karte ausdrücklich KRYO-II. Wiederhole B, bis der Scan abgeschlossen ist.
UMBRA-III|Der Gasriese hat breite Ringe. Für ein Bild ohne Anzeigen F7 drücken, auf die Verfeinerung warten und mit F8 speichern.
AETHER-IV|Der vierte Planet ist ein eigenständiges Forschungsziel für einen freien Scan. Er schließt den Auftrag für KRYO-II nicht ab.
GAL-03  ·  AURORA-SQG-03|Um SOLIS-MINOR liegen zwei Ziele, die Gesteinswelt EMBER-I und die Eiswelt CINDER-II. Beide lassen sich unabhängig vom Missionsfortschritt besuchen.""","Die drei Startgalaxien bleiben erhalten. Im Verlauf der Simulation entstehen weitere Systeme mit einem Protostern und zwei Planeten. Mehr dazu im Kapitel Forschung.")
p('Forschung','Scans, Sonden und Asteroiden',['+beacon','+asteroid_a','+asteroid_b','+asteroid_c',20,21],'Oben eine Sonde und zwei Felsformen. Unten eine weitere Felsform sowie Anflug und Scan von TERRAN-I.',"""
B  ·  Körperscan|Der Scanner prüft die nächste Oberfläche eines Himmelskörpers außer Sternen. Die Grundreichweite beträgt 65 u. Das markierte Reiseziel ist keine Zielbindung für den Scanner.
Fortschritt|Drücke B viermal in Reichweite. Der Balken unter dem Schiff zeigt den Fortschritt. Bei zu großer Distanz sinkt er mit weiteren Scanversuchen. N springt meist nah genug heran.
Erster Scan|Der erste vollständige Scan eines Körpers bringt 60 CR. Ein erneuter Versuch meldet „bereits gescannt“. Ein passender offener Forschungsauftrag wird dabei automatisch abgeschlossen.
Drei Sonden|Im ersten System liegen sie an den anfänglichen Positionen nahe TERRAN-I, HELIOS-SQG und BOREAS-III. Nähere dich auf weniger als 14 u. Der Kontakt löst einmalig einen Scan und einen Feldpuls aus.
26 Asteroiden|Der Gürtel im ersten System enthält mehrere Felsformen. Die Brocken lenken dein Schiff bei Kontakt ab und können die Sichtlinie zu einem Gegner sowie Geschosse blockieren.
Was sich lohnt|Sonden erhöhen den Scanzähler ohne die 60 CR eines Körperscans. Asteroiden liefern keine Erze. Für ein größeres Budget suche neue Planeten oder fliege Patrouillen.""","Ein sicherer erster Verdienst — 120 CR Startkapital plus 60 CR für TERRAN-I plus 250 CR für M-01 ergeben 430 CR. Ein weiterer Erstscan reicht für die LYNX.")
p('Station','Alle vier Aufträge',10,'H zeigt die Aufträge links, die internen Verbesserungen rechts und unten das gesetzte Flugziel.',"""
Annehmen|H drücken, Zeile anklicken oder mit Auf/Ab bzw. Tab wählen und mit Enter bestätigen. H oder Esc schließt das Fenster. Mehrere Aufträge dürfen zugleich aktiv sein.
M-01  ·  250 CR|Planetenscan TERRAN-I. Ab Start aktiv. Die erste Zeile mit Enter bestätigen, H schließen, mit N springen und mit B scannen. Der Erstscan bringt zusätzlich 60 CR.
M-02  ·  400 CR|Raider abfangen. Nimm den Auftrag vor dem Kampf an. In GAL-01 zählen zwei Abfangjäger. Nutze 3 für den Anflug, L zum Erfassen und K zum Feuern. Wiederhole den Anflug nach dem ersten Abschuss.
M-03  ·  650 CR|VELA-Expedition. Zeile wählen, Enter, H und N. Prüfe KRYO-II und scanne mit B. Der Besuch der Galaxie allein reicht nicht. Ein Erstscan zahlt weitere 60 CR.
M-04  ·  550 CR|Schwere Korvette. Nach Annahme mit 3 zu IRON-VANGUARD fliegen. Ist M-02 noch aktiv, hat die Raider-Patrouille Vorrang. Beende sie zuerst. Der Korvettenabschuss bringt weitere 220 CR.""","Die Prämie wird direkt gutgeschrieben. Ein abgeschlossener Auftrag zahlt einmal. Weitere Abschüsse in wiederholten Patrouillen bringen weiterhin die Abschussprämie.")
p('Station','Credits, Upgrades und Reparatur',['+research_station',18],'SQG-OUTPOST-01 und das Servicefenster der Werft. Die internen Upgrades kaufst du im H-Menü.',"""
Interne Stufen|Unter H kaufst du mit 1 bis 4 sofort die nächste Stufe. Die Werte gelten auch nach einem Schiffswechsel. Jede weitere Stufe kostet mehr. Die Preise unten gelten ab Stufe 0.
1  ·  Hülle|150 CR, danach je Stufe 100 CR mehr. Erhöht das Maximum um 25 Punkte und füllt die Hülle des aktiven Schiffes auf.
2  ·  Schild|180 CR, danach jeweils 110 CR mehr. Erhöht den Höchstwert um 25 und lädt den aktiven Schild voll. Auch die LYNX profitiert davon.
3  ·  Waffe|200 CR, danach jeweils 130 CR mehr. Jede Stufe legt 40 % des Grundschadens auf jeden Laser. Auf Stufe 1 verursacht ein Pulslaser 30,8 Schaden. Raketen bleiben unverändert.
4  ·  Scanner|140 CR, danach jeweils 90 CR mehr. Jede Stufe erweitert die Reichweite um 22,75 u. Stufe 1 erreicht 87,75 u, Stufe 2 erreicht 110,5 u.
R  ·  Reparatur|50 CR für volle Hülle und vollen Schild. Prüfe vorher den Zustand. In der Werft geht es über Y, 6 und zweimal Enter. Die Werft weist eine Reparatur ohne Schaden ab.
Sparziel|M-01 und M-03 bringen inklusive beider Erstscans 1.020 CR. Mit dem Startkapital sind es 1.140 CR. Für die ATLAS fehlen dann noch 310 CR.""","Ein eingebautes Modul gehört zum jeweiligen Schiff, eine interne Verbesserung bleibt beim Piloten. Für ein zweites Schiff musst du die vier internen Stufen nicht erneut kaufen.")
p('Gefecht','Vom Anflug zum ersten Treffer',11,'Erfasstes Ziel vor der ARC. Der Balken unter der Kampfanzeige zeigt die Raketenverriegelung.',"""
3  ·  Patrouille|Versetzt dich etwa 68 u vor einen Gegner, stoppt die bisherige Fahrt und richtet das Schiff aus. Nach Abschüssen ist die Patrouille wiederholbar. Auch ein freier Anflug kann scheitern.
L  ·  Erfassen|Wählt bis 450 u einen sichtbaren Gegner. Nähe und Ausrichtung zählen. Z springt zum nächsten sichtbaren Gegner, U löst die Erfassung. Am Bildschirmrand siehst du die Richtung zum Ziel.
K  ·  Laser|Halte K für eine Schussfolge oder klicke links für einen Schuss. Richte die Nase auf den Gegner. In Vorwärtsrichtung hilft die Zielerfassung beim Vorhalten.
1  ·  Rakete|Warte auf die grüne Freigabe und „Rakete bereit“. Drücke 1 einmal. Vor dem nächsten Start müssen der Werfer nachladen und die Zielverriegelung neu aufbauen.
F8  ·  Automatik|Schaltet automatischen Zielwechsel ein oder aus. Wird ein erfasster Gegner zerstört, verdeckt oder zu weit entfernt, sucht das Spiel ein neues sichtbares Ziel. Du feuerst weiterhin selbst.""","Mit 2 wählst du bei gemischten Werfern den Raketentyp. Nach einem Wechsel die neue Verriegelung abwarten. Die Flugnavigation über T und N bleibt unabhängig.")
p('Gefecht','Feindschiffe und Taktik',['+enemy_interceptor','+enemy_heavy'],'Links der rot markierte Abfangjäger, rechts die gepanzerte schwere Korvette.',"""
RAIDER-ALPHA|Abfangjäger bei HELIOS-SQG. 55 Hülle, 25 Schild, bis 44 u/s. Jeder Treffer verursacht 7 Schaden, das Feuerintervall beträgt 1,05 s. Abschussprämie 120 CR.
RAIDER-BETA|Zweiter Abfangjäger mit denselben Werten in GAL-01. Nutze nach dem ersten Abschuss wieder 3 oder suche ihn mit L und Z. Beide zählen für den aktiven Auftrag M-02.
VELA-CORSAIR|Abfangjäger mit denselben Kampfwerten und 120 CR Prämie in GAL-02. Er zählt nicht für den Auftrag bei HELIOS-SQG.
IRON-VANGUARD|Schwere Korvette in GAL-01. 140 Hülle, 75 Schild, bis 28 u/s. 13 Schaden je Schuss im Abstand von 1,45 s. Der Abschuss bringt 220 CR. Halte mit seitlichem Schub Abstand.
Verhalten|Außerhalb von 240 u patrouillieren die Gegner. Innerhalb verfolgen sie dich, ab 150 u greifen sie an. Unter 28 u weichen sie zurück. Bei weniger als 22 % Hülle versuchen sie zu fliehen.
Deckung|Station, Himmelskörper und Asteroiden unterbrechen die Sichtlinie. Fliege seitlich heraus und drücke erneut L. Bei einem Verlust über 450 u musst du zunächst näher heran.""","Ein Abfangjäger hat anfangs zusammen 80 Schild- und Hüllenpunkte. Eine Photonenrakete plus ein normaler Pulstreffer liefern 90 Schaden, wenn beide treffen.")
p('Werft','Kaufen, einbauen und wechseln',13,'Links die drehbare Vorschau, rechts der Katalog. „Aktiv“ zeigt das aktuell geflogene Schiff.',"""
Y  ·  Andocken|Y bringt dich aus dem Flug oder H-Menü zur Station, stoppt die Bewegung und öffnet die Werft. Hier ruht die Simulation. Esc schließt die Werft. Du startest nun in Stationsnähe.
1 bis 7  ·  Register|1 Schiffe, 2 Laser, 3 Raketen und Munition, 4 Schilde, 5 Antrieb, 6 Service, 7 Montage. Tab wechselt zum nächsten Register. A und D drehen die Vorschau.
Kaufen|Mit Auf/Ab wählen. Prüfe den Preis und bei Modulen mit Links/Rechts den Steckplatz. Enter zeigt die Bestätigung. Erneut Enter kauft. Esc bricht eine offene Bestätigung ab.
E  ·  Ausrüsten|Unter 1 wechselt E zu einem eigenen Schiff. Bei einem eigenen Schiff funktioniert auch Enter. Im Modulregister montiert E ein gekauftes Teil. Ein ersetztes Modul wandert ins Lager.
X  ·  Ausbauen|Wähle unter 7 eine belegte Position. X oder Enter baut das Teil aus. X funktioniert auch direkt auf den Modulseiten. Beim Schiffswechsel bleiben Teile und Munition an Bord.""","Erster Umbau der ARC — Y, 4, zweimal Enter, E, dann 7. Prüfe den Eintrag S1. Das Flux-Schild kostet 105 CR. Von den anfänglichen 120 CR bleiben 15 CR.")
p('Flotte','ARC und LYNX',['+spaceship','*fighter17','*spaceship_rig','*fighter17_rig'],'Links die ARC, rechts die LYNX. Oben die Grundmodelle, unten Beispiele mit angebauter Ausrüstung.',"""
ARC  ·  Forschung|Startschiff, bereits im Hangar. 100 Hülle, 60 Schild, Beschleunigung 100 %, Drehgeschwindigkeit 100 %. Magazin je Typ 10. Masse 1, Kameradistanz 14 u, Kollisionsradius 3,1 u.
ARC  ·  4 Plätze|L1 Laser, R1 Werfer, S1 Schild, B1 Booster. Du kannst jede Modulklasse gleichzeitig testen. Das ist besonders nützlich für den ersten Stationsbesuch.
LYNX  ·  Jäger|480 CR. 72 Hülle, 48 Schild. Mit 132 % Beschleunigung und 136 % Drehgeschwindigkeit ist die LYNX das wendigste Schiff. Magazin je Typ 6. Masse 0,74, Kameradistanz 11 u, Radius 2,7 u.
LYNX  ·  3 Plätze|L1 Laser, R1 Werfer, B1 Booster. Es gibt keinen S-Platz. Ein internes Schildupgrade unter H bleibt möglich. Nutze die Wendigkeit, um aus der Schusslinie zu geraten.""","Alle vier Schiffe werden mit einem Pulslaser, einem Photonenrohr und vier Photonenraketen übernommen. Weitere Teile in den Abbildungen zeigen mögliche Ausbauten.")
p('Flotte','ATLAS und ORION',['*corvette17','*titan17','*corvette17_rig','*titan17_rig'],'Links die ATLAS, rechts die ORION. Die unteren Ansichten zeigen die Positionen externer Module.',"""
ATLAS  ·  Korvette|1.450 CR. 190 Hülle, 115 Schild. Beschleunigung 83 %, Drehgeschwindigkeit 76 %. Magazin je Typ 16. Masse 1,9, Kameradistanz 21 u, Kollisionsradius 5,1 u.
ATLAS  ·  6 Plätze|L1 und L2, R1, S1, B1 und B2. Zwei Pulslaser treffen zusammen für 44 Basisschaden. Zwei Booster erhöhen den Schub bei gedrückter Umschalttaste.
ORION  ·  Schlachtschiff|3.200 CR. 355 Hülle, 210 Schild. Beschleunigung 59 %, Drehgeschwindigkeit 48 %. Magazin je Typ 24. Masse 3,6, Kameradistanz 34 u, Kollisionsradius 8,7 u.
ORION  ·  8 Plätze|L1/L2, R1/R2, S1/S2, B1/B2. Montiere Photonenrohr und Sucher-Rampe parallel, um im Flug mit 2 zu wechseln. Zwei Prisma-Schilde ergeben vor Upgrades 370 Schildpunkte.""","Alle Leistungsangaben beziehen sich auf die ARC. Die Reserven und Drehgeschwindigkeiten unterscheiden sich, die Geschwindigkeitsgrenzen sind für alle vier Schiffe gleich.")
p('Ausrüstung','Laser und Energie',['*pulse17','*heavy17'],'Links der Pulslaser mit türkiser Mündung, rechts der schwere Laser mit orangefarbener Mündung.',"""
Pulslaser  ·  95 CR|22 Grundschaden, 4 Energie pro Schuss. Schussabstand 0,20 s. Nennreichweite 300 u bei einer Projektilgeschwindigkeit von 210 u/s. Gut für kurze Feuerstöße und schnelle Ziele.
Schwerer Laser  ·  230 CR|52 Grundschaden, 10 Energie pro Schuss. Schussabstand 0,43 s. Nennreichweite 420 u bei 260 u/s. Der schnellere Schuss erleichtert Treffer auf größere Entfernung.
Einbau|Drücke Y und 2. Wähle die Laserzeile und mit Links/Rechts L1 oder L2. Kaufe bei Bedarf mit zweimal Enter. E montiert das Teil. Unter 7 kannst du den Einbau überprüfen.
Doppelsalve|Alle montierten Laser feuern gleichzeitig. Der Energiebedarf addiert sich. Der langsamere Laser bestimmt den Schussabstand. Ein gemischtes Paar braucht 14 Energie für 74 Basisschaden.
Energie fehlt|Der Speicher fasst 100 Punkte und lädt mit 16 Punkten pro Sekunde. Reicht die Energie nicht für die ganze Salve, löse K und warte kurz. Laser verbrauchen keine Raketenmunition.
Treffer setzen|Jeder Schuss startet an seiner eigenen Mündung und übernimmt die Bewegung des Schiffs. Ein Gegner direkt hinter der Station ist verdeckt, auch wenn die Entfernung ausreichen würde.""","„Laser aus“ bedeutet, dass kein Laser montiert ist. „Laser lädt“ zeigt die kurze Schusspause. „Energie fehlt“ erfordert eine längere Feuerpause.")
p('Ausrüstung','Werfer und Lenkflugkörper',['*photonrack17','*seekerack17','*photon17','*seeker17'],'Links Photonenrohr und Photonenrakete. Rechts Sucher-Rampe und Sucherrakete. Oben siehst du die Werfer.',"""
Photonenrohr  ·  130 CR|Photonenrakete für 16 CR pro Stück. 68 Schaden, 240 u Startreichweite, 0,45 s zum Verriegeln. Nachladezeit 1,0 s. Geschwindigkeit 95 u/s, Flugzeit bis 3,6 s.
Sucher-Rampe  ·  270 CR|Sucherrakete für 28 CR pro Stück. 88 Schaden, 330 u Startreichweite, 0,70 s zum Verriegeln. Nachladezeit 1,6 s. Geschwindigkeit 82 u/s, Flugzeit bis 5,5 s. Sie dreht schneller zum Ziel.
Munition kaufen|Unter Y und 3 sind die ersten beiden Zeilen Werfer. Die dritte Zeile kauft eine Photonenrakete, die vierte eine Sucherrakete. Zweimal Enter je Ladung. Jeder Typ hat sein eigenes Magazin.
Nach dem Start|Eine Rakete behält ihr ursprüngliches Ziel, auch wenn du Z drückst. Bei Zielverlust fliegt sie geradeaus weiter. Hindernisse können sie abfangen. Maximal acht eigene Raketen sind gleichzeitig unterwegs.""","Ein Werferkauf enthält keine zusätzliche Ladung. Kaufe beim Umstieg auch passende Munition. Prüfe R1 oder R2 unter Montage und im Flug die Anzeige „Photon“ oder „Sucher“.")
p('Ausrüstung','Schilde und Booster',['*shield17','*boost17'],'Die beiden Schildvarianten teilen sich das linke Modell. Beide Booster verwenden das rechte Modell.',"""
Flux-Schild  ·  105 CR|Erhöht die maximale Schildstärke um 35. Auf der ARC wächst sie so von 60 auf 95. Das Modul braucht S1 oder S2.
Prisma-Schild  ·  300 CR|Erhöht die maximale Schildstärke um 80. Auf der ATLAS ergibt das 195 vor internen Verbesserungen. Bei der ORION addieren sich beide Schildmodule.
Schild aufladen|Ein neues Modul erweitert die Kapazität. Warte im Flug auf Regeneration oder nutze eine Reparatur. Beim Ausbau sinkt der aktuelle Wert gegebenenfalls auf das neue Maximum.
Drift-Booster  ·  85 CR|Erhöht die Schubkraft mit gedrückter Umschalttaste um 18 %. Geeignet für eine schnelle Kurskorrektur. Montage auf B1 oder B2.
Nova-Booster  ·  245 CR|Gibt 38 % mehr Boostschub. Zwei Nova-Booster auf ATLAS oder ORION ergeben zusammen 76 % zusätzlich. Der normale Schub und die Höchstgeschwindigkeit bleiben gleich.
Kombination|Mit Drift und Nova beträgt der Boostfaktor 156 %. Drücke Y, dann 5 und wähle den B-Platz. Für das Bordradio in der Werft den Punkt drücken.""","Bei „Inkompatibel“ zuerst den Platz prüfen. L steht für Laser, R für Raketenwerfer, S für Schild und B für Booster. Die Nummer unterscheidet gleichartige Plätze.")
p('Werft','Umbau und Lager verwalten',19,'Register 7 zeigt die tatsächlich belegten Plätze. Ein Teil im Lager wirkt erst nach der Montage.',"""
Ein Teil übertragen|Öffne auf dem bisherigen Schiff 7. Markiere den Platz und drücke X. Wechsle über 1 und E zum anderen Schiff. Wähle das Modul im passenden Register und drücke E.
Beispiel ATLAS|Das neue Schiff hat schon einen Pulslaser. Kaufe unter 2 einen zweiten für 95 CR. Wähle L2 und drücke E. Kontrolliere unter 7, ob L1 und L2 belegt sind.
Beispiel ORION|Lass das Photonenrohr auf R1. Kaufe unter 3 eine Sucher-Rampe für R2 und eine Sucherrakete. Die Erweiterung kostet 298 CR. Im Flug wechselt 2 zwischen beiden Typen.
Lager und Hangar|Das Lager ist schiffsübergreifend. Ab 99 eingelagerten Teilen derselben Sorte sind weitere Käufe gesperrt. Munition, Zustand und montierte Teile bleiben beim Schiff.
Fehlkauf vermeiden|Ein weiterer Druck auf Enter kann einen Kauf bestätigen. Bei Unsicherheit Esc verwenden. Es gibt keinen Verkaufs- oder Rückerstattungsknopf. Sichere vor großen Umbauten mit F5.""","„Bereits montiert“ bei einem zweiten gleichen Modul bedeutet oft, dass noch der erste Platz ausgewählt ist. Mit Rechts auf den zweiten passenden Platz gehen.")
p('Forschung','Das Universum beobachten',36,'Forschungsansicht. Die rechte Spalte enthält die Graphenergie, lokale Gravitation und Zahl der Galaxien.',"""
V / Tab  ·  O|V oder Tab öffnet und schließt die Forschungsanzeige. O schaltet die Bahnanzeige für den normalen Flug um. In der Forschung sind die Bahnen unabhängig davon sichtbar.
A bis E im Fenster|Die Buchstaben bezeichnen Informationszeilen. Sie zeigen den gemeinsamen SubQG-Graphen, seine Energie, die Beschleunigung am Schiff sowie vorhandene und neu entstandene Galaxien.
G  ·  F3|G schaltet die Gravitation am Schiff um. F3 wechselt zwischen C2-BLEND und EMERGENT-CROSSOVER. Beobachte dieselbe Region mit beiden Einstellungen und vergleiche die angezeigte Beschleunigung.
J  ·  I|J injiziert einen Puls in das Modellfeld. I schaltet den Schutz der Forschungshülle gegen gegnerische Treffer und Sternschaden um. Kollisionen können das Schiff weiter ablenken.
Zeitrate|Mit Plus und Minus am Ziffernblock änderst du die kosmische Rate in Schritten um Faktor 1,5 zwischen 0,25× und 16×. Die Tasten = und Minus funktionieren ebenfalls. Auf der Karte steuerst du damit den Zoom.""","Die Anzeige beschreibt ein Spielmodell. Der Wert für Graphenergie ist unabhängig vom Energievorrat der Laser. Sternplasma und sichtbare Partikel dienen der Darstellung.")
p('Forschung','Neue Galaxien entdecken',[35,8],'Eine Galaxie aus der Ferne und die Kartenansicht. Neue Galaxien erhalten eigene Einträge und Reiseziele.',"""
Ausgangslage|Du beginnst mit drei Galaxien. Die laufende Simulation kann bis zu 64 Galaxien im selben Universum erzeugen. Das geschieht auch während normaler Flüge.
Bedingungen|Die erste Entstehung ist ab kosmischer Zeit 16 bei einer Graphenergie über 0,25 möglich. Für jede weitere steigt die Zeitschwelle um 22. Ein einzelner Puls garantiert keine neue Galaxie.
Abstand halten|Bei weniger als 38 u Abstand zur nächsten Oberfläche begrenzt das Spiel die effektive kosmische Rate auf 0,12×. Zum Beobachten in freien Raum fliegen, Pause lösen und mit V die Zahl prüfen.
Neue Ziele|Ab GAL-04 erscheinen GENESIS-Systeme. Das vierte enthält den Protostern NOVA-04 und die Welten PROTO-I-4 und PROTO-II-4. Die Nummern folgen dem jeweiligen System.
Expedition|Öffne M und gehe mit Rücktaste in die Übersicht. Gehe mit Tab zum neuen Eintrag, drücke Enter und wähle einen Planeten. Mit T und N reisen, mit B scannen und mit F5 sichern.
Experiment|Speichere vor dem Versuch. Vergleiche die Bewegung nach einem Puls oder einem Modellwechsel. F9 lädt den letzten gesicherten Stand, sofern du ihn nicht zwischenzeitlich überschrieben hast.""","Die kosmische Zeitskala beschleunigt die Entwicklung des Universums. Schiffssteuerung und Waffentakt behalten ihren eigenen Zeitablauf.")
p('Grafik','F1 und die Grafikmodi',3,'Die gelbe Zeile in der F10-Hilfe zeigt die aktuelle F1-Stufe. Hier ist „Niedrig“ gewählt.',"""
F1  ·  Detailstufe|Im Flug einmal drücken. Bei normalem Start folgt auf Hoch erst Niedrig, dann Mittel, dann wieder Hoch. Die Meldung bestätigt den Wechsel. F10 zeigt die aktuelle Stufe auch später an.
Was verändert sich?|Niedrig zeichnet 500 Hintergrundsterne und die Hälfte der Galaxiepartikel. Mittel zeichnet 1.000 und drei Viertel, Hoch den vollen Bestand. Auch Kugelauflösung, Corona und Effektdichte variieren.
F6  ·  Strahlen|Beendet Live-Pathtracing und schaltet die Strahlen der Standardgrafik um. Für Strahlschatten und Reflexionen der Modelle muss zusätzlich Hoch gewählt sein.
F11  ·  Live-Pathtracing|Schaltet zwischen laufendem Pathtracing und Standardgrafik um. Für die Schiffsmodelle verwendet Pathtracing hohe Details. Bei Bewegung können kurz Rauschen und Spuren auftreten.
F2  ·  F4|F2 schaltet VSync um. F4 durchläuft 100, 125, 150, 175 und 200 % für die Oberfläche. Die Fenstergröße begrenzt die tatsächlich darstellbare Skalierung.""","Wenn die Bildrate einbricht, schalte zuerst mit F11 auf Standardgrafik und wähle mit F1 Mittel. Für die Bildqualität eines einzelnen Standbilds nutze F7.")
p('Grafik','Fotomodus und Bildschirmfotos','orion-photo','Die ORION als gerendertes Foto ohne Instrumente. Im Fotomodus erhält F8 eine andere Funktion.',"""
Bild vorbereiten|Wähle die Perspektive vor der Aufnahme mit C. Richte das Bild mit gedrückter rechter Maustaste aus. Für eine Aufnahme im Gefecht drücke F7, solange Schuss oder Explosion sichtbar sind.
F7  ·  Foto|Die Simulation hält an. Das Bild sammelt weitere Stichproben pro Pixel. Die Titelleiste zeigt den Fortschritt. Eine Größenänderung des Fensters startet die Berechnung neu.
F8  ·  Foto speichern|Speichert im Fotomodus ein BMP ohne HUD unter photos. Der Dateiname beginnt mit path_ und enthält die Stichprobenzahl. Du kannst mehrfach speichern. --pathtrace --samples=64 startet direkt mit automatischer Aufnahme bei 1 und 64 Stichproben.
F7 / Esc  ·  Zurück|Verlasse den Fotomodus mit F7 oder Esc. Im normalen Flug schaltet F8 wieder den automatischen Zielwechsel um.
F12  ·  Bildschirmfoto|Erfasst die sichtbare Spielansicht einschließlich HUD oder geöffnetem Menü als flight17_…bmp im Ordner photos. Das ist die passende Wahl für eine Karte, einen Werftzustand oder einen Fehlerbericht.""","Warte für ein ruhigeres Foto. In den ersten 31 Stichproben glättet ein abnehmender Filter das Bild. Ab 32 Stichproben siehst du die bisherige Berechnung ohne diesen Filter.")
p('Audio','Bordradio und Spielton','radio','Manuelle Wahl von Vector Strike 2. Rechts oben steht die Musiklautstärke, die Leiste zeigt den Fortschritt.',"""
Punkt oder 5|Punkt öffnet und schließt das Radio. Außerhalb der Werft öffnet auch 5 das Radio. Im Fotomodus zunächst zurückkehren. Die Radioliste hält den Flug an.
1 / 2  ·  Menü|Orbital Engagement 1 und 2 spielen im Hauptmenü und bei offenen Spielmenüs, auch in Forschung, Pause und Foto. Die Menümusik hat in der Automatik Vorrang.
3 / 4  ·  Flug|Radar Lock Engaged 1 und 2 begleiten den freien Flug. Die beiden Titel einer Kategorie wechseln sich mit Überblendung ab.
5 / 6  ·  Kampf|Vector Strike 1 und 2 begleiten das Gefecht. Nach rund sechs Sekunden ohne neue Kampfaktivität kehrt die Flugmusik zurück.
Manuell wählen|Im Radio die Titelnummer drücken oder mit Auf/Ab und Enter wählen. Ein manuell gewähltes Stück wiederholt sich auch nach einem Neustart. A auf der Tastatur oder die erste Zeile aktiviert die Automatik. Esc schließt das Radio.""","Links und rechts ändern die Musik in 5er-Schritten. 8 und 9 regeln Effekte in 10er-Schritten. 0 schaltet den Gesamtton aus oder ein. Vorgaben sind 35 % Musik und 70 % Effekte.")
p('Gamepad','Steuerung im Flug',['hybrid04','loop02'],'Das rechte Tastenfeld im Flug. Doppelte Tastenangaben nennen zuerst Nintendo bzw. Rock Candy, dann Xbox.',"""
Verbinden|Schließe den Controller an, aktiviere das Spielfenster und lasse beide Sticks, Trigger und Schultertasten einmal los. Die analoge Steuerung wird erst in Neutralstellung freigegeben.
Sticks|Links vor und zurück für Schub, seitlich zum Versetzen. Rechts steuert die Blickrichtung. Linken Stick hineindrücken zum Sinken, rechten zum Steigen.
Schultern|L/R bzw. LB/RB rollen das Schiff. ZL bzw. LT verstärkt den Schub. ZR bzw. RT feuert die Laser. Halten für Dauerfeuer.
Aktionstasten|Links Y/X erfasst ein Ziel. Oben X/Y wechselt den Gegner. Rechts A/B löst die Erfassung. Unten B/A startet eine Rakete, sobald der Werfer bereit ist.
Steuerkreuz|Oben bringt dich zur Patrouille, unten öffnet die Aufträge, links die Werft und rechts die Karte.
Plus / Start|Kurz drücken und loslassen pausiert den Flug oder setzt ihn fort. Minus bzw. Back allein zeigt die Hilfe. Auch beide Tasten gemeinsam rufen die Hilfe auf.
Rock Candy|Im Hauptmenü und Flug kannst du die Aufnahmetaste mit dem Quadrat und Kreis wie Minus verwenden. Die Home-Taste übernimmt dort auch die Funktion von Plus. Für die Hilfe genügt die Aufnahmetaste allein.""","Bei abweichender Beschriftung orientiere dich an der Position im rechten Tastenfeld. Beispiel für den ersten Kampf — Kreuz oben, linke Aktionstaste, rechter Trigger, untere Aktionstaste.")
p('Gamepad','Kombinationen und Menüs','pad-yard','Die Werft mit Nintendo-Belegung. Die vier Aktionstasten erhalten je nach geöffnetem Fenster andere Aufgaben.',"""
Minus / Back halten|Im Flug unten scannen, links Werfertyp wechseln, oben automatischen Zielwechsel umschalten, rechts zum Hauptmenü. Mit gehaltenem Minus den linken Stick drücken öffnet im Flug oder Hauptmenü das Radio.
Mit Steuerkreuz|Minus bzw. Back weiter halten. Oben speichert, unten öffnet den Fotomodus, links die Forschungsansicht und rechts springt zum gesetzten Ziel.
Hauptmenü / H|Mit dem Kreuz wählen, unten bestätigen. Im Hauptmenü lädt die linke Aktionstaste, rechts setzt einen laufenden Flug fort. In H öffnet links die Werft, oben repariert und rechts schließt.
Karte|Schultern wechseln das Objekt. Kreuz hoch/runter zoomt, links/rechts dreht. Unten fokussiert, links setzt das Ziel, oben springt, rechts schließt. Back führt ins Universum, linker Stickdruck zentriert.
Werft|Plus wechselt das Register. Kreuz hoch/runter wählt die Zeile, links/rechts den Platz. Schultern drehen. Unten bestätigt, links montiert oder wechselt, oben baut aus. Rechts bricht ab oder verlässt die Werft.
Radio / Foto|Im Radio wählt das Kreuz den Titel und regelt die Lautstärke. Unten bestätigt oder speichert im Foto, rechts schließt. Für Grafikoptionen, Laden mit F9 und F12 die Tastatur nutzen.""","Beim Wechsel zwischen Fenstern Minus loslassen. Wenn der Stick nicht reagiert, Spielfenster anklicken, alle Achsen loslassen und das Gamepad bei Bedarf neu verbinden.")
p('Spielstand','Speichern und wieder einsteigen',22,'Nach der Meldung „Gespeichert!“ kannst du später über das Hauptmenü oder mit F9 fortsetzen.',"""
F5  ·  Speichern|Im Flug F5 drücken und auf die Bestätigung warten. Gespeichert wird in saves/genesis_save_v17.subqgsave beim gestarteten Spiel. Das nächste Speichern ersetzt diesen Stand.
F9  ·  Laden|Lädt den letzten Stand und verwirft den seither ungesicherten Fortschritt. Alternativ im Hauptmenü 2 wählen. Bei „Kein gültiger Spielstand“ zuerst die Datei und den gestarteten Ordner prüfen.
Was bleibt?|Welt, Reiseziel, Bewegung, Credits, Körperscans, Aufträge, Ausbaustufen, Hangar, Lager und Munition bleiben erhalten. Gegner neu erfassen. Laufende Schüsse werden verworfen.
Neues Gerät|Kopiere den Ordner saves aus deinem V17-Spiel neben die ausführbare Datei. Prüfe, ob dein Konto dort schreiben darf. Starte das Spiel und wähle im Hauptmenü 2.
Eigene Sicherung|Beende das Spiel und kopiere den ganzen Ordner saves für ein zweites Profil. Beim Umzug auch photos separat sichern. Musik und Effekte speichern ihre Einstellungen in music17.cfg und sound17.cfg.""","Vor dem Kauf eines teuren Schiffs oder einem riskanten Flug speichern. Wenn du eine ältere Runde behalten möchtest, sichere sie vor dem nächsten F5 außerhalb des Spielordners.")
p('Einstellungen','Startprofile und Fehlerhilfe',['low08','dxr08'],'Dieselbe Schiffsperspektive mit unterschiedlichen Renderverfahren. Die Startprofile liegen im Windows-Paket.',"""
Normaler Start|START_GENESIS_FLIGHT.cmd startet auf Hoch. Über F1 wählst du im Flug eine niedrigere Stufe. Die Einstellung gilt für die laufende Sitzung.
Mehr Bildrate|START_FLUESSIG.cmd startet auf Mittel. Für wenig Grafikleistung ist auch der Startparameter --low möglich. --no-rays schaltet Modellstrahlen der Standardgrafik aus.
Strahlen erhalten|START_HYBRID_LEICHT.cmd beschränkt die Reflexionen auf eine Stufe. START_LIVE.cmd startet mit Live-Pathtracing. Mit --bounces=2 wählst du zwei Reflexionsstufen für Hybridgrafik. Möglich sind 1 bis 6.
Renderverfahren|--gl-only nutzt den OpenGL-Pfad. --dxr fordert DXR für Live-Pathtracing an und kann bei fehlender Unterstützung abbrechen. Starte in diesem Fall wieder ohne diesen Zusatz.
Kein Ton|Aktiviere das Fenster, prüfe die Windows-Ausgabe und 0. Im Radio mit Rechts Musik erhöhen, für Effekte 9 drücken. Bei „Fehlt“ das vollständige Paket entpacken. --no-audio startet stumm.
Effekte erkennen|Die 26 Klangbausteine begleiten unter anderem Triebwerke, Boost, Stationsbetrieb, Menüeingaben, Scan, Sprung, Zielerfassung, Verriegelung, Laser, Raketen, Einschläge, Warnungen und Belohnungen.
Tasten reagieren anders|Schließe zuerst das aktive Fenster. In der Karte zoomt Plus. In der Werft wechselt 5 zum Antrieb. Im Fotomodus speichert F8 ein Bild. Im Hauptmenü beendet Esc das Spiel.""","Beispiel für PowerShell im entpackten Spielordner — .\\START_GENESIS_FLIGHT.cmd --low --gl-only. Das Spiel benötigt zum Fliegen und Musikhören keine Internetverbindung.")
p('Nachschlagen','F1 bis F12 auf einen Blick',[2,4,5],'Drei aufeinanderfolgende F1-Wechsel im selben Flug. Links Niedrig, in der Mitte Mittel, rechts Hoch.',"""
F1  ·  Grafikqualität|Hoch → Niedrig → Mittel → Hoch. Die Stufe erscheint kurz im Flug und dauerhaft in der geöffneten F10-Hilfe.
F2  ·  VSync|Synchronisation der Bildausgabe mit dem Bildschirm umschalten.
F3  ·  Gravitation|Das Rechenmodell wechseln. G schaltet den Einfluss am Schiff um.
F4  ·  UI-Größe|Die nächste von fünf Skalierungsstufen wählen.
F5  ·  Speichern|Aktuellen Flug in den V17-Spielstand schreiben.
F6  ·  Raytracing|Live-Pathtracing verlassen und die Strahlen der Standardgrafik umschalten. Für Modellstrahlen auf Hoch stellen.
F7  ·  Foto|Angehaltenes Motiv berechnen oder zum Flug zurückkehren.
F8  ·  Zwei Funktionen|Im Flug automatischen Zielwechsel umschalten. Im Fotomodus ein Foto ohne HUD speichern.
F9  ·  Laden|Den letzten Spielstand wiederherstellen.
F10  ·  Hilfe|Im Hauptmenü und Flug die Kurzbelegung öffnen oder schließen.
F11  ·  Pathtracing|Zwischen Live-Pathtracing und Standardgrafik wechseln.
F12  ·  Bildschirmfoto|Ansicht samt Instrumenten oder geöffnetem Menü als BMP aufnehmen.""","Die Funktionstasten gelten für die Flugansicht, sofern nichts anderes angegeben ist. Bei einer Tastatur mit Medienfunktionen gegebenenfalls Fn zusammen mit der F-Taste drücken.")
p('Nachschlagen','Tastatur und Maus im Flug',[12,30],'Vom Gefecht zum Ringplaneten. Die Funktionen wechseln mit dem aktiven Menü.',"""
W / S  ·  A / D|Vorwärts und rückwärts, nach links und rechts versetzen.
Leertaste / R  ·  Strg / F|Steigen und sinken. Für Strg die linke Taste verwenden.
Pfeile  ·  Q / E|Nicken und drehen, nach links und rechts rollen. Alternativ rechte Maustaste halten und die Maus bewegen.
Umschalt  ·  X  ·  C|Boost halten, Stabilisierung umschalten, freie Kamera wechseln.
M  ·  T  ·  N  ·  B|Karte öffnen, Reiseziel wechseln, springen, nächsten Körper scannen.
H  ·  Y  ·  3|Station und Aufträge öffnen, zur Werft versetzen, Patrouille anfliegen.
L  ·  Z  ·  U|Gegner erfassen, Gegner wechseln, Ziel lösen.
K  ·  Linksklick  ·  1 / 2|Laser halten oder einzeln feuern. 1 startet eine Rakete, 2 wechselt bei Mischbestückung den Werfertyp.
V / Tab  ·  O  ·  J|Forschungsansicht, Umlaufbahnen und SubQG-Puls.
G  ·  I  ·  Num + / −|Gravitation, Schutz der Forschungshülle und kosmische Zeitrate.
5 / Punkt  ·  8 / 9  ·  0|Bordradio öffnen, Effekte leiser oder lauter, Gesamtton umschalten.
P  ·  Esc  ·  Pos1|Pause, Hauptmenü, Schiff zurücksetzen. Rücktaste setzt ebenfalls zurück. In der Karte zentriert Pos1 und Rücktaste öffnet die Übersicht.""","Im PDF führt „Inhalt“ rechts oben zur Kapitelwahl. Unten links geht es zur vorherigen Seite, unten rechts zur nächsten. Die Lesezeichen öffnen jedes Thema direkt.")
p('Praxis','Von der ARC zur ORION',['hybrid07','hybrid16'],'Ein möglicher Weg zum Schlachtschiff. Die Rechnung setzt voraus, dass du unterwegs keine Credits ausgibst.',"""
Start  ·  120 CR|Bleibe für die ersten Flüge bei der ARC. Spare Raketen, wenn du lieber mit K feuerst. Ein Ausbau ist für die Teilnahme an den Aufträgen nicht erforderlich.
M-01  ·  430 CR|Scanne TERRAN-I. Prüfe, ob die Station bei M-01 „Erledigt“ zeigt. Mit F5 sichern.
M-02  ·  1.070 CR|Auftrag annehmen und zwei Raider in der ersten Galaxie ausschalten. Dazu kommen zweimal 120 CR und einmal 400 CR.
M-03  ·  1.780 CR|KRYO-II zum ersten Mal scannen. Der Scan und die VELA-Expedition bringen zusammen weitere 710 CR.
M-04  ·  2.550 CR|IRON-VANGUARD nach der Annahme besiegen. 220 CR Abschussprämie und 550 CR für den Auftrag werden gutgeschrieben.
Patrouillen  ·  3.270 CR|Sechs weitere Raider zu je 120 CR reichen für die fehlenden 650 CR. Nutze wiederholt 3 und L. Andere Erstscans bringen je 60 CR. Prüfe nach Ausgaben den tatsächlichen Kontostand.
Kauf  ·  70 CR übrig|Drücke Y, dann 1. ORION auswählen, zweimal Enter und E drücken. Prüfe unter 7 die Startausrüstung. Esc verlässt die Werft. Mit F5 den neuen Hangar sichern.""","Du kannst nach den vier Aufträgen weiterfliegen, neue Systeme untersuchen, zusätzliche Schiffe ausrüsten, Patrouillen wiederholen und eigene Fototouren unternehmen.")
head(1,'Genesis Flight V17')
box(0,0,W,H,navy)
pic('orion-photo',0,225,W,436,True)
box(37,44,55,4,aqua)
txt(37,79,'SUBQG    /    KR RESEARCH LABS',13,'B',aqua)
txt(34,159,'GENESIS FLIGHT',62,'B','#FFFFFF')
txt(37,202,'Pilotenhandbuch     /     Windows   V17',23,'L','#FFFFFF')
txt(36,713,'Vom ersten Scan bis zum Schlachtschiff',23,'B','#FFFFFF')
txt(37,748,'Flugschule     •     Sternatlas     •     Flotte     •     Waffen     •     Gamepad',13,'R',aqua)
txt(37,804,'ZUM INHALT    →',12,'B',gold);link(2,0,0,W,H)
c.showPage()
head(2,'Inhalt')
box(0,0,W,H,navy)
txt(36,48,'GENESIS FLIGHT    /    V17',11,'B',aqua)
txt(35,100,'Inhalt',37,'B','#FFFFFF')
txt(36,132,'Wähle ein Thema. Die Seitenzahlen führen direkt zum jeweiligen Abschnitt.',12,'R','#FFFFFF')
for i,page in enumerate(pages):
    x=36+i//16*271;y=178+(i%16)*37
    txt(x,y,f'{i+3:02}',11,'B',gold)
    txt(x+26,y,page[1],min(11.5,222/fm.stringWidth(page[1],'B',1)),'B','#FFFFFF')
    box(x,y+13,246,.55,'#335065');link(i+3,x,y-19,248,35)
txt(36,795,'SCHNELLZUGRIFF',10,'B',aqua)
for x,t,i in [(155,'F1 bis F12',32),(270,'Gamepad',next(i for i,d in enumerate(pages,3) if d[0]=='Gamepad')),(389,'Erster Start',3)]:
    txt(x,795,t,12,'B','#FFFFFF');link(i,x,770,105,38)
c.showPage()
assert len(pages)<=32
for n,d in enumerate(pages,3):draw(n,d)
c.save()
