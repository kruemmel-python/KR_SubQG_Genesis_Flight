"""Run with Python and the checked-out HP_Game directory as sole argument."""
import sys,random
from pathlib import Path
from unittest.mock import patch
sys.path.insert(0,str(Path(sys.argv[1]).resolve()))
from game import HanseGame,EconomyState,AtheriaEconomyEngine,CITIES,Building,NPCTrader
from models import Ship,Player
with patch.object(AtheriaEconomyEngine,"for_year",return_value=EconomyState(1368,0,1,1)):
    g=HanseGame(random.Random(42),save_dir=Path.cwd())
a,b=CITIES[:2]
c=g._city_economy(a)
player=Player("Pilot","m",a,120,0,10,20,0,ships=[Ship(city=a,cargo_capacity=14)])
c.inventory["Getreide"]=52
g._ask_int=lambda message,lo,hi:hi
g._buy_goods(player,"Getreide",5)
assert player.money==50 and player.cargo_space_left==0 and c.inventory["Getreide"]==38
g._buy_goods(player,"Getreide",5)
assert player.money==50
g._sell_goods(player,"Getreide",4)
assert player.money==106 and c.inventory["Getreide"]==52
print("PASS buy/sell limit=14 stock=52 cash=106")
c.inventory["Getreide"]=0
g.rng.uniform=lambda low,high:0
low_stock=g._market_prices(a)["Getreide"]
c.inventory["Getreide"]=240
assert g._market_prices(a)["Getreide"]==low_stock
g._market_cache.clear()
high_stock=g._market_prices(a)["Getreide"]
assert low_stock>high_stock
print("PASS price cached",low_stock,high_stock)
# Isolate one real level-1 building from the epoch's automatic expansion.
for building in c.buildings:
    building.active=building.id=="brewery"
    building.level=1
c.inventory.update(Getreide=5,Holz=1,Bier=0,Salz=0)
g._tick_world_production()
assert c.inventory["Bier"]==6 and c.inventory["Getreide"]==c.inventory["Salz"]==0
g._tick_world_production()
assert c.inventory["Bier"]==6
print("PASS recipe grain=5 wood=1 post-consumption output=6 then missing inputs")
player.cargo["Bier"]=4
g._sell_goods(player,"Bier",4)
assert player.missions["brewmaster"]["delivered"]==4
print("PASS mission",player.missions["brewmaster"])
g.npcs=[NPCTrader("Trader",a,20,Ship(city=a,cargo_capacity=4))]
c.inventory["Getreide"]=52
g._city_economy(b).inventory["Getreide"]=10
with patch.object(g,"_market_prices",side_effect=lambda loc:{"Getreide":12 if loc==b else 5}):
    assert g._tick_world_npcs()==1
assert g.npcs[0].city==b and g.npcs[0].money==48 and c.inventory["Getreide"]==48 and g._city_economy(b).inventory["Getreide"]==14
print("PASS NPC",a,b,48,14)
g._market_cache.clear()
print("PASS tick",g._run_world_month_tick())
assert not g._market_cache
