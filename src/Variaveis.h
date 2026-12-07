// ============================================================
//  Variaveis.h
//  Variaveis globais: passaros, canos, chao, enfeites, fontes, timers, populacao e historico do grafico.
// ============================================================



    // Paleta de 8 cores; cada passaro recebe uma cor diferente para facilitar a visualizacao
    PIG_Cor     Cores[8] = {CINZA, AMARELO, VERDE, VERMELHO, AZUL, CIANO, LARANJA, ROXO};

    // Array global com todos os passaros (cada posicao e um individuo da populacao)
    Passaros    Passaro[POPULACAO_MAX];
    // Quantos passaros ja foram realmente alocados/criados
    int         QuantidadePassaros = 0;
    // Vira 1 quando o jogador aperta ESPACO (usado nos modos TESTE e DUELO)
    int         SinalPular = 0;
    // Vira 1 quando o jogador aperta Z (abrir paraquedas)
    int         SinalParaquedas = 0;

    // Ponteiro para o passaro que esta mais a frente; a rede dele e desenhada na tela
    Passaros*   MelhorPassaro;

    // Tiles do chao
    Chao        chao[CHAO_QUANTIDADE];
    // Dados do grafico de fitness
    Grafico     grafico;
    // Enfeites de fundo; cada camada se move em velocidade diferente (efeito de paralaxe)
    Enfeite     arvore[QTD_ARVORE], nuvem[QTD_NUVEM], predio[QTD_PREDIO];

    // Canos de cima (um para cada obstaculo)
    Obstaculo   canoSuperior[QTD_OBSTACULOS];
    // Canos de baixo (um para cada obstaculo)
    Obstaculo   canoInferior[QTD_OBSTACULOS];

    // IDs das fontes carregadas (a PIG devolve um numero para cada fonte)
    int         Fonte, FontePequena, FonteVermelha, FonteAzul, FontePretaGrande, FonteAzulGrande;
    // Velocidade horizontal do mundo; negativa faz tudo andar para a esquerda
    double      VELOCIDADE;
    // Timer principal que controla o 'clock' da simulacao
    int         TimerGeral = 0;
    // Duracao de cada passo da simulacao, em segundos (setas cima/baixo alteram)
    double      Periodo = 0.005;
    // Distancia percorrida: o recorde historico e a da partida atual
    double      DistanciaRecorde, DistanciaAtual;

    // Quantos passaros morreram na partida atual
    int         PassarosMortos;
    // Indice do obstaculo da vez; declarado mas nao usado nesta versao
    int         ObstaculoDaVez = 1;
    // 1 = desenha a tela, -1 = nao desenha (a tecla ESC alterna)
    int         DesenharTela = 1;

    // Tamanho da populacao; muda conforme o MODO_JOGO
    int         POPULACAO_TAMANHO;

    // Distancia acumulada para criar um cano especial com abertura pequena (paraquedas)
    double      CanoParaquedasCooldown;

