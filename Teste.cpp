#include <iostream>
#include <fstream>
#include <string>
#include <cstdlib>
#include "tabuleiro.h"
#include "imagem.h"
#include "solucao.h"
using namespace std;
int totalTestes = 0, falhas = 0;

void verificar(bool ok, const string &nome) {
    ++totalTestes;
    if (ok)cout << "[OK] " << nome << '\n';
    else {
        cout << "[FALHA] " << nome << '\n';
        ++falhas;
    }