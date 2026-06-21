#ifndef FUNCTIONS_H
#define FUNCTIONS_H

#include <string>

using namespace std;

struct Filosofo {
    string nome;
    string obra;
    int anoNascimento;
};

Filosofo* inicializarVetor(int capacidadeInicial = 60);
void redimensionarVetor(Filosofo*& vetor, int& capacidade, int incremento = 10);

#endif // FUNCTIONS_H
