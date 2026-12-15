@echo off
setlocal

cd /d "%~dp0"

if not exist gui (
    echo Missing gui folder.
    exit /b 1
)

where cl >nul 2>nul
if errorlevel 1 (
    echo MSVC cl.exe was not found.
    echo Open "Developer Command Prompt for VS", then run build.bat.
    exit /b 1
)

cl /nologo /std:c++17 /utf-8 /EHsc /W3 /DUNICODE /D_UNICODE /I. ^
   gui\gui_main.cpp gui\GameRegistry.cpp ^
   SUS.cpp FourInARow.cpp "5x5 Tic-Tac-Toe.cpp" Misere.cpp Infinity.cpp ^
   "Word Tic-tac-toe.cpp" Diamond.cpp FourByFour_Game.cpp Pyramid_Game.cpp ^
   Numerical.cpp Memory.cpp ^
   /Fe:gui\game.exe /link ^
   user32.lib gdi32.lib comctl32.lib ^
   /SUBSYSTEM:WINDOWS

if errorlevel 1 (
    echo GUI build failed.
    exit /b 1
)

echo GUI build succeeded: gui\game.exe
