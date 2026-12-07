# FlapBird AI

Clone do Flappy Bird em que os passaros sao controlados por uma **rede neural** treinada
com **algoritmo genetico**. A populacao evolui a cada geracao: os melhores passaros
sao selecionados, sofrem mutacao e viram a proxima geracao.

Este repositorio agora contem **apenas a versao da raiz** (a versao limpa, com rede
`4 entradas / 6 ocultos / 2 saidas`). A versao antiga que vinha em `FlappI.A Bird.rar`
foi desmontada: os headers, bibliotecas, DLLs, sprites e a fonte da PIG foram copiados
para pastas organizadas e o `.rar`/a pasta extraida foram removidos do fluxo de build.

## Requisitos

- Windows com **MinGW/GCC** (32 bits, para ser compativel com as DLLs da PIG/SDL2).
- O codigo nao usa mais `std::thread`, entao funciona com qualquer modelo de threads
  (win32 ou posix).

## Como compilar e rodar

**Jeito facil (Windows):** de duplo clique em `build.bat`. Ele compila, copia as DLLs e
os sprites para `build/` e deixa o executavel pronto.

**Na mao (cmd/PowerShell/Git Bash):**

```bash
g++ src/main.cpp -o build/FlappIA.exe -std=gnu++11 ^
  -I"src" -I"third_party/pig/include" -I"third_party/pig/include/SDL" -I"third_party/pig/include/SDL_image" ^
  -L"third_party/pig/lib" ^
  -lmingw32 -lSDL2main -lSDL2 -lSDL2_image -lSDL2_ttf
```

Se preferir **VS Code**, use a tarefa "Build FlapBird AI" (Ctrl+Shift+B).

**Para rodar:**

```bash
cd build
FlappIA.exe
```

O executavel precisa estar em `build/` (la estao as DLLs). Os sprites (`assets/imagens/`)
e a fonte (`assets/fontes/arial.ttf`) sao carregados a partir de `../assets/...`
(um nivel acima de `build/`), por isso a pasta `assets/` precisa permanecer no lugar.

## Estrutura de pastas

```
.
├── src/                  codigo-fonte do jogo (.cpp e .h); src/ia/ tem a IA
├── third_party/pig/      biblioteca grafica PIG + SDL2
│   ├── include/          headers da PIG, SDL e SDL_image
│   ├── lib/              bibliotecas de link (.a)
│   └── bin/              DLLs de runtime
├── assets/
│   ├── imagens/          sprites (cano, passaros, chao, nuvens, ...)
│   └── fontes/arial.ttf  fonte usada na interface
├── build/                saida da compilacao (gitignored)
├── .vscode/              configuracao do VS Code
├── build.bat             compilacao de um clique
└── README.md
```

## Modos de jogo

Em `src/main.cpp`, altere a macro `MODO_JOGO`:

- `EVOLUCAO (0)` — treina a populacao com algoritmo genetico (padrao).
- `TESTE (1)` — joga manualmente (controle o passaro com o teclado).
- `DUELO (2)` — carrega a rede salva em `build/melhor_rede_v<versao>.txt` e voce joga contra ela.

## Rede neural

Todo o codigo de IA fica em `src/ia/` (detalhes em `entregaTrabalho.md`).

- Entradas (7, normalizadas): distancia horizontal e vertical ate o buraco, velocidade
  do passaro, velocidade do cano, tamanho da abertura, altura do passaro e se o
  paraquedas esta disponivel.
- Oculta: 8 neuronios com tanh. Saidas (2, sigmoide): pular e abrir paraquedas.
- Quando todos morrem, `ia_fimDaGeracao()` calcula o fitness final e o algoritmo
  genetico (torneio + crossover uniforme + mutacao gaussiana + elitismo) monta a
  proxima geracao. Sempre que sai um recorde a rede e salva em `melhor_rede_v<versao>.txt`.

## Versoes da IA e testes.txt

Em `src/ia/Versoes.h` ha uma tabela com varias versoes da rede (mutacao menor/maior,
menos neuronios, duas camadas ocultas, menos entradas, sem crossover, populacao
diferente...). A versao 0 e a final. Para escolher, mude `VERSAO_IA_PADRAO` ou rode de
dentro da pasta `build`:

```
FlappIA.exe 3
```

Toda vez que o jogo roda, o resultado de cada geracao (distancia, canos, canos
vermelhos, fitness e tempo) e adicionado em `build/testes.txt`, com um cabecalho que diz
a data e a versao usada. Veja `Relatorio.md`.

## Controles

- `Espaco`: pular (manual).
- `Z`: abrir paraquedas.
- `Seta para cima` / `Seta para baixo`: aumenta/diminui a velocidade da simulacao
  (apenas fora do modo TESTE).
- `ESC`: liga/desliga o desenho da tela.
- `T`: liga/desliga o modo turbo (no EVOLUCAO ja comeca ligado; simula varios passos por
  quadro, o treino fica bem mais rapido).
- Fechar a janela: encerra o programa.

## Biblioteca PIG (`third_party/pig/`)

A **PIG (versão 0.5.1)** é uma **biblioteca header-only em C/C++** que funciona como uma
camada de alto nível sobre a SDL2. Ela não tem `.a`/`.lib` próprio — é composta só de
headers (em `third_party/pig/include/`) que incluem a SDL2, a SDL_image e a SDL_ttf,
expondo uma API mais amigável: janela (`PIG_CriarJogo`), sprites/objetos (`CObjeto`,
`CAnimacao`), fontes (`PIG_CriarFonte`), timers, geometria, teclado/mouse, etc. Por isso a
compilação é só `g++ src/main.cpp ...` (os `.cpp` da PIG são incluídos via headers).