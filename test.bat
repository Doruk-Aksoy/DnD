@echo off

echo Test.bat -- Based on deguix's dnd_pk7_build.bat
echo -----------------------------------------------
echo.
echo This batch file will create .pk7 in non-solid mode for testing (bad on
echo compression, but good in update speed). Also doesn't use versioning.
echo It builds dnd.pk3 for Zandronum and fua_dnd.pk3 for ForkUnderA.
echo.
echo If this bat file doesn't create the pk7, or acs are missing, make sure,
echo while running cmd prompt as admin, to run prepare.bat.
echo.

cd acs
call .\compile_acs.bat zandronum ..\dnd\acs
call .\compile_acs.bat fua ..\fua_overlay\acs
cd ..

echo.
echo Packing all files into pk3's...

REM x2 packs a disk file even when the archived copy is newer: a copied-in file keeps its old date.
7z u -tzip dnd.pk3 -uq0x2 .\dnd\* -mx=9 >nul

REM fua_dnd.pk3 is dnd.pk3 with the fua objects and a commented-out GAMEINFO, so fatal errors are not hidden.
if exist fua_overlay\GAMEINFO.txt del fua_overlay\GAMEINFO.txt
for /f "usebackq delims=" %%L in ("dnd\GAMEINFO.txt") do echo // %%L>>fua_overlay\GAMEINFO.txt
copy /y dnd.pk3 fua_dnd.pk3 >nul
7z u -tzip fua_dnd.pk3 .\fua_overlay\* -mx=9 >nul

echo Done.
@echo on
