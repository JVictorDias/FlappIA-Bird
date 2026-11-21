@echo off
REM Compila e prepara a execucao do FlapBird AI (versao da raiz).
REM Rode este arquivo a partir da raiz do projeto (duplo clique funciona).

setlocal
cd /d "%~dp0."

if not exist build mkdir build

REM Dependencias de runtime (SDL2 + bibliotecas de imagem/fonte)
copy /Y "third_party\pig\bin\*.dll" "build\" >nul

REM Sprites e fonte sao carregados de ..\assets (uma pasta acima de build/),
REM entao nao precisam ser copiados para build/.

REM Compilacao: main.cpp inclui redeNeural.c, por isso um unico comando.
g++ "src\main.cpp" -o "build\FlappIA.exe" -std=gnu++11 -I"src" -I"third_party\pig\include" -I"third_party\pig\include\SDL" -I"third_party\pig\include\SDL_image" -L"third_party\pig\lib" -lmingw32 -lSDL2main -lSDL2 -lSDL2_image -lSDL2_ttf

if errorlevel 1 (
    echo.
    echo [ERRO] Falha na compilacao. Verifique se o MinGW esta no PATH.
    exit /b 1
)

echo.
echo [OK] Compilado: build\FlappIA.exe
echo Para rodar: cd build ^&^& FlappIA.exe
endlocal