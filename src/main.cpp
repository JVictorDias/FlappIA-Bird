// ============================================================
//  main.cpp
//  Ponto de entrada do jogo: modos (EVOLUCAO/TESTE/DUELO), loop principal, gravidade e controle dos passaros.
//  Toda a parte de IA (rede, AG, sensores, fitness) fica em src/ia/.
// ============================================================

// Escolhe o modo do jogo: 0 = EVOLUCAO, 1 = TESTE, 2 = DUELO (veja os defines abaixo)
#define MODO_JOGO                   0
// Modo treino: a populacao evolui com algoritmo genetico
#define EVOLUCAO                    0
// Modo manual: o jogador controla o passaro pelo teclado (tipo no jogo original)
#define TESTE                       1
// Modo duelo: a rede salva joga sozinha e o jogador joga junto
#define DUELO                       2

// Tamanho maximo do array de passaros (limite de memoria)
#define POPULACAO_MAX               5000

// Escala do desenho da rede neural (1 = tamanho normal)
#define TAXA_GRAFICO_NEURAL         1
// Largura da area reservada para o desenho da rede
#define LARG_GRAFICO_NEURAL        ((1110 + 75)/TAXA_GRAFICO_NEURAL)
// Altura da area reservada para o desenho da rede
#define ALT_GRAFICO_NEURAL         ((693 + 693)/TAXA_GRAFICO_NEURAL)

// Biblioteca grafica PIG (janela, sprites, fontes, teclado, timers)
#include "PIG.h"
// Rede neural (o struct Rede e usado dentro de Passaros)
#include "ia/Rede.h"
// Sprites do jogo
#include "Sprites.h"
// Structs e constantes do jogo
#include "Tipos.h"
// Variaveis globais do jogo
#include "Variaveis.h"
// Funcoes auxiliares (teclas, procura de cano)
#include "FuncoesAuxiliares.h"
// IA: sensores, fitness e algoritmo genetico
#include "ia/ControleIA.h"

// Funcoes de desenho
#include "Desenhar.h"

// Funcoes de inicializacao
#include "Inicializar.h"
// Alocacao de passaros
#include "Alocacoes.h"

// Verificacao de colisao
#include "Colisao.h"
// Movimentacao de tudo que se move
#include "Movimentar.h"
// Atualizacoes por frame (animacao, angulo, melhor passaro)
#include "Atualizar.h"




// Aplica a gravidade em todos os passaros
void AplicarGravidade()
{
    // Percorre a populacao
    for(int i=0; i<QuantidadePassaros; i++)
    {
        // O paraquedas (estado 2) nao cai; os mortos continuam caindo
        if(Passaro[i].Estado != 2)
        {
            // Gravidade: tira 0,08 da velocidade vertical a cada passo
            Passaro[i].VelocidadeY = Passaro[i].VelocidadeY - 0.08;
        }
    }
}

// Mesma fisica de antes, so separada em funcoes pra nao repetir 4 vezes
void FazerPular(int i)
{
    Passaro[i].VelocidadeY = 3.5;
    Passaro[i].Angulo = 45.0;
    Passaro[i].Estado = 1;
}

void FazerAbrirParaquedas(int i)
{
    Passaro[i].ParaquedasCooldown = 0;
    Passaro[i].VelocidadeY = -0.05;
    Passaro[i].Angulo = 0;
    Passaro[i].Estado = 2;
}

// Decide o que cada passaro vivo faz neste passo (rede neural ou teclado)
void ControlarEstadoPassaros()
{
    for(int i=0; i<QuantidadePassaros; i++)
    {
        if(Passaro[i].Estado == 3)
            continue;

        int paraquedasPronto = Passaro[i].ParaquedasCooldown >= 4000.0;

        // nos modos TESTE e DUELO o passaro 0 e do jogador
        if(i == 0 && (MODO_JOGO == TESTE || MODO_JOGO == DUELO))
        {
            if(SinalPular == 1)
            {
                SinalPular = 0;
                FazerPular(i);
            }
            if(SinalParaquedas == 1 && paraquedasPronto)
            {
                SinalParaquedas = 0;
                FazerAbrirParaquedas(i);
            }
            continue;
        }

        int pular, paraquedas;
        ia_decidir(i, &pular, &paraquedas);

        if(pular)
            FazerPular(i);
        if(paraquedas && paraquedasPronto)
            FazerAbrirParaquedas(i);
    }
}

