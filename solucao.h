
#ifndef SOLUCAO_H
#define SOLUCAO_H
#include <iostream>
#include <unordered_map>
#include "tabuleiro.h"
#include "Funcoes.h"

using namespace std;


// Posicao do vazio em um estado codificado.
int vazioDoCodigo(unsigned long long codigo, int N){
    Tabuleiro t;
    decodificar(codigo, N, &t);
    return t.vazio;
}

bool resolverBFS(Tabuleiro *inicial, Pilha *solucao, long long &estadosVisitados){
    int N = inicial->n;
    Tabuleiro alvo;
    iniciaResolvido(&alvo, N);
    unsigned long long codInicio = codificar(inicial);
    unsigned long long codAlvo = codificar(&alvo);

    // pai[estado] = estado anterior. O inicio aponta para ele mesmo.
    unordered_map<unsigned long long, unsigned long long> pai;
    fila *fila = inicializarFila();

    pai[codInicio] = codInicio;
    enfileirar(fila, codInicio);
    bool achou = (codInicio == codAlvo);

    while (!vazia(fila) && !achou){
        unsigned long long atual = frente(fila);
        desifileirarfila(fila);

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



#endif
