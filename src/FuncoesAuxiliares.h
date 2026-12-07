// ============================================================
//  FuncoesAuxiliares.h
//  Utilidades: leitura de teclas e busca do proximo cano.
// ============================================================


// Avisa o compilador que essa funcao existe (ela esta no main.cpp)
void InicializarNovaPartida();

// Le a tecla pressionada e atualiza o estado do jogo
void VerificarTeclas()
{
    // Nos modos EVOLUCAO e DUELO as setas controlam a velocidade da simulacao
    if(MODO_JOGO != 1)
    {
        // Seta para baixo...
        if(PIG_Tecla == TECLA_BAIXO)
        {
            // Diminui o periodo pela metade (simulacao mais rapida)
            Periodo = Periodo/2.0;
        }
        // Seta para cima...
        if(PIG_Tecla == TECLA_CIMA)
        {
            // Dobra o periodo (simulacao mais lenta)
            Periodo = Periodo*2.0;
        }
    }

    // ESC...
    if(PIG_Tecla == TECLA_ESC)
    {
        // Inverte o sinal: liga/desliga o desenho da tela
        DesenharTela = -DesenharTela;
    }

    // Espaco pede um pulo
    if(PIG_Tecla == TECLA_BARRAESPACO)
    {
        // Sinaliza o pulo (consumido em ControlarEstadoPassaros)
        SinalPular = 1;
    }

    // Tecla Z pede o paraquedas
    if(PIG_Tecla == TECLA_z)
    {
        // Sinaliza o paraquedas (consumido em ControlarEstadoPassaros)
        SinalParaquedas = 1;
    }
}

// Acha o cano mais a direita (o ultimo da fila), para criar o proximo depois dele
int procurarUltimoObstaculo()
{
    // Guarda o maior X encontrado (o nome Menor ficou confuso: na pratica e o MAIOR)
    double Menor = canoSuperior[0].X;
    // Indice desse cano
    int Indice = 0;

    // Percorre os demais canos
    for(int i=1; i<QTD_OBSTACULOS; i++)
    {
        // Se este cano esta mais a direita que o atual...
        if(canoSuperior[i].X > Menor)
        {
            // Atualiza o maior X
            Menor = canoSuperior[i].X;
            // Atualiza o indice
            Indice = i;
        }
    }

    // Devolve o indice do cano mais a direita
    return Indice;
}


// Acha o cano mais proximo a frente do passaro (usado como entrada da rede)
int ProcurarProximoObstaculo(double X)
{
    // Indice do cano escolhido
    int Indice;
    // Menor X encontrado entre os canos validos
    double Menor;
    // Largura do cano
    int Largura;

    // Comeca com um valor bem grande
    Menor = 9999999;
    // Indice inicial
    Indice = 0;
    // Percorre todos os canos
    for(int i=0; i<QTD_OBSTACULOS; i++)
    {
        // Largura do sprite do cano
        Largura = canoSuperior[i].sprite->Largura;

        // So considera o cano se ele estiver a frente do passaro (borda direita do cano passa do bico)
        if(canoSuperior[i].X < Menor && canoSuperior[i].X + Largura > X-(SpriteBirds[0][0].Largura/2))
        {
            // Atualiza o menor X
            Menor = canoSuperior[i].X;
            // Guarda o indice
            Indice = i;
        }
    }

    // Devolve o cano mais proximo a frente
    return Indice;
}


