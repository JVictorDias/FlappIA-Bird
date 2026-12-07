/*
    ControleIA.h - liga a rede neural e o AG com o jogo.

    O jogo continua igual; daqui ele so pergunta "esse passaro quer pular?"
    e avisa quando a geracao acabou. O calculo do fitness tambem ficou aqui
    (antes estava misturado no Movimentar.h).
*/
#ifndef IA_CONTROLE_H
#define IA_CONTROLE_H

#include "Rede.h"
#include "Genetico.h"
#include "Sensores.h"
#include "Versoes.h"
#include "Registro.h"

// o formato da rede (sensores e ocultos) vem da versao escolhida em Versoes.h.
// as saidas sao sempre as mesmas duas
#define IA_QTD_SAIDAS    2
const char* nomeSaida[IA_QTD_SAIDAS] = { "Pular", "Paraquedas" };

// modo turbo: no treino roda varios passos de simulacao por quadro desenhado.
// comeca ligado no EVOLUCAO; a tecla T alterna
#define IA_TURBO_MS_POR_QUADRO  16
int ModoTurbo = (MODO_JOGO == EVOLUCAO);

// pontuacao
#define PONTOS_POR_PASSO     1.0
#define PONTOS_POR_CANO      200.0
#define PENALIDADE_ALTURA    0.5    // por pixel de distancia do centro do buraco na hora da morte

/*
    O cano do paraquedas (vermelho) era onde o treino empacava: o melhor
    passaro chegava em ~19 canos e ficava dezenas de geracoes parado ali,
    porque o fitness nao dava nenhuma pista de QUANDO abrir o paraquedas.
    Esses dois termos dao essa pista:
    - de frente pro cano vermelho, ganha pontos por estar alinhado com o
      buraco, e mais ainda se ja estiver planando;
    - abrir o paraquedas na frente de um cano normal custa pontos
      (depois ele fica 4000 pixels sem poder usar de novo).
*/
#define BONUS_ALINHADO       1.0    // por passo, multiplicado pelo quao alinhado esta
#define BONUS_PLANANDO       2.0
#define TOLERANCIA_ALINHADO  40.0   // pixels; mais longe que isso nao ganha nada
#define PENALIDADE_DESPERDICIO 300.0


Rede* ia_criarCerebro()
{
    int formato[REDE_MAX_CAMADAS];
    int n = 0;

    formato[n++] = versao->qtdSensores;
    for(int i = 0; i < versao->qtdOcultas; i++)
        formato[n++] = versao->ocultos[i];
    formato[n++] = IA_QTD_SAIDAS;

    return rede_criar(n, formato);
}

// configura o AG e abre o registro. chamar depois de alocar os passaros
void ia_iniciar()
{
    char arquivo[64];
    snprintf(arquivo, sizeof(arquivo), "melhor_rede_v%d.txt", numVersao);

    ag_configurar(versao->mutacao, versao->forcaMutacao, versao->crossover, arquivo);
    ag_iniciar(POPULACAO_TAMANHO, Passaro[0].Cerebro->qtdPesos);

    const char* nomeModo = (MODO_JOGO == EVOLUCAO) ? "EVOLUCAO" : (MODO_JOGO == TESTE) ? "TESTE" : "DUELO";
    reg_iniciar(nomeModo);
}

// zera o que a IA guarda do passaro no comeco de cada partida
void ia_novaPartida(int i)
{
    Passaro[i].Fitness = 0;
    Passaro[i].CanosPassados = 0;
    Passaro[i].CanosVermelhos = 0;
    Passaro[i].CanoAlvo = -1;
    Passaro[i].ErroAltura = 0;
}

// roda a rede do passaro i e devolve as duas decisoes
void ia_decidir(int i, int* pular, int* paraquedas)
{
    double sensores[QTD_SENSORES];
    double entrada[QTD_SENSORES];
    double saida[IA_QTD_SAIDAS];

    int c = Passaro[i].CanoAlvo;
    if(c < 0) c = ProcurarProximoObstaculo(Passaro[i].X);   // so acontece antes do primeiro passo

    // le todos os sensores e passa pra rede so os que a versao usa
    lerSensores(i, c, sensores);
    for(int k = 0; k < versao->qtdSensores; k++)
        entrada[k] = sensores[versao->sensores[k]];

    rede_calcular(Passaro[i].Cerebro, entrada, saida);

    *pular      = saida[0] > 0.5;
    *paraquedas = saida[1] > 0.5;

    // sensores[6] = paraquedas pronto; se estava pronto ele vai mesmo abrir
    if(versao->ajusteParaquedas && *paraquedas && sensores[6] > 0.5 && !ehCanoParaquedas(c))
        Passaro[i].Fitness -= PENALIDADE_DESPERDICIO;
}

