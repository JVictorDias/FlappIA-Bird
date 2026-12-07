// ============================================================
//  Colisao.h
//  Colisao AABB entre passaro e canos, alem da marcacao de passaro morto.
// ============================================================

// Marca um passaro como morto (conta so uma vez por passaro)
void MatarPassaro(int Indice)
{
    // So mata se ele ainda estiver vivo
    if(Passaro[Indice].Estado != 3)
    {
        // Estado 3 = morto
        Passaro[Indice].Estado = 3;
        // Incrementa o contador de mortos da partida
        PassarosMortos++;
    }
}

// Teste de colisao entre dois retangulos (AABB); devolve 1 se houver sobreposicao
int verificarColisao(   double X1, double Y1, double Larg1, double Alt1,
                        double X2, double Y2, double Larg2, double Alt2)
{
    // Retangulo 1 esta totalmente a esquerda do 2: nao colide
    if(X1 + Larg1 <= X2)
    {
        return 0;
    }
    // Retangulo 1 esta totalmente a direita do 2: nao colide
    if(X1 >= X2 + Larg2)
    {
        return 0;
    }
    // Retangulo 1 esta totalmente abaixo do 2: nao colide
    if(Y1 + Alt1 <= Y2)
    {
        return 0;
    }
    // Retangulo 1 esta totalmente acima do 2: nao colide
    if(Y1 >= Y2 + Alt2)
    {
        return 0;
    }
    // Se nenhum caso de separacao ocorreu, os retangulos se sobrepoem
    return 1;
}


// Calcula o retangulo de colisao do cano de CIMA mais proximo
void getAtributosProximoCanoSuperior(double PassaroX, double* X, double* Y, double* Larg, double* Alt)
{
    // Indice do cano mais proximo a frente do passaro
    int IndiceObstaculo = ProcurarProximoObstaculo(PassaroX);
    // Encolhe o retangulo para a colisao ficar justa com o desenho (sem colidir no vazio)
    double Correcao = 4;

    // X do cano, deslocado pela correcao
    *X = canoSuperior[IndiceObstaculo].X + Correcao;
    // Y do cano
    *Y = canoSuperior[IndiceObstaculo].Y;
    // Altura do sprite do cano
    *Alt = SpriteCano.Altura;
    // Largura do sprite menos a correcao dos dois lados
    *Larg = SpriteCano.Largura - 2*Correcao;
}

// Calcula o retangulo de colisao do cano de BAIXO mais proximo
void getAtributosProximoCanoInferior(double PassaroX, double* X, double* Y, double* Larg, double* Alt)
{
    // Indice do cano mais proximo
    int IndiceObstaculo = ProcurarProximoObstaculo(PassaroX);
    // Mesma correcao horizontal
    double Correcao = 4;

    // X do cano
    *X = canoInferior[IndiceObstaculo].X + Correcao;
    // Y do cano
    *Y = canoInferior[IndiceObstaculo].Y;
    // Altura do sprite
    *Alt = SpriteCano.Altura;
    // Largura ajustada
    *Larg = SpriteCano.Largura - 2*Correcao;
}

// Calcula o retangulo de colisao do passaro (centro menos metade do tamanho)
void getAtributosPassaro(int i, double* PassaroX, double* PassaroY, double* PassaroLarg, double* PassaroAlt)
{
    // Correcao para o retangulo nao pegar a transparencia do sprite
    double Correcao = 5;

    // Canto esquerdo do passaro
    *PassaroX = Passaro[i].X - Passaro[i].sprite[Passaro[i].SpriteAtual]->Largura/2.0 + Correcao;
    // Canto inferior do passaro
    *PassaroY = Passaro[i].Y - Passaro[i].sprite[Passaro[i].SpriteAtual]->Altura/2.0 + Correcao;
    // Largura util do passaro
    *PassaroLarg = Passaro[i].sprite[Passaro[i].SpriteAtual]->Largura - 2*Correcao;
    // Altura util do passaro
    *PassaroAlt  = Passaro[i].sprite[Passaro[i].SpriteAtual]->Altura - 2*Correcao;
}

// Verifica a colisao de todos os passaros vivos com os canos
void AplicarColisao()
{
    // Indice do cano proximo
    int IndiceObstaculo;
    // Retangulo do cano
    double XObstaculo, YObstaculo, AlturaObstaculo, LarguraObstaculo;
    // Retangulo do passaro
    double PassaroX, PassaroY, PassaroLarg, PassaroAlt;
    // Variaveis nao usadas (sobraram de ajustes antigos)
    int FatorDeCorrecaoHorizontal = 7;
    // Idem
    int FatorDeCorrecaoVertical = 5;

    // Percorre todos os passaros
    for(int i=0; i<QuantidadePassaros; i++)
    {
        // Ignora os que ja estao mortos
        if(Passaro[i].Estado != 3)      /// MORTO
        {
            // Calcula o retangulo do passaro
            getAtributosPassaro(i, &PassaroX, &PassaroY, &PassaroLarg, &PassaroAlt);

            // Pega o retangulo do cano de cima
            getAtributosProximoCanoSuperior(Passaro[i].X,
                                            &XObstaculo, &YObstaculo,
                                            &LarguraObstaculo, &AlturaObstaculo);

            // Colidiu com o cano de cima?
            if(verificarColisao(PassaroX,   PassaroY,   PassaroLarg,        PassaroAlt,
                                XObstaculo, YObstaculo, LarguraObstaculo,   AlturaObstaculo) == 1)
            {
                // Mata o passaro
                MatarPassaro(i);
                // Passa para o proximo passaro (nao precisa testar o cano de baixo)
                continue;
            }

            // Pega o retangulo do cano de baixo
            getAtributosProximoCanoInferior(Passaro[i].X,
                                            &XObstaculo, &YObstaculo,
                                            &LarguraObstaculo, &AlturaObstaculo);

            // Colidiu com o cano de baixo?
            if(verificarColisao(PassaroX,   PassaroY,   PassaroLarg,        PassaroAlt,
                                XObstaculo, YObstaculo, LarguraObstaculo,   AlturaObstaculo) == 1)
            {
                // Mata o passaro
                MatarPassaro(i);
            }
        }
    }
}

