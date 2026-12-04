REM echo @off is implied here
REM Usage: compile_acs.bat [target] [output folder], defaulting to zandronum and ..\dnd\acs
REM for %%F in (*.bcs) do bcc "%%~nF.bcs" "..\pk3\acs\%%~nF.lmp"

set "acs_target=%~1"
if "%acs_target%"=="" set "acs_target=zandronum"
set "acs_out=%~2"
if "%acs_out%"=="" set "acs_out=..\dnd\acs"

if not exist "%acs_out%" mkdir "%acs_out%"

echo Compiling acs code for %acs_target%... If errors pop up, they will show up below:
echo ----------------------------------------------------------------
echo.
%ztbcc% -target %acs_target% -D __ZANDRONUM__ "dnd.bcs" "%acs_out%\dnd.o"
%ztbcc% -target %acs_target% -D __ZANDRONUM__ "Misc.bcs" "%acs_out%\Misc.o"
echo --------------------------------------------------------------------
