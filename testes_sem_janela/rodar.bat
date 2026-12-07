@echo off
REM Compila o teste sem janela e roda uma versao com algumas sementes.
REM uso: rodar.bat <versao>          (ex.: rodar.bat 14)
REM Resultado: uma linha por semente no console e o testes.txt nesta pasta.
setlocal
cd /d "%~dp0."

if "%1"=="" (
    echo uso: rodar.bat ^<versao^>
    exit /b 1
)

g++ -O2 testar_versao.cpp -o testar_versao.exe -std=gnu++11 -w -I. -I..\src
if errorlevel 1 (
    echo [ERRO] Falha na compilacao.
    exit /b 1
)

echo versao;semente;ger_10_canos;ger_1o_vermelho;ger_40_canos;segundos;geracoes
for %%s in (1 2 3 4 5 6) do testar_versao.exe %1 %%s
endlocal
