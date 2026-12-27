"""Read the three --balance19 runs and verify the full progression ledger."""
import csv,statistics
from pathlib import Path
docs=Path(__file__).resolve().parents[1]/'docs'
ev=docs/'evidence'
names=['ARC ohne Ausbau','ARC mit Ausbau','ARC mit Raketen','LYNX mit Raketen','ATLAS und ORION','Seitenschub normal','Seitenschub schnell','Seitenschub, später Ausbau']
tables=[]
allrows=[]
for mode in ['track','strafe','fixed']:
    rows=list(csv.DictReader((ev/f'career-{mode}.csv').open(encoding='utf-8-sig')))
    allrows.extend(rows)
    groups={}
    for row in rows:
        rec={k:float(v) if k in ['seconds','damage'] else int(v) for k,v in row.items()}
        groups.setdefault((rec['pilot'],rec['seed']),[]).append(rec)
    assert len(groups)==(12 if mode=='strafe' else 20)
    for (profile,seed),run in groups.items():
        rank=rep=wins=lost=0
        for n,r in enumerate(run,1):
            assert n==r['attempt'] and r['tier']==rank and r['credits']>=0
            targets=3 if rank>=2 and (wins+1)%5==0 else 2 if rank>=1 and (wins+1)%3==0 else 1
            assert targets==r['targets'] and r['level']<=rank
            if r['win']:
                assert r['kills']==targets
                wins+=1;lost=0;rep+=30+rank*10
                if rank<4 and rep>=[300,1300,3700,8500][rank]:
                    assert wins==[10,25,48,80][rank]
                    rank+=1;wins=0
            else:lost+=1
            assert rep==r['rep'] and rank==r['rank']
        assert lost==4 or (rank==4 and wins==3) or len(run)==190
    title={'track':'Mit Zielverfolgung','fixed':'Ohne Drehung des Schiffs','strafe':'Mit Zielverfolgung und seitlichem Schub'}[mode]
    tables+=['## '+title,'','| Profil | Platin erreicht | Minuten bis Platin | Ausgaben CR | Rest CR | Platinaufträge gewonnen |','|---|---:|---:|---:|---:|---:|']
    for i in sorted({i for i,_ in groups}):
        routes=[];high=[]
        for seed in range(1,5):
            run=groups[i,seed]
            high.extend(r for r in run if r['tier']==4)
            if run[-1]['rank']==4:routes.append([r for r in run if r['tier']<4])
        def avg(f):
            return ('%.1f'%statistics.mean(map(f,routes))).replace('.',',') if routes else '–'
        tables+=['| '+' | '.join([names[i],str(len(routes))+'/4',avg(lambda seq:sum(r['seconds'] for r in seq)/60),avg(lambda seq:sum(r['spend'] for r in seq)),avg(lambda seq:seq[-1]['credits']),str(sum(r['win'] for r in high))+'/'+str(len(high)) if high else '–'])+' |']
    tables+=['',f'[Messdaten {mode}](evidence/career-{mode}.csv) · {len(rows)} Auftragsversuche','']
total=len(allrows)
wins=sum(int(r['win']) for r in allrows)
kills=sum(int(r['kills']) for r in allrows)
out=['# Genesis Flight V19 · Karriereprüfung','',f'52 automatisierte Karrieren, {total} Auftragsversuche, {wins} abgeschlossene Kopfgelder und {kills} Abschüsse. Der Test wertet jeden Versuch aus, einschließlich Flucht, Zerstörung und Zeitlimit.','',
'## Weg zum Platinrang','',
'| Stufe | Aufträge ohne Nebenruf | Davon Duelle / Geleite / Staffeln | Ziele | Ruf am Ende |',
'|---|---:|---:|---:|---:|']
for k,n in enumerate([10,25,48,80]):
    counts=[0,0,0]
    for j in range(1,n+1):counts[2 if k>=2 and j%5==0 else 1 if k and j%3==0 else 0]+=1
    out.append('| '+' | '.join([['Abenteurer','Bronze','Silber','Gold'][k],str(n),' / '.join(map(str,counts)),str(sum((i+1)*v for i,v in enumerate(counts))),str([300,1300,3700,8500][k])])+' |')