/*
    Chamado uma vez por passo de simulacao.
    - ganha pontos so por estar vivo (quem vai mais longe e melhor)
    - ganha um bonus cada vez que o cano alvo muda, ou seja, passou de um cano
    - guarda o quanto esta longe do centro do buraco, pra penalizar quando morrer
*/
void ia_atualizarFitness()
{
    for(int i = 0; i < QuantidadePassaros; i++)
    {
        Passaros* p = &Passaro[i];
        if(p->Estado == 3)
            continue;

        p->Fitness += PONTOS_POR_PASSO;

        int c = ProcurarProximoObstaculo(p->X);
        if(p->CanoAlvo != -1 && c != p->CanoAlvo)
        {
            p->CanosPassados++;
            p->Fitness += PONTOS_POR_CANO;
            if(ehCanoParaquedas(p->CanoAlvo))     // o cano que ele acabou de passar
                p->CanosVermelhos++;
        }
        p->CanoAlvo = c;
        p->ErroAltura = fabs(centroBuraco(c) - p->Y);

        if(versao->ajusteParaquedas && ehCanoParaquedas(c))
        {
            double alinhado = 1.0 - p->ErroAltura / TOLERANCIA_ALINHADO;
            if(alinhado > 0)
            {
                p->Fitness += BONUS_ALINHADO * alinhado;
                if(p->Estado == 2)
                    p->Fitness += BONUS_PLANANDO * alinhado;
            }
        }
    }
}

/*
    Quando todo mundo morreu:
    1. aplica a penalidade de altura. Quem morreu perto do buraco fica na
       frente de quem bateu longe dele, mesmo tendo andado a mesma distancia.
       Isso ajuda muito nas primeiras geracoes, quando ninguem passa do
       primeiro cano.
    2. grava a linha da geracao/partida no testes.txt
    3. no modo EVOLUCAO, chama o AG pra montar a proxima geracao
*/
void ia_fimDaPartida()
{
    static Rede* cerebros[POPULACAO_MAX];
    static double fitness[POPULACAO_MAX];
    int n = POPULACAO_TAMANHO;

    int melhor = 0;
    double soma = 0;
    for(int i = 0; i < n; i++)
    {
        double f = Passaro[i].Fitness - Passaro[i].ErroAltura * PENALIDADE_ALTURA;
        if(f < 0) f = 0;
        Passaro[i].Fitness = f;

        cerebros[i] = Passaro[i].Cerebro;
        fitness[i] = f;
        soma += f;

        if(Passaro[i].CanosPassados > Passaro[melhor].CanosPassados)
            melhor = i;
    }

    if(MODO_JOGO == EVOLUCAO)
    {
        double maiorFitness = 0;
        for(int i = 0; i < n; i++)
            if(fitness[i] > maiorFitness) maiorFitness = fitness[i];

        reg_geracao(evo.geracao, DistanciaAtual, Passaro[melhor].CanosPassados,
                    Passaro[melhor].CanosVermelhos, maiorFitness, soma / n);

        ag_proximaGeracao(cerebros, fitness, n);
    }
    else
    {
        int canosIA = (n > 1) ? Passaro[1].CanosPassados : -1;
        reg_partida(DistanciaAtual, Passaro[0].CanosPassados, canosIA);
    }
}

// fitness da partida que esta rodando (o grafico desenha esse ponto ao vivo)
double ia_fitnessMaximoAtual()
{
    double m = 0;
    for(int i = 0; i < POPULACAO_TAMANHO; i++)
        if(Passaro[i].Fitness > m) m = Passaro[i].Fitness;
    return m;
}

double ia_fitnessMedioAtual()
{
    double soma = 0;
    for(int i = 0; i < POPULACAO_TAMANHO; i++)
        soma += Passaro[i].Fitness;
    return soma / POPULACAO_TAMANHO;
}

// usado no modo DUELO: carrega a melhor rede salva no passaro indicado
void ia_carregarCampeao(int i)
{
    if(rede_carregar(Passaro[i].Cerebro, evo.arquivoMelhor))
        printf("Rede carregada de '%s'\n", evo.arquivoMelhor);
    else
        printf("Usando uma rede aleatoria no passaro %d (treine no modo EVOLUCAO primeiro)\n", i);
}

#endif
