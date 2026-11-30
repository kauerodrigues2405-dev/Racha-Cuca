#ifndef FUNCOES_H
#define FUNCOES_H

#include <cstddef>
#include <string>
#include <cctype>

#define MAX_F 275000
#define MAX_P 100000

struct fila {
    int inicio, fim;
    unsigned long long dado[MAX_F];
};

// Criacao da fila
fila* inicializarFila() {
    fila *f = new fila;
    if (f != NULL) {
        f->inicio = f->fim = MAX_F - 1;
    }
    return f;
}

// Verifica se a fila esta vazia
bool vazia(const fila *f) {
    return f->inicio == f->fim;
}

// Verifica se a fila esta cheia
bool cheia(const fila *f) {
    return f->inicio == (f->fim + 1) % MAX_F;
}

// Insere o elemento na fila
void enfileirar(fila *f, unsigned long long elem) {
    if (!cheia(f)) {
        f->fim = (f->fim + 1) % MAX_F;
        f->dado[f->fim] = elem;
    }
}

// Retorna o primeiro elemento da fila
unsigned long long frente(const fila *f) {
    int idx = (f->inicio + 1) % MAX_F;
    return f->dado[idx];
}

// Remove o elemento da fila
bool desifileirarfila(fila *f) {
    if (vazia(f)) return false;
    f->inicio = (f->inicio + 1) % MAX_F;
    return true;
}

// Criacao de pilha
struct Pilha {
    int topo;
    int dados[MAX_P];
};

// Inicializa a pilha
Pilha* inicializarPilha() {
    Pilha *p = new Pilha;
    if (p != NULL) {
        p->topo = 0;
    }
    return p;
}

// Verifica se a pilha esta vazia
bool pilhaVazia(const Pilha *p) {
    return p->topo == 0;
}

// Verifica se a pilha esta cheia
bool pilhaCheia(const Pilha *p) {
    return p->topo == MAX_P;
}

// Adiciona mais elementos na pilha
bool empilhar(Pilha *p, int elem) {
    if (pilhaCheia(p)) return false;
    p->dados[p->topo] = elem;
    p->topo++;
    return true;
}

// Retorna o elemento do topo da pilha
int topo(const Pilha *p) {
    return p->dados[p->topo - 1];
}

// Remove os elementos da pilha
void desempilhar(Pilha *p) {
    if (!pilhaVazia(p)) {
        p->topo--;
    }
}

// Mostra o tamanho da pilha
int tamanhoPilha(const Pilha *p) {
    return p->topo;
}

// Converte string para inteiro com validacao
inline bool textoParaInteiro(const std::string &s, int &valor) {
    if (s.empty()) return false;
    size_t i = 0;
    bool negativo = false;
    if (s[0] == '-') {
        negativo = true;
        i = 1;
    } else if (s[0] == '+') {
        i = 1;
    }
    if (i >= s.size()) return false;

    long long acc = 0;
    for (; i < s.size(); i++) {
        unsigned char c = static_cast<unsigned char>(s[i]);
        if (!std::isdigit(c)) return false;
        acc = acc * 10 + (c - '0');
        if (!negativo && acc > 2147483647LL) return false;
        if (negativo && -acc < -2147483648LL) return false;
    }
    valor = static_cast<int>(negativo ? -acc : acc);
    return true;
}

#endif