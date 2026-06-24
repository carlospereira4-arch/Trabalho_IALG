#include <iostream>
#include "functions.h"

using namespace std;

int main() {
    int capacidade = 60; // Capacidade inicial condizente com a lista de 60 filósofos
    int tamanho = 0;
    Filosofo* bancoDados = inicializarVetor(capacidade);

    // Carrega os 60 filósofos gerados previamente do arquivo CSV
    carregarCSV("filosofos.csv", bancoDados, tamanho, capacidade);

    int opcao = 0;
    while (opcao != 9) {
        cout << "\n====== SISTEMA DE CADASTRO: FILOSOFOS ======\n";
        cout << "1. Listar todos os filosofos ativos\n";
        cout << "2. Inserir novo filosofo\n";
        cout << "3. Remover filosofo (Logica)\n";
        cout << "4. Remover filosofo (Fisica)\n";
        cout << "5. Buscar filosofo por ID (Iterativa)\n";
        cout << "6. Buscar filosofo por Nome (Recursiva)\n";
        cout << "7. Ordenar por ID (Insertion Sort)\n";
        cout << "8. Ordenar por Nome (Selection Sort)\n";
        cout << "9. Salvar e Sair\n";
        cout << "Escolha uma opcao: ";
        cin >> opcao;

        if (cin.fail()) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Opcao invalida. Tente novamente.\n";
            continue;
        }

        switch (opcao) {
            case 1:
                int subOpcao;
                cout << "1. Exibir tudo | 2. Apenas os nascidos A.C.: ";
                cin >> subOpcao;
                if (subOpcao == 2) imprimirAntesDeCristo(bancoDados, tamanho);
                else imprimirTodos(bancoDados, tamanho);
                break;
            case 2:
                inserirFilosofo(bancoDados, tamanho, capacidade);
                break;
            case 3:
                removerFilosofoLogico(bancoDados, tamanho);
                break;
            case 4:
                removerFilosofoFisico(bancoDados, tamanho);
                break;
            case 5: {
                int id;
                cout << "Digite o ID para busca: ";
                cin >> id;
                int idx = buscaIterativaPorID(bancoDados, tamanho, id);
                if (idx != -1) {
                    cout << "Encontrado! Nome: " << bancoDados[idx].nome << " | Obra: " << bancoDados[idx].livroMaisConhecido << endl;
                } else cout << "Filosofo nao encontrado ou inativo.\n";
                break;
            }
            case 6: {
                string nome;
                cout << "Digite o nome exato para busca: ";
                cin.ignore();
                getline(cin, nome);
                int idx = buscaRecursivaPorNome(bancoDados, 0, tamanho - 1, nome);
                if (idx != -1) {
                    cout << "Encontrado em profundidade! ID: " << bancoDados[idx].identificador << " | Ideia: " << bancoDados[idx].principaisIdeias << endl;
                } else cout << "Filosofo nao encontrado.\n";
                break;
            }
            case 7:
                ordenacaoInsertionSortID(bancoDados, tamanho);
                break;
            case 8:
                ordenacaoSelectionSortNome(bancoDados, tamanho);
                break;
            case 9:
                salvarCSV("filosofos.csv", bancoDados, tamanho);
                break;
            default:
                cout << "Opcao invalida!\n";
                break;
        }
    }

    // Liberação cuidadosa da memória dinâmica alocada antes de finalizar
    delete[] bancoDados;
    return 0;
}