// Reinicia uma partida: zera a distancia, recria os canos e reposiciona os passaros
void InicializarNovaPartida()
{
    // Zera a distancia da partida
    DistanciaAtual = 0;
    // Velocidade negativa: o mundo anda para a esquerda
    VELOCIDADE = -1;
    // Nenhum morto ainda
    PassarosMortos = 0;

    // Recria a fila de canos
    InicializarObstaculos();

    // Percorre a populacao
    for(int i=0; i<POPULACAO_TAMANHO; i++)
    {
        // Posiciona o passaro com X e Y sorteados perto do inicio da tela
        InicializarPassaro(i, 100 + (rand()%401), 150 + rand()%551);
    }

    // Recalcula quem e o melhor passaro
    MelhorPassaro = getMelhorPassaro();
}

// Fecha a partida: guarda o recorde se a distancia atual foi maior
void EncerrarPartida()
{
    // Bateu o recorde?
    if(DistanciaAtual > DistanciaRecorde)
    {
        // Atualiza o recorde
        DistanciaRecorde = DistanciaAtual;
    }
}

// Verifica se a partida acabou (todos morreram)
void VerificarFimDePartida()
{
    // Todos os passaros morreram?
    if(PassarosMortos == POPULACAO_TAMANHO)
    {
        // Guarda o recorde
        EncerrarPartida();

        // Registra o resultado no testes.txt e, no modo evolucao,
        // o AG monta a proxima geracao em cima dos cerebros atuais
        ia_fimDaPartida();

        // Comeca uma partida nova
        InicializarNovaPartida();
    }
}

// Faz toda a configuracao inicial, antes do loop principal
void ConfiguracoesIniciais()
{
    // Abre a janela do jogo
    CriarJanela("Flappy Bird", 0);

    // Modo evolucao:
    if(MODO_JOGO == EVOLUCAO)
    {
        // tamanho da populacao fica na configuracao da IA
        POPULACAO_TAMANHO = versao->populacao;
    }
    // Modo teste:
    if(MODO_JOGO == TESTE)
    {
        // Apenas 1 passaro (o do jogador)
        POPULACAO_TAMANHO = 1;
    }
    // Modo duelo:
    if(MODO_JOGO == DUELO)
    {
        // Dois passaros: o do jogador e o da rede
        POPULACAO_TAMANHO = 2;
    }

    // Carrega todas as imagens
    InicializarSprites();

    // Posiciona as nuvens
    InicializarNuvem();
    // Posiciona os predios
    InicializarPredio();
    // Posiciona as arvores
    InicializarArvore();

    // Cria o chao
    InicializarChao();
    // Zera o grafico
    InicializarGrafico();

    // Aloca a populacao de passaros
    AlocarPassaros();

    // Prepara o AG e abre o registro do testes.txt
    ia_iniciar();

    // No duelo o passaro 1 usa a melhor rede salva pelo treino
    if(MODO_JOGO == DUELO)
    {
        ia_carregarCampeao(1);
    }

    // Cria o timer principal
    TimerGeral          = CriarTimer();
    // Fonte pequena, preta
    FontePequena        = CriarFonteNormal("..\\assets\\fontes\\arial.ttf", 11, PRETO,      0, PRETO);
    // Fonte normal, preta
    Fonte               = CriarFonteNormal("..\\assets\\fontes\\arial.ttf", 15, PRETO,      0, PRETO);
    // Fonte grande, preta
    FontePretaGrande    = CriarFonteNormal("..\\assets\\fontes\\arial.ttf", 18, PRETO,      0, PRETO);
    // Fonte vermelha
    FonteVermelha       = CriarFonteNormal("..\\assets\\fontes\\arial.ttf", 15, VERMELHO,   0, PRETO);
    // Fonte azul
    FonteAzul           = CriarFonteNormal("..\\assets\\fontes\\arial.ttf", 15, AZUL,       0, PRETO);
    // Fonte azul grande
    FonteAzulGrande     = CriarFonteNormal("..\\assets\\fontes\\arial.ttf", 18, AZUL,       0, PRETO);
    // Zera o recorde
    DistanciaRecorde    = 0;

    // Comeca a primeira partida
    InicializarNovaPartida();

    // Define o melhor passaro inicial
    MelhorPassaro       = getMelhorPassaro();
}

