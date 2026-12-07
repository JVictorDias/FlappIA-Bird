// ============================================================
//  Sprites.h
//  Carrega todas as imagens do jogo (cano, passaros, chao, enfeites, neuronios) e guarda tamanho + ID de cada sprite.
// ============================================================

// Definida mas nao usada nesta versao
#define OBSTACULOS_SPRITE_QUANTIDADE    8
// Quantas cores de passaro existem (arquivos flap*0.png ate flap*5.png)
#define QTD_COR_BIRDS                   6
// Quantos frames de animacao cada passaro tem (asas)
#define QTD_SPRITES_BIRDS               3

// Struct que descreve um sprite: tamanho + ID da imagem na PIG
typedef struct sprite
{
    // Largura e altura do sprite em pixels
    int Largura, Altura;
    // ID do objeto/imagem criado pela PIG (usado para desenhar)
    int Objeto;

// Fim da struct Sprite
}   Sprite;

    // Sprite do cano (o mesmo vale para o cano de baixo, so que desenhado rotacionado 180 graus)
    Sprite SpriteCano;
    // Sprite do chao
    Sprite SpriteChao;
    // Todos os sprites de passaro, indexados por [cor][frame]
    Sprite SpriteBirds[6][3];
    // Sprites dos enfeites de fundo
    Sprite SpriteNuvem, SpriteArvore, SpritePredio;
    // Sprite do paraquedas desenhado quando o passaro esta no estado 2
    Sprite SpriteParaquedas;

    // Sprite do neuronio desligado
    int SpriteNeuronDesativado;
    // Sprite do neuronio ligado
    int SpriteNeuronAtivado;
    // Brilho desenhado atras de um neuronio ativo
    int SpriteLuz;
    // Seta que aponta para os neuronios de entrada
    int SpriteSeta;


// Carrega a imagem do cano
void InicializarSpriteCano()
{
    // Cria o objeto a partir do arquivo .bmp
    SpriteCano.Objeto = CriarSprite("..\\assets\\imagens\\cano.bmp");
    // Largura fixa do cano
    SpriteCano.Largura = 86;
    // Altura fixa do cano
    SpriteCano.Altura = 836;
}

// Carrega as 6 cores x 3 frames de passaro
void InicializarSpritesBird()
{
    // Largura de cada frame (as asas mudam um pouco o tamanho)
    int Largura[3] = {54,55,58};
    // Altura de cada frame
    int Altura[3] = {46,46,46};

    // Buffer para montar o nome do arquivo
    char String[1000];

    // Para cada cor...
    for(int i=0; i<QTD_COR_BIRDS; i++)
    {
        // Para cada frame...
        for(int j=0; j<QTD_SPRITES_BIRDS; j++)
        {
            // Monta o nome do arquivo: flap<frame+1><cor>.png (ex.: flap10.png)
            sprintf(String,"..\\assets\\imagens\\flap%d%d.png", j+1, i);

            // Carrega a imagem correspondente
            SpriteBirds[i][j].Objeto = CriarSprite(String);
            // Guarda a largura
            SpriteBirds[i][j].Largura = Largura[j];
            // Guarda a altura
            SpriteBirds[i][j].Altura = Altura[j];
        }
    }
}

// Carrega os sprites usados no desenho da rede neural
void InicializarSpritesNeuronios()
{
    // Neuronio desligado: mesma imagem, colorida de preto
    SpriteNeuronDesativado = CriarSprite("..//assets//imagens//neuronio7.png");
    // Define a cor preta
    DefinirColoracao(SpriteNeuronDesativado, PRETO);

    // Neuronio ligado: mesma imagem, colorida de branco
    SpriteNeuronAtivado = CriarSprite("..//assets//imagens//neuronio7.png");
    // Define a cor branca
    DefinirColoracao(SpriteNeuronAtivado, BRANCO);

    // Imagem de brilho usada atras do neuronio ativo
    SpriteLuz = CriarSprite("..//assets//imagens//luz.png");

    // Seta das entradas
    SpriteSeta = CriarSprite("..\\assets\\imagens\\seta2.png");
    // Seta colorida de preto
    DefinirColoracao(SpriteSeta, PRETO);
}

// Carrega a imagem do chao
void InicializarSpriteChao()
{
    // Cria o objeto do chao
    SpriteChao.Objeto = CriarSprite("..\\assets\\imagens\\chao.png");
    // Largura de um tile de chao
    SpriteChao.Largura = 209;
    // Altura do chao
    SpriteChao.Altura = 75;
}

// Carrega a imagem das nuvens
void InicializarSpriteNuvem()
{
    // Cria o objeto das nuvens
    SpriteNuvem.Objeto = CriarSprite("..\\assets\\imagens\\nuvens.png");
    // Largura da imagem
    SpriteNuvem.Largura = 959;
    // Altura da imagem
    SpriteNuvem.Altura = 114;
}

// Carrega a imagem dos predios
void InicializarSpritePredio()
{
    // Cria o objeto dos predios
    SpritePredio.Objeto = CriarSprite("..\\assets\\imagens\\predios.png");
    // Largura da imagem
    SpritePredio.Largura = 959;
    // Altura da imagem
    SpritePredio.Altura = 54;
}

// Carrega a imagem das arvores
void InicializarSpriteArvore()
{
    // Cria o objeto das arvores
    SpriteArvore.Objeto = CriarSprite("..\\assets\\imagens\\arvores.png");
    // Largura da imagem
    SpriteArvore.Largura = 959;
    // Altura da imagem
    SpriteArvore.Altura = 52;
}

// Carrega a imagem do paraquedas
void InicializarSpriteParaquedas()
{
    // Cria o objeto do paraquedas
    SpriteParaquedas.Objeto = CriarSprite("..\\assets\\imagens\\paraquedas.png");
    // Largura do paraquedas
    SpriteParaquedas.Largura = 50;
    // Altura do paraquedas
    SpriteParaquedas.Altura = 50;
}

// Carrega TODOS os sprites do jogo; e chamada uma unica vez no inicio
void InicializarSprites()
{
    // Enfeites de fundo
    InicializarSpriteNuvem();
    // Predios
    InicializarSpritePredio();
    // Arvores
    InicializarSpriteArvore();

    // Chao
    InicializarSpriteChao();

    // Cano
    InicializarSpriteCano();
    // Passaros
    InicializarSpritesBird();
    // Neuronios/luz/seta do painel da rede
    InicializarSpritesNeuronios();

    // Paraquedas
    InicializarSpriteParaquedas();

}


// Devolve o sprite do frame Indice na cor Cor
Sprite* getPassaroSprite(int Indice, int Cor)
{
    // SpriteBirds e indexado por [cor][frame]
    return &SpriteBirds[Cor][Indice];
}



