#include <iostream>
#include <fstream>
#include <string>
#include <cstdlib>
#include "tabuleiro.h"
#include "imagens.h"
#include "Funcoes.h"
#include "solucao.h"

using namespace std;
int totalTestes = 0, falhas = 0;

void verificar(bool ok, const string &nome) {
    ++totalTestes;
    if (ok)
        cout << "[OK] " << nome << '\n';
    else {
        cout << "[FALHA] " << nome << '\n';
        ++falhas;
    }
}

// Imagem sintetica com tamanho escolhido.
Imagem *imagemDeTeste(int larg, int alt) {
    Imagem *img = criarImagem(larg, alt);
    for (int y = 0; y < alt; y++) {
        for (int x = 0; x < larg; x++) {
            int i = indicePixel(img, x, y);
            img->pixels[i] = (unsigned char) (x * 255 / larg);
            img->pixels[i + 1] = (unsigned char) (y * 255 / alt);
            img->pixels[i + 2] = (unsigned char) ((x + y) % 256);
        }
    }
    return img;
}


/*Aplica a solucao verificando cada movimento. Retorna true se
 todos foram validos e o tabuleiro terminou resolvido.*/
bool aplicarSolucao(Tabuleiro *t, Pilha *sol, int &qtd) {
    qtd = 0;
    while (!pilhaVazia(sol)) {
        int d = topo(sol);
        desempilhar(sol);
        if (!moverVazio(t, d)) return false; // moverVazio recusa movimento invalido
        if (!verificarPecas(t)) return false;
        qtd++;
    }
    return resolvido(t);
}


void testeEstadoInicial() {
    cout << endl << "1) Estado resolvido para N = 2..6" << endl;
    for (int N = MIN_N; N <= MAX_N; N++) {
        Tabuleiro t;
        iniciarResolvido(&t, N);
        verificar(resolvido(&t) && verificarPecas(&t) && t.vazio == N * N - 1,
                  "N=" + to_string(N) + ": pecas 1.." + to_string(N * N - 1) +
                  " uma vez, vazio no canto inferior direito");
    }
}

void testeMovimentos() {
    cout << "2) Validade dos movimentos (tabuleiro 3x3)" << endl;
    Tabuleiro t;
    iniciarResolvido(&t, 3); // vazio na posicao 8 (canto inferior direito)

    // Exemplo do enunciado: so as pecas acima e a esquerda podem ir para o vazio
    verificar(movimentoValido(&t, 5), "canto: peca de cima (pos 5) pode mover");
    verificar(movimentoValido(&t, 7), "canto: peca da esquerda (pos 7) pode mover");
    verificar(!movimentoValido(&t, 4), "diagonal (pos 4) NAO pode mover");
    verificar(!movimentoValido(&t, 2), "salto de 2 casas (pos 2) NAO pode mover");
    verificar(!movimentoValido(&t, 9), "fora do tabuleiro (pos 9) NAO pode");
    verificar(!movimentoValido(&t, -1), "posicao negativa NAO pode");
    verificar(!movimentoValido(&t, 8), "trocar com ele mesmo NAO pode");

    int viz[4];
    verificar(vizinhosDoVazio(&t, viz) == 2, "canto tem 2 vizinhos");

    // vazio na borda esquerda (pos 3): pos 2 e numericamente vizinha, mas e outra linha
    moverVazio(&t, 5);
    moverVazio(&t, 4);
    moverVazio(&t, 3);
    verificar(t.vazio == 3, "vazio levado ate a borda esquerda (pos 3)");
    verificar(!movimentoValido(&t, 2), "borda: pos 2 (fim da linha de cima) NAO e vizinha - nao atravessa a borda");
    verificar(vizinhosDoVazio(&t, viz) == 3, "borda tem 3 vizinhos");

    moverVazio(&t, 4);
    verificar(vizinhosDoVazio(&t, viz) == 4, "centro tem 4 vizinhos");
    verificar(verificarPecas(&t), "depois dos movimentos cada peca continua aparecendo uma vez");

    Tabuleiro antes = t;
    bool mudou = moverVazio(&t, 0); // diagonal do centro
    bool igual = true;
    for (int i = 0; i < 9; i++) if (t.pecas[i] != antes.pecas[i]) igual = false;
    verificar(!mudou && igual, "movimento invalido e recusado e o tabuleiro nao muda");
}



void testeResolucao(int N, int movimentos, int semente) {
    srand(semente);
    Tabuleiro t;
    iniciarResolvido(&t, N);
    Pilha *hist = inicializarPilha();
    embaralhar(&t, movimentos, hist);
    while (resolvido(&t)) embaralhar(&t, 1, hist);

    string nome = "N=" + to_string(N) + " (" + to_string(movimentos) + " mov., semente " + to_string(semente) + ")";
    verificar(verificarPecas(&t), nome + ": embaralhado tem cada peca uma vez e um vazio");

    Pilha *sol = inicializarPilha();
    string estrategia;
    if (N <= MAX_N_BFS) {
        long long vis;
        verificar(resolverBFS(&t, sol, vis), nome + ": BFS encontrou solucao");
        estrategia = "BFS";
    } else {
        resolverDesfazendo(hist, sol);
        estrategia = "pilha";
    }
    int tamSol = tamanhoPilha(sol);
    int qtd;
    verificar(aplicarSolucao(&t, sol, qtd), nome + ": " + estrategia + " com " + to_string(tamSol) +
                                            " movimentos, todos validos, termina resolvido");
    if (N <= MAX_N_BFS) {
        verificar(tamSol <= tamanhoPilha(hist), nome + ": BFS nao e maior que o embaralhamento");
    }
    delete hist;
    delete sol;
}
