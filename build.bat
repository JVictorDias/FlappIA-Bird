@echo off
REM ---------------------------------------------------------------
REM  Compila e prepara a execucao do FlapBird AI (versao da raiz).
REM  Rode este arquivo a partir da raiz do projeto (duplo clique funciona).
REM ---------------------------------------------------------------

REM Liga o modo "local": variaveis alteradas aqui nao vazam para o cmd do usuario.
setlocal
REM Muda para a pasta onde este .bat esta, mesmo que seja chamado de outro lugar.
cd /d "%~dp0."

REM Se a pasta build nao existir, cria.
if not exist build mkdir build

REM Copia as DLLs de runtime (SDL2 + imagem/fonte) para junto do executavel.
copy /Y "third_party\pig\bin\*.dll" "build\" >nul

REM Os sprites e a fonte sao carregados de ..\assets (uma pasta acima de build/),
REM por isso nao precisam ser copiados para build/.

REM Compila tudo em um unico comando: main.cpp ja inclui redeNeural.c e os headers.
REM  -std=gnu++11 : usa o padrao C++11 do GCC
REM  -I...        : pastas onde procurar os headers (PIG, SDL, SDL_image)
REM  -L...        : pasta onde procurar as bibliotecas .a
REM  -l...        : bibliotecas para linkar (SDL2, SDL2_image, SDL2_ttf)
g++ "src\main.cpp" -o "build\FlappIA.exe" -std=gnu++11 -I"src" -I"third_party\pig\include" -I"third_party\pig\include\SDL" -I"third_party\pig\include\SDL_image" -L"third_party\pig\lib" -lmingw32 -lSDL2main -lSDL2 -lSDL2_image -lSDL2_ttf

REM Se o g++ devolveu erro...
if errorlevel 1 (
    REM Linha em branco so para separar a mensagem.
    echo.
    REM Avisa o usuario e encerra com codigo de erro 1.
    echo [ERRO] Falha na compilacao. Verifique se o MinGW esta no PATH.
    exit /b 1
)

echo.
echo [OK] Compilado: build\FlappIA.exe
endlocal
start cmd /c "@echo off && cd /d build && FlappIA.exe"

