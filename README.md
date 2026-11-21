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
├── src/                  codigo-fonte do jogo (.cpp, .c e .h)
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
- `DUELO (2)` — carrega a rede salva em `rede` e tenta bater o recorde.

## Rede neural

- Entradas (4): distancia horizontal ao cano, distancia vertical ao cano, velocidade
  vertical do passaro e (implicitamente) o bias.
- Ocultas: 6 neuronios com ReLU.
- Saidas (2): pular e abrir paraquedas.
- A cada partida, `ControlarEstadoPassaros()` consulta a rede; se todos morrerem,
  `RandomMutations()` gera a proxima geracao.

## Controles

- `Espaco`: pular (manual).
- `Z`: abrir paraquedas.
- `Seta para cima` / `Seta para baixo`: aumenta/diminui a velocidade da simulacao
  (apenas fora do modo TESTE).
- `ESC`: liga/desliga o desenho da tela.
- Fechar a janela: encerra o programa.

## Dicas

- Comece com `MODO_JOGO = TESTE` para conferir os controles e a visualizacao da rede.
- Em `EVOLUCAO`, deixe rodar algumas centenas de geracoes; o grafico azul mostra a
  evolucao do melhor passaro.
- Ajuste `BIRD_BRAIN_QTD_HIDE` e a taxa de mutacao em `RandomMutations()` para
  experimentar com a dificuldade de aprendizado.
- Os pesos iniciais sao sorteados com `rand()` e nao ha `srand()` no codigo, portanto
  a sequencia e sempre a mesma a cada execucao. Adicione `srand(time(NULL));` no
  inicio de `main()` se quiser treinamentos diferentes a cada vez.
- Os warnings do tipo "ISO C++ forbids converting a string constant to 'char*'" sao
  inofensivos e nao impedem a compilacao.

## Biblioteca PIG (`third_party/pig/`)

A **PIG (versão 0.5.1)** é uma **biblioteca header-only em C/C++** que funciona como uma
camada de alto nível sobre a SDL2. Ela não tem `.a`/`.lib` próprio — é composta só de
headers (em `third_party/pig/include/`) que incluem a SDL2, a SDL_image e a SDL_ttf,
expondo uma API mais amigável: janela (`PIG_CriarJogo`), sprites/objetos (`CObjeto`,
`CAnimacao`), fontes (`PIG_CriarFonte`), timers, geometria, teclado/mouse, etc. Por isso a
compilação é só `g++ src/main.cpp ...` (os `.cpp` da PIG são incluídos via headers).

A PIG foi provavelmente criada por **Victor Dias**, do canal **Universo Programado**
(bacharel em Ciência da Computação pela UFF, Rio de Janeiro):

- YouTube: https://www.youtube.com/@UniversoProgramado
- Site: https://universoprogramado.com/
- GitHub: https://github.com/JVictorDias

Créditos formais presentes no pacote: SDL2 (Sam Lantinga, licença zlib), SDL2_image e
SDL2_ttf (licença zlib) e suas dependências (FreeType, libpng, libjpeg, libtiff, libwebp,
zlib), todas de licença permissiva.

## Observacoes

- A versao antiga (com camera 3D, rede 2/2/1 e `std::thread`) foi removida. Se precisar
  dela, ela ainda esta no arquivo `FlappI.A Bird.rar` original (nao incluido no build).
- O executavel e as DLLs nao sao versionados (veja `.gitignore`).