#ifndef TABULEIRO_H
#define TABULEIRO_H

#include <iostream>
#include <iomanip>
#include <string>
#include <cstdlib>

using namespace std;

#define MIN_N 2
#define MAX_N 6
#define VAZIO 0
#define MAX_N_BFS 3

struct Tabuleiro {
    int n;
    int pecas[MAX_N * MAX_N];
    int vazio;
};

// Valida a entrada do usuario
bool nValido(int n) {
    return n >= MIN_N && n <= MAX_N;
}

// Alias caso use valido(n)
bool valido(int n) {
    return nValido(n);
}

void iniciarResolvido(Tabuleiro *t, int n) {
    t->n = n;
    for (int i = 0; i < n * n - 1; i++) {
        t->pecas[i] = i + 1;
    }
    t->pecas[n * n - 1] = VAZIO;
    t->vazio = n * n - 1;
}

// Alias caso use iniciaResolvido
void iniciaResolvido(Tabuleiro *t, int n) {
    iniciarResolvido(t, n);
}

bool resolvido(const Tabuleiro *t) {
    int total = t->n * t->n;
    for (int i = 0; i < total - 1; i++) {
        if (t->pecas[i] != i + 1) {
            return false;
        }
    }
    return t->pecas[total - 1] == VAZIO;
}

bool verificarPecas(const Tabuleiro *t) {
    int total = t->n * t->n;
    int contagem[MAX_N * MAX_N] = {0};

    for (int i = 0; i < total; i++) {
        int v = t->pecas[i];
        if (v < 0 || v >= total) return false;
        contagem[v]++;
    }
    for (int i = 0; i < total; i++) {
        if (contagem[i] != 1) return false;
    }
    return t->vazio >= 0 && t->vazio < total && t->pecas[t->vazio] == VAZIO;
}

bool verificapecasiguais(const Tabuleiro *t) {
    return verificarPecas(t);
}

// Verifica se o movimento e valido
bool movimentoValido(const Tabuleiro *t, int destino) {
    int N = t->n;
    if (destino < 0 || destino >= N * N) {
        return false;
    }

    int linV = t->vazio / N, colV = t->vazio % N;
    int linD = destino / N, colD = destino % N;

    int difLin = abs(linV - linD);
    int difCol = abs(colV - colD);

    return (difLin == 0 && difCol == 1) || (difLin == 1 && difCol == 0);
}

// Faz o movimento se ele for valido. Retorna se conseguiu.
bool moverVazio(Tabuleiro *t, int destino) {
    if (!movimentoValido(t, destino)) {
        return false;
    }

    t->pecas[t->vazio] = t->pecas[destino];
    t->pecas[destino] = VAZIO;
    t->vazio = destino;
    return true;
}

int vizinhosDoVazio(const Tabuleiro *t, int viz[4]) {
    int N = t->n;
    int lin = t->vazio / N, col = t->vazio % N;
    int qtd = 0;
    if (lin > 0)     viz[qtd++] = t->vazio - N;
    if (lin < N - 1) viz[qtd++] = t->vazio + N;
    if (col > 0)     viz[qtd++] = t->vazio - 1;
    if (col < N - 1) viz[qtd++] = t->vazio + 1;
    return qtd;
}

string descreverMovimento(const Tabuleiro *t, int destino) {
    int N = t->n;
    int peca = t->pecas[destino];
    string direcao;
    if (destino == t->vazio - N)      direcao = "desce";
    else if (destino == t->vazio + N) direcao = "sobe";
    else if (destino == t->vazio - 1) direcao = "vai para a direita";
    else                              direcao = "vai para a esquerda";
    return "peca " + to_string(peca) + " " + direcao;
}

void embaralhar(Tabuleiro *t, int qtd, Pilha *historico) {
    int anterior = -1;
    for (int i = 0; i < qtd; i++) {
        int viz[4];
        int n = vizinhosDoVazio(t, viz);

        int opcoes[4], k = 0;
        for (int j = 0; j < n; j++) {
            if (viz[j] != anterior) opcoes[k++] = viz[j];
        }
        int escolhido = opcoes[rand() % k];

        anterior = t->vazio;
        empilhar(historico, t->vazio);
        moverVazio(t, escolhido);
    }
}

unsigned long long codificar(const Tabuleiro *t) {
    unsigned long long codigo = 0;
    int total = t->n * t->n;
    for (int i = 0; i < total; i++) {
        codigo = (codigo << 4) | static_cast<unsigned long long>(t->pecas[i]);
    }
    return codigo;
}

void decodificar(unsigned long long codigo, int N, Tabuleiro *t) {
    t->n = N;
    int total = N * N;
    for (int i = total - 1; i >= 0; i--) {
        t->pecas[i] = static_cast<int>(codigo & 15ULL);
        if (t->pecas[i] == VAZIO) t->vazio = i;
        codigo >>= 4;
    }
}

// Impressao no terminal
void imprimirTabuleiro(const Tabuleiro *t) {
    int N = t->n;
    string linha = "+";
    for (int c = 0; c < N; c++) linha += "----+";

    cout << linha << endl;
    for (int l = 0; l < N; l++) {
        cout << "|";
        for (int c = 0; c < N; c++) {
            int v = t->pecas[l * N + c];
            if (v == VAZIO) cout << "    |";
            else            cout << " " << setw(2) << v << " |";
        }
        cout << endl << linha << endl;
    }
}

#endif