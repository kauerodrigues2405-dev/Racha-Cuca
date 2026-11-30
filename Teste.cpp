#include <iostream>
#include <fstream>
#include <string>
#include <cstdlib>
#include "tabuleiro.h"
#include "imagens.h"
#include "Funcoes.h"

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
