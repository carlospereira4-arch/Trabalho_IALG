#ifndef FUNCTIONS_H
#define FUNCTIONS_H

#include <string>

using namespace std;

struct Filosofo {
    int identificador;
    string nome;
    int anoNascimento;
    string principaisIdeias;
    string livroMaisConhecido;
    bool ativo; // Para remoção lógica
};

// Gerenciamento de Memória
Filosofo* inicializarVetor(int capacidadeInicial);
void redimensionarVetor(Filosofo*& vetor, int& capacidade, int incremento = 10);

// Persistência de Dados
void carregarCSV(const string& nomeArquivo, Filosofo*& vetor, int& tamanho, int& capacidade);
void salvarCSV(const string& nomeArquivo, Filosofo* vetor, int tamanho);

// Funcionalidades Principais
void inserirFilosofo(Filosofo*& vetor, int& tamanho, int& capacidade);
void removerFilosofoLogico(Filosofo* vetor, int tamanho);
void removerFilosofoFisico(Filosofo* vetor, int& tamanho);

// Buscas
int buscaIterativaPorID(Filosofo* vetor, int tamanho, int idBuscado);
int buscaRecursivaPorNome(Filosofo* vetor, int inicio, int fim, const string& nomeBuscado);

// Ordenações (Sem Bubble Sort e sem biblioteca pronta)
void ordenacaoInsertionSortID(Filosofo* vetor, int tamanho);
void ordenacaoSelectionSortNome(Filosofo* vetor, int tamanho);

// Impressão
void imprimirTodos(Filosofo* vetor, int tamanho);
void imprimirAntesDeCristo(Filosofo* vetor, int tamanho);

#endif // FUNCTIONS_H