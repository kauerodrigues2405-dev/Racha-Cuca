
#ifndef TABULEIRO
#define TABULEIRO


#include <iostream>
#include <iomanip>
#include <string>
#include <cstdlib>
#include <unordered_map>


using namespace std;

#define MIN_N 2
#define MAX_N 6
#define VAZIO 0
#define MAX_N_BFS 3

struct Tabuleiro {
    int n;
    int pecas[MAX_N*MAX_N];
    int vazio;
};


// Valida a entrada do usuario.
bool valido(int n) {
    if (n < MIN_N || n> MAX_N) {
        return false;
    }
    return true;
}


void iniciaResolvido( Tabuleiro *t, int n) {
    t->n = n;
    for ( int i = 0; i < n*n -1 ; i++) {
        t->pecas[i] = i+1;
    }
    t->pecas[n*n -1 ] = VAZIO;
    t -> vazio = n*n-1;
}

bool resolvido( Tabuleiro *t) {
    int total = t->n * t->n;
    for ( int i=0; i < total - 1; i++) {
        if (t->pecas[i] != i + 1) {
            return false;
        }
    }return t->pecas[total - 1] = VAZIO
}


bool verificapecasiguais( Tabuleiro *t) {
    int total = t->N * t->N;
    int contagem[MAX_N*MAX_N];
    for (int i = 0; i < total; i++) contagem[i] = 0;

    for (int i = 0; i < total; i++){
        int v = t->pecas[i];
        if (v < 0 || v >= total) return false;
        contagem[v]++;
    }
    for (int i = 0; i < total; i++){
        if (contagem[i] != 1) return false;
    }
    return t->pecas[t->vazio] == VAZIO;
}

//Verifica se o movimento é valido
bool movimentoValido(Tabuleiro *t, int destino){
    int N = t->N;

    if (destino < 0 || destino >= N*N) {
        return false;  // fora do tabuleiro
    }

    int linV = t->vazio / N, colV = t->vazio % N;
    int linD = destino / N,  colD = destino % N;

    int difLin = abs(linV - linD);
    int difCol = abs(colV - colD);

    return (difLin == 0 && difCol == 1) || (difLin == 1 && difCol == 0);
}

// Faz o movimento se ele for valido. Retorna se conseguiu.
bool moverVazio(Tabuleiro *t, int destino){

    if (!movimentoValido(t, destino)) {
        return false;
    }

    t->pecas[t->vazio] = t->pecas[destino];
    t->pecas[destino] = VAZIO;
    t->vazio = destino;
    return true;
}


int vizinhosDoVazio(Tabuleiro *t, int viz[4]){
    int N = t->N;
    int lin = t->vazio / N, col = t->vazio % N;
    int qtd = 0;
    if (lin > 0)     viz[qtd++] = t->vazio - N;   // cima
    if (lin < N - 1) viz[qtd++] = t->vazio + N;   // baixo
    if (col > 0)     viz[qtd++] = t->vazio - 1;   // esquerda
    if (col < N - 1) viz[qtd++] = t->vazio + 1;   // direita
    return qtd;
}



string descreverMovimento(Tabuleiro *t, int destino){
    int N = t->N;
    int peca = t->pecas[destino];
    string direcao;
    if (destino == t->vazio - N)      direcao = "desce";
    else if (destino == t->vazio + N) direcao = "sobe";
    else if (destino == t->vazio - 1) direcao = "vai para a direita";
    else                              direcao = "vai para a esquerda";
    return "peca " + to_string(peca) + " " + direcao;
}



void embaralhar(Tabuleiro *t, int qtd, Pilha *historico){
    int anterior = -1;
    for (int i = 0; i < qtd; i++){
        int viz[4];
        int n = vizinhosDoVazio(t, viz);

        // remove a posicao anterior das opcoes (para nao voltar)
        int opcoes[4], k = 0;
        for (int j = 0; j < n; j++){
            if (viz[j] != anterior) opcoes[k++] = viz[j];
        }
        int escolhido = opcoes[rand() % k];

        anterior = t->vazio;
        empilhar(historico, t->vazio);   // guarda de onde o vazio saiu
        moverVazio(t, escolhido);
    }
}



unsigned long codificar(Tabuleiro *t){
    unsigned long long codigo = 0;
    int total = t->N * t->N;
    for (int i = 0; i < total; i++){
        codigo = (codigo << 4) | (unsigned long long)t->pecas[i];
    }
    return codigo;
}



void decodificar(unsigned long codigo, int N, Tabuleiro *t){
    t->N = N;
    int total = N*N;
    for (int i = total - 1; i >= 0; i--){
        t->pecas[i] = (int)(codigo & 15ULL);
        if (t->pecas[i] == VAZIO) t->vazio = i;
        codigo >>= 4;
    }
}

// Impressao no terminal
void imprimirTabuleiro(Tabuleiro *t){
    int N = t->N;
    string linha = "+";
    for (int c = 0; c < N; c++) linha += "----+";

    cout << linha << endl;
    for (int l = 0; l < N; l++){
        cout << "|";
        for (int c = 0; c < N; c++){
            int v = t->pecas[l*N + c];
            if (v == VAZIO) cout << "    |";
            else            cout << " " << setw(2) << v << " |";
        }
        cout << endl << linha << endl;
    }
}




// Posicao do vazio em um estado codificado.
int vazioDoCodigo(unsigned long long codigo, int N){
    Tabuleiro t;
    decodificar(codigo, N, &t);
    return t.vazio;
}

bool resolverBFS(Tabuleiro *inicial, Pilha *solucao, long long &estadosVisitados){
    int N = inicial->N;
    Tabuleiro alvo;
    iniciarResolvido(&alvo, N);
    unsigned long long codInicio = codificar(inicial);
    unsigned long long codAlvo = codificar(&alvo);

    // pai[estado] = estado anterior. O inicio aponta para ele mesmo.
    unordered_map<unsigned long long, unsigned long long> pai;
    Fila *fila = inicializarFila();

    pai[codInicio] = codInicio;
    enfileirar(fila, codInicio);
    bool achou = (codInicio == codAlvo);

    while (!filaVazia(fila) && !achou){
        unsigned long long atual = frente(fila);
        desenfileirar(fila);

        Tabuleiro t;
        decodificar(atual, N, &t);

        int viz[4];
        int n = vizinhosDoVazio(&t, viz);
        for (int i = 0; i < n && !achou; i++){
            Tabuleiro prox = t;          // copia o estado atual
            moverVazio(&prox, viz[i]);
            unsigned long long cod = codificar(&prox);

            if (pai.find(cod) == pai.end()){   // ainda nao visitado
                pai[cod] = atual;
                if (cod == codAlvo) achou = true;
                else enfileirar(fila, cod);
            }
        }
    }
    delete fila;
    estadosVisitados = (long long)pai.size();
    if (!achou) return false;

    // Reconstroi o caminho: do alvo ate o inicio, empilhando
    // a posicao do vazio em cada estado (exceto o inicial).
    unsigned long long cod = codAlvo;
    while (cod != codInicio){
        empilhar(solucao, vazioDoCodigo(cod, N));
        cod = pai[cod];
    }
    return true;
}


void resolverDesfazendo(Pilha *historico, Pilha *solucao){
    for (int i = 0; i < tamanhoPilha(historico); i++){
        empilhar(solucao, historico->dados[i]);
    }
}




#endif //RACHA_CUCA_MAIN_H
