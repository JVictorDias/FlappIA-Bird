/*
    Versoes.h - configuracoes diferentes da IA pra comparar no treino.

    Cada linha da tabela e uma "versao": quais sensores a rede usa, quantos
    neuronios ocultos, tamanho da populacao e os parametros do AG.
    A versao 0 e a da parte 2 do trabalho (7 entradas). Depois de comparar
    todas pelo testes.txt, a melhor foi a 14 (4 entradas + populacao 2000),
    que virou a padrao. Os resultados estao no Relatorio.md.

    Pra escolher:
      - mude VERSAO_IA_PADRAO aqui embaixo e recompile, ou
      - rode pela linha de comando, de dentro da pasta build:  FlappIA.exe 3

    Cada versao salva a sua melhor rede num arquivo proprio
    (melhor_rede_v0.txt, melhor_rede_v1.txt, ...), porque o formato muda.
    O resultado de cada geracao vai pro testes.txt (ver Registro.h).
*/
#ifndef IA_VERSOES_H
#define IA_VERSOES_H

#define VERSAO_IA_PADRAO   14
#define MAX_OCULTAS        3

typedef struct
{
    const char* nome;

    int qtdSensores;                 // quantos sensores a rede recebe
    int sensores[QTD_SENSORES];      // quais (indices de nomeSensor em Sensores.h)

    int qtdOcultas;                  // quantas camadas ocultas
    int ocultos[MAX_OCULTAS];        // neuronios em cada uma

    int populacao;
    double mutacao;                  // chance de cada peso sofrer mutacao
    double forcaMutacao;             // desvio padrao da mutacao
    double crossover;                // chance de cruzar os pais (0 = so copia + mutacao)
    int ajusteParaquedas;            // 1 = usa o bonus/penalidade do cano vermelho
} VersaoIA;

/*
    sensores: 0 dist. horizontal | 1 dist. vertical | 2 vel. passaro | 3 vel. cano
              4 abertura | 5 altura | 6 paraquedas pronto
*/
VersaoIA versoes[] =
{
//    nome                        sens  quais                    ocl  neuronios   pop   mut    forca  cross  ajuste
    { "7 entradas (parte 2)",    7, {0,1,2,3,4,5,6},           1, {8},       1000, 0.08,  0.40,  0.75,  1 },
    { "Mutacao menor",            7, {0,1,2,3,4,5,6},           1, {8},       1000, 0.03,  0.20,  0.75,  1 },
    { "Mutacao maior",            7, {0,1,2,3,4,5,6},           1, {8},       1000, 0.15,  0.60,  0.75,  1 },
    { "Menos neuronios (4)",      7, {0,1,2,3,4,5,6},           1, {4},       1000, 0.08,  0.40,  0.75,  1 },
    { "Duas camadas ocultas",     7, {0,1,2,3,4,5,6},           2, {6,6},     1000, 0.08,  0.40,  0.75,  1 },
    { "4 entradas (as originais)",4, {0,1,3,4},                 1, {8},       1000, 0.08,  0.40,  0.75,  1 },
    { "3 entradas (sem paraq.)",  3, {0,1,2},                   1, {8},       1000, 0.08,  0.40,  0.75,  1 },
    { "Sem ajuste do paraquedas", 7, {0,1,2,3,4,5,6},           1, {8},       1000, 0.08,  0.40,  0.75,  0 },
    { "Sem crossover",            7, {0,1,2,3,4,5,6},           1, {8},       1000, 0.08,  0.40,  0.00,  1 },
    { "Populacao 2000",           7, {0,1,2,3,4,5,6},           1, {8},       2000, 0.08,  0.40,  0.75,  1 },
    { "Populacao 500",            7, {0,1,2,3,4,5,6},           1, {8},        500, 0.08,  0.40,  0.75,  1 },
    // combinacoes feitas depois de ver que 4 entradas aprendia mais rapido
    { "4 entradas + 4 neuronios", 4, {0,1,3,4},                 1, {4},       1000, 0.08,  0.40,  0.75,  1 },
    { "5 entradas (4 + paraq.)",  5, {0,1,3,4,6},               1, {8},       1000, 0.08,  0.40,  0.75,  1 },
    { "4 entradas sem crossover", 4, {0,1,3,4},                 1, {8},       1000, 0.08,  0.40,  0.00,  1 },
    { "4 entradas + pop. 2000",   4, {0,1,3,4},                 1, {8},       2000, 0.08,  0.40,  0.75,  1 },
};

#define QTD_VERSOES  ((int)(sizeof(versoes) / sizeof(versoes[0])))

int numVersao = VERSAO_IA_PADRAO;
VersaoIA* versao = &versoes[VERSAO_IA_PADRAO];

// se o jogo foi aberto com um numero (FlappIA.exe 3), usa essa versao
void ia_escolherVersao(int argc, char* argv[])
{
    if(argc > 1)
    {
        int v = atoi(argv[1]);
        if(v >= 0 && v < QTD_VERSOES)
            numVersao = v;
        else
            printf("Versao %d nao existe (0 a %d), usando a %d\n", v, QTD_VERSOES-1, numVersao);
    }
    versao = &versoes[numVersao];
    printf("Versao da IA: %d - %s\n", numVersao, versao->nome);
}

#endif