// Um passo da simulacao (antes ficava direto dentro do while do main).
// Separado numa funcao pra poder rodar varios passos por quadro no modo turbo.
void PassoSimulacao()
{
    // Move os enfeites de fundo
    MovimentarEnfeites();
    // Move o chao
    MovimentarChao();
    // Move os canos
    MovimentarObstaculos();
    // Move os passaros
    MovimentarPassaros();

    // Troca o frame da animacao das asas
    AtualizarFramePassaro();
    // Atualiza a inclinacao do bico
    AtualizarAnguloPassaro();
    // Atualiza qual passaro e o melhor
    AtualizarMelhorPassaro();

    // Aplica a gravidade
    AplicarGravidade();
    // Verifica colisoes
    AplicarColisao();

    // Pontua quem ainda esta vivo
    ia_atualizarFitness();
    // A rede (ou o jogador) decide pular / abrir paraquedas
    ControlarEstadoPassaros();

    // Soma a distancia percorrida neste passo
    DistanciaAtual = DistanciaAtual + fabs(VELOCIDADE);
    // Limite de seguranca: se passar de 1 milhao de pixels...
    if(DistanciaAtual > 1000000 && DistanciaAtual > DistanciaRecorde)
    {
        // Forca o fim da partida
        PassarosMortos = POPULACAO_TAMANHO;
    }

    // Verifica se a partida acabou e reinicia se preciso
    VerificarFimDePartida();
}

// Funcao principal do programa
int main(int argc, char* args[])
{
    // Qual versao da IA usar (FlappIA.exe <numero>, ou VERSAO_IA_PADRAO)
    ia_escolherVersao(argc, args);
    // Faz a configuracao inicial
    ConfiguracoesIniciais();

    // Loop principal: roda enquanto a janela estiver aberta
    while(PIG_JogoRodando == 1)
    {
        // Processa os eventos da janela e do teclado
        AtualizarJanela();
        // Le a tecla pressionada
        VerificarTeclas();

        // T liga/desliga o turbo (so faz sentido treinando)
        if(PIG_Tecla == TECLA_t && MODO_JOGO == EVOLUCAO)
        {
            ModoTurbo = !ModoTurbo;
        }

        if(ModoTurbo)
        {
            // Turbo: simula o maximo de passos que der em ~1/60 s e so
            // depois desenha um quadro. A simulacao nao fica mais presa
            // ao Periodo nem a velocidade do desenho.
            Uint32 inicio = SDL_GetTicks();
            do
            {
                PassoSimulacao();
            } while(SDL_GetTicks() - inicio < IA_TURBO_MS_POR_QUADRO);

            Desenhar();
        }
        else
        {
            // Desenha o frame atual
            Desenhar();

            // Ja passou o tempo de um passo da simulacao?
            if(TempoDecorrido(TimerGeral) >= Periodo)
            {
                PassoSimulacao();
                // Reinicia o timer para o proximo passo
                ReiniciarTimer(TimerGeral);
            }
        }
    }
    // Fecha a janela e libera os recursos
    FinalizarJanela();

    // Fim do programa
    return 0;
}
