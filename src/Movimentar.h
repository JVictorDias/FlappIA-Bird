// ============================================================
//  Movimentar.h
//  Movimento do cenario (paralaxe), chao, canos e passaros.
// ============================================================


// Move as camadas de fundo; cada uma tem uma velocidade diferente (efeito de paralaxe)
void MovimentarEnfeites()
{
    // Percorre as nuvens
    for(int i=0; i<QTD_NUVEM; i++)
    {
        // Nuvens sao a camada mais lenta: divididas por 45
        nuvem[i].X = nuvem[i].X + VELOCIDADE/45.0;

        // A nuvem saiu toda pela esquerda?
        if(nuvem[i].X <= -nuvem[i].sprite->Largura)
        {
            // Reposiciona do outro lado da tela, mantendo o ciclo
            nuvem[i].X = nuvem[i].X + nuvem[i].sprite->Largura*QTD_NUVEM;
        }
    }

    // Percorre os predios
    for(int i=0; i<QTD_PREDIO; i++)
    {
        // Predios andam mais rapido que as nuvens (divididos por 15)
        predio[i].X = predio[i].X + VELOCIDADE/15.0;

        // Saiu pela esquerda?
        if(predio[i].X <= -predio[i].sprite->Largura)
        {
            // Volta para a direita
            predio[i].X = predio[i].X + predio[i].sprite->Largura*QTD_PREDIO;
        }
    }

    // Percorre as arvores
    for(int i=0; i<QTD_ARVORE; i++)
    {
        // Arvores sao a camada mais rapida (divididas por 5)
        arvore[i].X = arvore[i].X + VELOCIDADE/5.0;

        // Saiu pela esquerda?
        if(arvore[i].X <= -arvore[i].sprite->Largura)
        {
            // Volta para a direita
            arvore[i].X = arvore[i].X + arvore[i].sprite->Largura*QTD_ARVORE;
        }
    }
}

// Move o chao na velocidade do mundo
void MovimentarChao()
{
    // Percorre os tiles
    for(int i=0; i<CHAO_QUANTIDADE; i++)
    {
        // Anda junto com a velocidade do mundo
        chao[i].X = chao[i].X + VELOCIDADE;

        // Tile saiu pela esquerda?
        if(chao[i].X <= -chao[i].sprite->Largura)
        {
            // Reposiciona no fim da fila
            chao[i].X = chao[i].X + chao[i].sprite->Largura*(CHAO_QUANTIDADE);
        }
    }
}



// Move os canos, recicla os que saem da tela e faz o sobe-e-desce
void MovimentarObstaculos()
{
    // Largura do cano
    int Largura;

    // Acumula a distancia andada para liberar o cano especial de paraquedas
    CanoParaquedasCooldown = CanoParaquedasCooldown + fabs(VELOCIDADE);
    // Percorre todos os obstaculos
    for(int i=0; i<QTD_OBSTACULOS; i++)
    {
        // Move o cano de cima para a esquerda
        canoSuperior[i].X = canoSuperior[i].X + VELOCIDADE;
        // Move o cano de baixo para a esquerda
        canoInferior[i].X = canoInferior[i].X + VELOCIDADE;

        // Largura do sprite do cano
        Largura = SpriteCano.Largura;

        // O cano saiu totalmente pela esquerda?
        if(canoSuperior[i].X + Largura < 0)
        {
            // Cria um cano novo no fim da fila (reciclagem)
            getNovoObstaculo(i,0);
        }

        // Aplica a velocidade vertical no cano de cima
        canoSuperior[i].Y = canoSuperior[i].Y + canoSuperior[i].Vy;
        // Acumula o quanto ele andou
        canoSuperior[i].AmplitudeAtual = canoSuperior[i].AmplitudeAtual + fabs(canoSuperior[i].Vy);
        // Passou do limite de amplitude?
        if(canoSuperior[i].AmplitudeAtual > canoSuperior[i].AmplitudeMaxima)
        {
            // Zera o acumulador
            canoSuperior[i].AmplitudeAtual = 0;
            // Inverte o sentido do movimento
            canoSuperior[i].Vy = -canoSuperior[i].Vy;
        }

        // Aplica a velocidade vertical no cano de baixo
        canoInferior[i].Y = canoInferior[i].Y + canoInferior[i].Vy;
        // Acumula o deslocamento
        canoInferior[i].AmplitudeAtual = canoInferior[i].AmplitudeAtual + fabs(canoInferior[i].Vy);
        // Passou do limite?
        if(canoInferior[i].AmplitudeAtual > canoInferior[i].AmplitudeMaxima)
        {
            // Zera
            canoInferior[i].AmplitudeAtual = 0;
            // Inverte o sentido
            canoInferior[i].Vy = -canoInferior[i].Vy;
        }
    }
}

// Move os passaros
void MovimentarPassaros()
{
    // Percorre todos os passaros
    for(int i=0; i<QuantidadePassaros; i++)
    {
        // Passaro morto: continua caindo ate o chao
        if(Passaro[i].Estado == 3)  /// MUERTO
        {
            // Morto ainda anda para a esquerda junto com o mundo
            Passaro[i].X = Passaro[i].X + VELOCIDADE;

            // Chegou na altura do chao?
            if(Passaro[i].Y <= 80)
            {
                // Para de cair
                Passaro[i].VelocidadeY = 0;
                // Fixa no chao
                Passaro[i].Y = 80;
            }
            // Senao...
            else
            {
                // Continua caindo
                Passaro[i].Y = Passaro[i].Y + Passaro[i].VelocidadeY;
            }
        }
        // Passaro vivo:
        else
        {
            // Acumula a distancia para liberar o paraquedas de novo
            Passaro[i].ParaquedasCooldown = Passaro[i].ParaquedasCooldown + fabs(VELOCIDADE);

            // Aplica a velocidade vertical (sobe ou cai)
            Passaro[i].Y = Passaro[i].Y + Passaro[i].VelocidadeY;

            // Saiu da tela por cima (75) ou por baixo (800)?
            if(Passaro[i].Y < 75 || Passaro[i].Y > 800)
            {
                // Morre
                MatarPassaro(i);
            }
        }
    }
}