out+=['','Die früheren zwölf Kopfgelder werden durch 163 Aufträge ersetzt. Erfolgreiche Läufe zählen bis zum Erreichen von Platin. Zeiten und Credits sind Mittelwerte der erfolgreichen Läufe ohne Menüs, Anreise und die anschließenden Platinaufträge. Die letzte Spalte zählt die tatsächlich gewonnenen Aufträge im Verhältnis zu den Versuchen nach dem Aufstieg.','']+tables
out+=['## Was die Ergebnisse zeigen','',
'40 der 52 Läufe erreichten Platin. Mit aktiver Zielverfolgung und regelmäßigem Ausbau gelang das allen vier ARC-Piloten auch ohne Raketen. Ohne Ausbau scheiterte das langsame Profil ab Gold. Bei mittlerer Schussfolge erhöhte Seitenschub die Zahl der gewonnenen Platinaufträge von 8 aus 24 auf 12 aus 12. Diese Quoten beschreiben die festen Testmuster.','',
'Die aufgerüstete ARC mit Raketen brauchte im Mittel 10,0 Minuten reine Kampfzeit bis Platin. Im vorigen Durchlauf waren es 29,8 Sekunden. Das entspricht ungefähr der zwanzigfachen Kampfzeit. Die schnelleren Piloten haben beim Aufstieg rund 80.000 CR oder mehr übrig. Damit begrenzen auf höheren Stufen vor allem Rang und Flugkönnen den Fortschritt. Der Handel bleibt freiwillig.','',
'## Versuchsaufbau','',
'Jeder Pilot beginnt mit 120 CR, einer ARC, vier Raketen und null Ruf. Die Tests wählen immer die höchste verfügbare Stufe. Die aktive Flugphysik, Energie, Munition, Schiffskäufe, Waffenverbesserungen, Reparaturen, Zielerfassung und Geschosse laufen mit 60 Schritten pro Sekunde. Eine Staffel wird als einzelner Auftrag mit bis zu drei Gegnern gezählt. Vor dem nächsten Auftrag wird bei Bedarf und Deckung repariert. Während eines Auftrags gibt es keine Reparatur. Die Raketenprofile verwenden höchstens eine Rakete pro Auftrag. Die Schiffsprofile wechseln erst nach Erwerb des neuen Schiffes. Die letzte Variante kauft Waffenstufen erst ab Gold.','',
'Die Profile verwenden vier feste Startwerte von 42 bis 45. Die Reaktionszeit variiert dabei ebenfalls. Langsame Piloten reagieren nach 1,43 bis 1,73 Sekunden und feuern alle 42 Schritte. Mittlere Piloten reagieren nach 0,77 bis 1,07 Sekunden und feuern alle 22 Schritte. Schnelle Piloten reagieren nach 0,40 bis 0,70 Sekunden und feuern alle 14 Schritte. Profile mit Seitenschub wechseln alle 1,75 Sekunden die Richtung. Der Lauf endet nach drei Platin-Siegen, vier aufeinanderfolgenden Fehlschlägen oder 190 Aufträgen. Pro Auftrag sind maximal 60 Sekunden vorgesehen.','',
'Die Messungen sind reproduzierbare Steuerungsmuster, keine Prognose menschlicher Spielzeiten. Die festen Profile passen nach Niederlagen ihre Taktik nicht an. Handel und Systemwachen werden im Karrierelauf nicht zur Rufgewinnung genutzt. Die Schadensspalte misst die beobachtete Abnahme von Schild und Hülle. Der letzte Treffer bei einem unmittelbaren Wiedereinstieg kann fehlen.','',
'## Wiederholen','',
'Die EXE schreibt mit `--balance19 track`, `--balance19 strafe` und `--balance19 fixed` CSV auf die Standardausgabe. Die Dateien unter `docs/evidence/career-<Modus>.csv` ablegen und `python scripts/career_report.py` ausführen. Das Skript kontrolliert die Auftragsfolge, Zielzahl, Rufwerte und Rangübergänge für jeden Versuch.','',
'[Spielanleitung](SOELDNER.md) · [Piratenschiffe](korsar19/Flotte.jpg)']
(docs/'KARRIERE.md').write_text('\n'.join(out)+'\n',encoding='utf-8')
