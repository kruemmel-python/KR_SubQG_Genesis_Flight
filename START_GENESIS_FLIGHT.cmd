@echo off
setlocal
pushd "%~dp0" || exit /b 1
if not exist "SubQG_Genesis_Flight_V19.exe" if exist "release_v19\SubQG_Genesis_Flight_V19.exe" cd /d "release_v19"
if not exist "SubQG_Genesis_Flight_V19.exe" goto missing
if not exist "libiconv-2.dll" goto missing
if not exist "SDL3.dll" goto missing
for %%A in (spaceship enemy_interceptor enemy_heavy research_station asteroid_a asteroid_b asteroid_c asteroid_lod1 beacon fighter17 corvette17 titan17 pulse17 heavy17 photonrack17 seekerack17 shield17 boost17 photon17 seeker17 trade_hub trade_rig trade_post trade_hub_lod trade_rig_lod trade_post_lod pirate_mantis pirate_reaver pirate_hammer pirate_hydra haven_ring haven_market haven_forge pirate_wespe pirate_hornisse pirate_jagdfalke pirate_belagerer pirate_dreadnought cargo_food cargo_ore cargo_tech cargo_gas) do (
    if not exist "assets\exported\%%A.obj" goto missing
    if not exist "assets\exported\%%A.mtl" goto missing
)
"%CD%\SubQG_Genesis_Flight_V19.exe" %*
set "result=%errorlevel%"
popd
exit /b %result%
:missing
echo V19 ist unvollstaendig. Bitte das gesamte ZIP entpacken.
popd
exit /b 1
