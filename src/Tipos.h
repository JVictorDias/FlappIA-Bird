// ============================================================
//  Tipos.h
//  Structs do jogo (Passaros, Obstaculo, Chao, Grafico, Enfeite) e constantes de quantidade.
// ============================================================

// Largura (em geracoes) do grafico de fitness desenhado no painel da direita
#define LARG_GRAFICO            297
// Quantos tiles de chao existem lado a lado para o cenario rolar sem emenda
#define CHAO_QUANTIDADE         10

// Definida por heranca de versao antiga, nao e usada nesta versao
#define QTD_SPRITE_CACTUS       6
// Quantos pares de canos (obstaculos) existem ao mesmo tempo no jogo
#define QTD_OBSTACULOS          6

// Quantas nuvens ficam no fundo (camada mais distante)
#define QTD_NUVEM               3
// Quantos predios ficam no fundo (camada do meio)
#define QTD_PREDIO              3
// Quantas arvores ficam no fundo (camada mais proxima)
#define QTD_ARVORE              3


// Struct que representa UM passaro; cada individuo da populacao e um destes
typedef struct passaros
{
    // Posicao do centro do passaro na tela (X para a direita, Y para cima)
    double X, Y;
    // Velocidade vertical: positiva sobe, negativa cai (a gravidade diminui esse valor)
    double VelocidadeY;
    // Angulo de inclinacao do sprite, em graus
    double Angulo;

    // Ponteiros para os 3 frames de animacao (asas) da cor deste passaro
    Sprite* sprite[QTD_SPRITES_BIRDS];
    // Qual dos 3 frames esta sendo desenhado agora (0, 1 ou 2)
    int SpriteAtual;

    // Estado do passaro: 0=normal, 1=subindo (pulo), 2=paraquedas, 3=morto
    int Estado;
    // Timer que marca quando trocar o frame da animacao
    int TimerFrame;

    // --- parte da IA ---
    Rede*  Cerebro;         // os pesos dessa rede sao o genoma do passaro
    double Fitness;
    int    CanosPassados;
    int    CanosVermelhos;  // quantos desses eram o cano do paraquedas
    int    CanoAlvo;        // indice do cano que ele esta encarando agora
    double ErroAltura;      // distancia ate o centro do buraco no ultimo passo vivo

    // Distancia acumulada desde o ultimo paraquedas (libera quando passa de 4000)
    double ParaquedasCooldown;

// Fim da struct Passaros
}   Passaros;

// Struct de um obstaculo (um par de canos: um em cima e um embaixo)
typedef struct obstaculo
{
    // Posicao X e Y do cano na tela
    double X, Y;
    // Velocidade vertical do cano: os canos sobem e descem sozinhos
    double Vy;
    // Quanto o cano pode andar para um lado antes de inverter o movimento
    double AmplitudeMaxima;
    // Quanto o cano ja andou desde a ultima inversao
    double AmplitudeAtual;
    // Sprite (imagem) usada para desenhar o cano
    Sprite* sprite;

// Fim da struct Obstaculo
}   Obstaculo;

// Struct de um tile do chao
typedef struct chao
{
    // Posicao X e Y do tile
    double X, Y;
    // Sprite (imagem) do chao
    Sprite* sprite;

// Fim da struct Chao
}   Chao;

// Struct com os dados do grafico de fitness (na pratica o codigo usa os arrays globais de Variaveis.h)
typedef struct grafico
{
    // Historico do fitness medio por geracao
    double MediaFitness[LARG_GRAFICO];
    // Historico do melhor fitness por geracao
    double MelhorFitness[LARG_GRAFICO];

// Fim da struct Grafico
}   Grafico;

// Struct de um enfeite de fundo (nuvem, predio ou arvore)
typedef struct enfeite
{
    // Posicao X e Y do enfeite
    double X, Y;
    // Sprite (imagem) do enfeite
    Sprite* sprite;

// Fim da struct Enfeite
}   Enfeite;



