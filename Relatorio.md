# Relatório – FlappIA Bird: rede neural com algoritmo genético

## 1. Origem do projeto

Este trabalho foi feito a partir do projeto **FlappIA Bird**, do canal Universo
Programado. É o mesmo canal que fez a rede neural que joga o jogo do
dinossauro do Google, que havimos conversado.

- Vídeo: [Inteligência Artificial jogando Flappy Bird!!](https://www.youtube.com/watch?v=vavXvu_SMeM)
- Código original: [github.com/JVictorDias/FlappIA-Bird](https://github.com/JVictorDias/FlappIA-Bird)

Não mexi no jogo em si, só no que foi preciso para encaixar as novas implementações. O que eu realmente modifiquei foi a **rede neural** e tudo que gira em torno dela:o algoritmo genético, as entradas, a forma de dar nota aos pássaros e outros
## 2. Como a IA funciona

A lógica principal continua a mesma do projeto original.

1. **Primeira geração.** No começo existem centenas ou milhares de pássaros na tela
   ao mesmo tempo. Cada um tem a sua própria rede neural, com pesos sorteados. Por
   isso, no início, eles jogam de forma aleatória.

2. **A rede de cada pássaro.** as entradas são: a distância até o próximo cano, a diferença de altura até o
   buraco, a velocidade do cano, o tamanho da abertura etc. A rede faz as contas com
   esses valores e devolve duas saídas: **pular** e **abrir o paraquedas**. Se a saída
   passa de um limite, o pássaro executa a ação.

3. **Nota (fitness).** Enquanto joga, cada pássaro acumula pontos. Quanto mais longe
   vai e mais canos passa, maior a nota. Quando ele bate num cano, sai da tela ou cai,
   ele morre e a nota para de subir.

4. **Seleção.** Quando todos os pássaros morrem, a geração acaba. Os que tiveram as
   maiores notas são escolhidos para gerar os pássaros da próxima geração. Os que
   foram mal são descartados.

5. **Cruzamento e mutação.** Os pesos das redes dos melhores são combinados entre si
   (cruzamento) e recebem pequenas alterações aleatórias (mutação). Assim nasce uma
   nova geração, parecida com os melhores da anterior, mas com algumas variações.

6. **Repetição.** O processo se repete. Como sempre sobrevivem as variações que
   funcionaram melhor, a cada geração os pássaros vão aprendendo a desviar dos canos.
   Isso acontece sem que ninguém programe *como* jogar: a rede é treinada só pela
   seleção.

O desafio maior é que tempos em tempos aparece um **cano vermelho**,
com uma abertura tão pequena que só dá para passar **de paraquedas**. O paraquedas só
pode ser usado de novo depois de uma certa distância. Então a IA precisa aprender não
só a pular, mas a guardar o paraquedas e abri-lo na hora certa.

## 3. Principais mudanças em relação ao projeto original

**Organização do código.** Tudo que é IA foi para a pasta `src/ia/`, separado do jogo.
O jogo só pergunta à IA se o pássaro deve pular ou abrir o paraquedas, e avisa quando
todos morreram.

**Rede neural.**
- No original, cada neurônio guardava seus pesos separadamente, e havia um vetor de
  "DNA" que era copiado para dentro da rede a cada partida.
- Agora todos os pesos ficam em um único vetor, que é o próprio DNA do pássaro.
  O algoritmo genético mexe direto nele, sem cópias.
- A função de ativação ReLU foi trocada por **tanh** nas camadas ocultas e
  **sigmoide** na saída.
- Os pesos iniciais passaram a ser pequenos, em vez de valores entre -1000 e 1000.

**Entradas.** No original, as 4 entradas iam para a rede em pixels. Normalizei todas para ficarem perto de -1 a 1 e acrescentei três novas:
- velocidade do próprio pássaro;
- altura do pássaro na tela;
- se o paraquedas está disponível.

**Fitness.** No original, o pássaro ganhava pontos por estar subindo ou de paraquedas,
o que acabava premiando pular sem parar. Agora:
- ganha 1 ponto por instante vivo;
- ganha um bônus por cano ultrapassado;
- perde pontos conforme a distância até o centro do buraco no momento em que morreu.

**Algoritmo genético.** O original clonava os 5 melhores para toda a população e
aplicava mutações, sem cruzamento entre pais. A nova versão usa:
- **elitismo:** os 2% melhores passam intactos;
- **seleção por torneio** para escolher os pais;
- **cruzamento uniforme:** cada peso do filho vem de um dos pais;
- **mutação gaussiana:** pequenos ajustes nos pesos;
- **imigrantes:** 3% de pássaros totalmente novos por geração, para não perder
  variedade;
- **mutação adaptativa:** quando o recorde fica parado por várias gerações, a taxa
  de mutação sobe.

**Outros.**
- A melhor rede passou a ser salva em arquivo texto a cada recorde.
- O modo DUELO, em que o jogador enfrenta a IA, passou a funcionar sem travar quando
  o arquivo não existe.
- O desenho da rede na tela foi refeito.

## 4. O problema: a nova versão aprendia mais devagar

Depois dessas mudanças, percebi uma **piora na velocidade de treinamento**:

- No projeto original, os pássaros já aprendiam a passar dos canos simples entre a
  **1ª e a 3ª geração**.
- Na nova versão, eles só começavam a ter resultados satisfatórios nos canos simples
  por volta da **6ª ou 7ª geração**.
- Não cheguei a medir, nesse momento, quanto tempo demoravam para aprender a passar
  do cano vermelho.

## 5. Melhorias para tornar o treinamento mais rápido

**Modo turbo.** Uma das maiores dificuldades era o tempo de treinamento em si. O jogo
original faz um passo de simulação por quadro desenhado (no máximo 200 por segundo),
e desenhar mil pássaros toma quase todo o tempo. Criei um **modo turbo**, ligado e
desligado pela tecla **T**: ele simula vários passos e só então desenha a tela.Isso facilitou muito testar as novas versões.

**Rede mais leve.** As funções `tanh` e `exp` da biblioteca de matemática foram
trocadas por aproximações mais rápidas, com erro menor que 2%. Os sensores também
passaram a reaproveitar o cano que já tinha sido encontrado. Com 1000 pássaros, cada
(essa mudanças foroi sugerida pelo Claude Code, para ser fanco, não sei bem o que é)

**Ajuste do fitness para o cano vermelho.** Observando o treino, percebi que ele
empacava sempre no mesmo lugar: o melhor pássaro chegava a uns 19 canos e ficava
dezenas de gerações parado no primeiro cano vermelho. Os pássaros abriam o paraquedas
em qualquer lugar e, quando chegava o cano vermelho, não tinham mais paraquedas.
Acrescentei dois termos à nota:
- um **bônus** por estar alinhado com o buraco do cano vermelho, maior se já estiver
  de paraquedas;
- uma **penalidade** por abrir o paraquedas na frente de um cano normal.

Com isso, a IA passou a conseguir atravessar os canos vermelhos.

## 6. Registro dos testes (`testes.txt`) e versões da rede

Para saber se cada mudança realmente melhorava o treino, criei um registro automático.
Toda vez que o jogo roda, ele adiciona ao arquivo **`testes.txt`** (na pasta `build`):

o txt tem uma linha por geração, com:
  - a **distância percorrida**;
  - os canos passados pelo melhor pássaro;
  - quantos desses eram vermelhos;
  - a nota do melhor e a nota média;
  - o tempo desde que o jogo abriu.


A partir desse registro, montei várias **versões da rede** para comparar. Elas ficam
numa tabela no arquivo `src/ia/Versoes.h`, e para escolher uma basta rodar o jogo com o
número da versão (por exemplo, `FlappIA.exe 5`).

### 6.1 Versões testadas

| # | Versão | O que muda em relação à versão 0 |
|---|---|---|
| 0 | 7 entradas (parte 2) | 7 entradas, 8 neurônios ocultos, 1000 pássaros, mutação de 8% |
| 1 | Mutação menor | mutação de 3%, ajustes menores (força 0,2) |
| 2 | Mutação maior | mutação de 15%, ajustes maiores (força 0,6) |
| 3 | Menos neurônios | 4 neurônios ocultos |
| 4 | Duas camadas ocultas | 6 + 6 neurônios ocultos |
| 5 | 4 entradas | só as 4 entradas do projeto original (distâncias, velocidade do cano, abertura) |
| 6 | 3 entradas | distâncias e velocidade do pássaro; não "vê" a abertura nem o paraquedas |
| 7 | Sem ajuste do paraquedas | sem o bônus e sem a penalidade do cano vermelho |
| 8 | Sem crossover | filhos só por cópia + mutação, como no original |
| 9 | População 2000 | 2000 pássaros por geração |
| 10 | População 500 | 500 pássaros por geração |
| 11 | 4 entradas + 4 neurônios | combinação das versões 5 e 3 |
| 12 | 5 entradas | as 4 originais + "paraquedas pronto" |
| 13 | 4 entradas sem crossover | combinação das versões 5 e 8 |
| 14 | **4 entradas + população 2000** | combinação das versões 5 e 9 |

As versões 11 a 14 foram criadas depois da primeira rodada, quando ficou claro que usar
menos entradas fazia a rede aprender mais rápido.

### 6.2 Como os testes foram feitos

Cada versão foi treinada várias vezes, com sementes aleatórias diferentes, porque o
resultado varia muito de uma execução para outra:
- versões 0, 5 e 11 a 14: 6 execuções cada;
- demais versões: 4 execuções cada.

Para isso usei uma versão da simulação **sem janela** (pasta `testes_sem_janela`).
Ela usa o mesmo código do jogo e da IA, só não desenha nada, e grava o mesmo
`testes.txt`. Os registros completos de cada versão estão na pasta `resultados/`.

Cada execução parava quando algum pássaro passava de **40 canos** (o que exige passar
pelo menos dois canos vermelhos) ou depois de 1,5 milhão de passos de simulação (cerca
de 240 gerações). De cada execução anotei três marcos:
- a geração em que algum pássaro passou de **10 canos** (aprendeu os canos simples);
- a geração em que algum pássaro passou o **primeiro cano vermelho**;
- a geração em que algum pássaro chegou a **40 canos**.

### 6.3 Resultados

Os valores são a **mediana** das execuções.

| # | Versão | 10 canos | 1º cano vermelho | Chegou a 40 canos | Gerações até 40 canos |
|---|---|---|---|---|---|
| 0 | 7 entradas (parte 2) | 3,5 | 58 | 6 de 6 | 93 |
| 1 | Mutação menor | 2,5 | 83 | 0 de 4 | – |
| 2 | Mutação maior | 4 | 62 | 0 de 4 | – |
| 3 | Menos neurônios (4) | 5,5 | 50 | 4 de 4 | 128 |
| 4 | Duas camadas ocultas | 4,5 | 53 | 2 de 4 | 90 |
| 5 | 4 entradas | 2 | 26 | 5 de 6 | 65 |
| 6 | 3 entradas | 1,5 | 45 | 0 de 4 | – |
| 7 | Sem ajuste do paraquedas | 3,5 | 138 | 0 de 4 | – |
| 8 | Sem crossover | 3 | 49 | 3 de 4 | 124 |
| 9 | População 2000 | 2 | 41 | 4 de 4 | 119 |
| 10 | População 500 | 8 | 90 | 1 de 4 | 162 |
| 11 | 4 entradas + 4 neurônios | 2 | 49 | 4 de 6 | 95 |
| 12 | 5 entradas | 2 | 48 | 5 de 6 | 101 |
| 13 | 4 entradas sem crossover | 1,5 | 31 | 6 de 6 | 81 |
| **14** | **4 entradas + população 2000** | **0,5** | **23** | **6 de 6** | **53** |

### 6.4 O que os resultados mostram

- **Menos entradas aprendeu mais rápido.** As três entradas que eu tinha acrescentado
  (velocidade do pássaro, altura e paraquedas pronto) pareciam úteis, mas deixaram a
  rede maior. Com mais pesos, o algoritmo genético demora mais para achar uma boa
  combinação. Só com as 4 entradas originais (versão 5), o primeiro cano vermelho
  caiu da geração 58 para a 26.
- **Mas não podem ser poucas demais.** Com 3 entradas (versão 6), a rede não "vê" a
  abertura do cano. Ela aprende os canos simples muito rápido, mas nunca chegou aos
  40 canos.
- **População maior compensa.** 2000 pássaros por geração deixam cada geração mais
  lenta de simular, mas aumentam a chance de aparecer um bom indivíduo logo cedo. Com
  500 pássaros (versão 10) o treino ficou bem pior.
- **A mutação de 8% foi a melhor.** Tanto a menor quanto a maior nunca chegaram aos
  40 canos. A menor muda pouco e fica presa; a maior estraga o que já tinha sido
  aprendido.
- **Mais neurônios ou mais camadas não ajudaram.** A rede com 4 neurônios foi mais
  estável, porém mais lenta. Duas camadas ocultas também não trouxeram ganho.
- **O ajuste do paraquedas é essencial.** Sem ele (versão 7), nenhuma execução chegou
  aos 40 canos, e o primeiro cano vermelho só foi passado, na mediana, na geração 138.
- **Isso explica a piora que eu tinha percebido.** O projeto original usa justamente
  4 entradas e 2000 pássaros, por isso aprendia os canos simples entre as gerações 1
  e 3. A minha primeira versão tinha 7 entradas e 1000 pássaros.

### 6.5 Versão escolhida

A melhor combinação foi a **versão 14: 4 entradas + população de 2000 pássaros**,
mantendo as demais melhorias:
- rede com tanh e sigmoide;
- algoritmo genético com torneio, cruzamento, elitismo e mutação adaptativa;
- ajuste do fitness para o cano vermelho;
- modo turbo.

Ela passou a ser a versão padrão do jogo (`VERSAO_IA_PADRAO` em `Versoes.h`).

Comparada com a versão anterior (versão 0):

| Marco | Versão 0 | Versão 14 |
|---|---|---|
| Aprender os canos simples (10 canos) | geração 3,5 | geração 0,5 |
| Passar o 1º cano vermelho | geração 58 | geração 23 |
| Chegar a 40 canos | geração 93 (6 de 6) | geração 53 (6 de 6) |

Rodando o jogo normal, com janela e modo turbo, por 2 minutos (registro em
`resultados/testes_jogo_real_versao_14.txt`):
- o primeiro cano vermelho foi passado na **geração 8**;
- na **geração 47** o melhor pássaro chegou a **87 canos**, passando por 4 canos
  vermelhos.

## 7. Conclusão

A estrutura de pássaros que evoluem por gerações continua a mesma do projeto
original. O que mudou foi o "cérebro" de cada um e a forma de selecioná-los.

As primeiras mudanças deixaram o código mais organizado e permitiram passar do cano
vermelho, mas tornaram o aprendizado inicial mais lento. Medir isso foi fundamental:
- o **modo turbo** e o registro em **`testes.txt`** permitiram comparar 15 versões
  de forma objetiva;
- os números mostraram que a piora vinha das entradas a mais e da população menor,
  e não do algoritmo genético em si.

A versão final junta o que funcionou nas duas abordagens: as 4 entradas e a
população grande do original, com a rede, o algoritmo genético e o fitness novos.

Ainda há espaço para melhorar. O melhor pássaro de cada geração ainda oscila bastante,
porque os canos e as posições iniciais mudam a cada partida. Um próximo passo seria
avaliar cada rede em mais de uma partida antes de escolher as melhores.
