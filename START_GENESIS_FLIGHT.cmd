@echo off
setlocal
pushd "%~dp0" || exit /b 1
if not exist "SubQG_Genesis_Flight_V17.exe" goto missing
if not exist "SDL3.dll" goto missing
for %%A in (spaceship enemy_interceptor enemy_heavy research_station asteroid_a asteroid_b asteroid_c asteroid_lod1 beacon fighter17 corvette17 titan17 pulse17 heavy17 photonrack17 seekerack17 shield17 boost17 photon17 seeker17) do (
    if not exist "assets\exported\%%A.obj" goto missing
    if not exist "assets\exported\%%A.mtl" goto missing
)
"%~dp0SubQG_Genesis_Flight_V17.exe" %*
set "result=%errorlevel%"
popd
exit /b %result%
:missing
echo V17 ist unvollstaendig. Bitte das gesamte ZIP entpacken.
popd
exit /b 1
