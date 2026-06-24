#include "functions.h"
#include <iostream>
#include <fstream>
#include <sstream>

// Aloca o vetor inicial dinamicamente
Filosofo* inicializarVetor(int capacidadeInicial) {
    return new Filosofo[capacidadeInicial];
}

// Redimensionamento manual exigido pelo enunciado
void redimensionarVetor(Filosofo*& vetor, int& capacidade, int incremento) {
    int novaCapacidade = capacidade + incremento;
    Filosofo* novoVetor = new Filosofo[novaCapacidade];

    for (int i = 0; i < capacidade; i++) {
        novoVetor[i] = vetor[i];
    }

    delete[] vetor;
    vetor = novoVetor;
    capacidade = novaCapacidade;
    cout << "\n[Vetor redimensionado manualmente para " << capacidade << " posicoes]\n";
}

// Função auxiliar para tratar a leitura de campos com aspas no CSV
string lerCampoCSV(stringstream& ss) {
    string campo;
    if (ss.peek() == '"') {
        ss.get(); // Remove aspa inicial
        getline(ss, campo, '"');
        char c;
        ss.get(c); // Remove a vírgula subsequente
    } else {
        getline(ss, campo, ',');
    }
    return campo;
}

void carregarCSV(const string& nomeArquivo, Filosofo*& vetor, int& tamanho, int& capacidade) {
    ifstream arquivo(nomeArquivo);
    if (!arquivo.is_open()) {
        cerr << "Erro ao abrir o arquivo para leitura!" << endl;
        return;
    }

    string linha;
    getline(arquivo, linha); // Pula o cabeçalho do CSV

    while (getline(arquivo, linha)) {
        if (linha.empty()) continue;

        if (tamanho >= capacidade) {
            redimensionarVetor(vetor, capacidade, 10);
        }

        stringstream ss(linha);
        string idStr, nome, anoStr, ideias, livro;

        idStr = lerCampoCSV(ss);
        nome = lerCampoCSV(ss);
        anoStr = lerCampoCSV(ss);
        ideias = lerCampoCSV(ss);
        livro = lerCampoCSV(ss);

        vetor[tamanho].identificador = stoi(idStr);
        vetor[tamanho].nome = nome;
        vetor[tamanho].anoNascimento = stoi(anoStr);
        vetor[tamanho].principaisIdeias = ideias;
        vetor[tamanho].livroMaisConhecido = livro;
        vetor[tamanho].ativo = true; // Inicialmente todos estão ativos
        tamanho++;
    }
    arquivo.close();
}

void salvarCSV(const string& nomeArquivo, Filosofo* vetor, int tamanho) {
    ofstream arquivo(nomeArquivo);
    if (!arquivo.is_open()) {
        cerr << "Erro ao abrir o arquivo para escrita!" << endl;
        return;
    }

    arquivo << "Identificador,Nome,Ano de nascimento,Principais Ideias,Livro mais conhecido\n";
    for (int i = 0; i < tamanho; i++) {
        // Ignora os que foram removidos logicamente na hora de salvar permanentemente
        if (!vetor[i].ativo) continue; 

        arquivo << vetor[i].identificador << ",";
        arquivo << "\"" << vetor[i].nome << "\",";
        arquivo << vetor[i].anoNascimento << ",";
        arquivo << "\"" << vetor[i].principaisIdeias << "\",";
        arquivo << "\"" << vetor[i].livroMaisConhecido << "\"\n";
    }
    arquivo.close();
    cout << "Dados gravados no arquivo CSV com sucesso!\n";
}

void inserirFilosofo(Filosofo*& vetor, int& tamanho, int& capacidade) {
    if (tamanho >= capacidade) {
        redimensionarVetor(vetor, capacidade, 5);
    }

    Filosofo f;
    cout << "\n--- Inserir Novo Filosofo ---\n";
    cout << "ID (Inteiro): ";
    cin >> f.identificador;
    cin.ignore();
    cout << "Nome: ";
    getline(cin, f.nome);
    cout << "Ano de Nascimento (use negativo para A.C.): ";
    cin >> f.anoNascimento;
    cin.ignore();
    cout << "Principais Ideias: ";
    getline(cin, f.principaisIdeias);
    cout << "Livro Mais Conhecido: ";
    getline(cin, f.livroMaisConhecido);
    f.ativo = true;

    vetor[tamanho] = f;
    tamanho++;
    cout << "Filosofo inserido com sucesso no final do vetor!\n";
}

void removerFilosofoLogico(Filosofo* vetor, int tamanho) {
    int id;
    cout << "Digite o ID do filosofo para Remocao Logica: ";
    cin >> id;

    for (int i = 0; i < tamanho; i++) {
        if (vetor[i].identificador == id && vetor[i].ativo) {
            vetor[i].ativo = false;
            cout << "Filosofo '" << vetor[i].nome << "' desativado logicamente.\n";
            return;
        }
    }
    cout << "Filosofo ativo com ID informado nao encontrado.\n";
}

void removerFilosofoFisico(Filosofo* vetor, int& tamanho) {
    int id;
    cout << "Digite o ID do filosofo para Remocao Fisica: ";
    cin >> id;

    for (int i = 0; i < tamanho; i++) {
        if (vetor[i].identificador == id) {
            cout << "Filosofo '" << vetor[i].nome << "' removido fisicamente.\n";
            // Desloca todos os elementos posteriores uma casa para trás
            for (int j = i; j < tamanho - 1; j++) {
                vetor[j] = vetor[j + 1];
            }
            tamanho--;
            return;
        }
    }
    cout << "Filosofo com ID informado nao encontrado.\n";
}

// Busca 1: Iterativa por ID
int buscaIterativaPorID(Filosofo* vetor, int tamanho, int idBuscado) {
    for (int i = 0; i < tamanho; i++) {
        if (vetor[i].identificador == idBuscado && vetor[i].ativo) {
            return i;
        }
    }
    return -1;
}

// Busca 2: Recursiva por Nome (Ignora maiúsculas/minúsculas básicas)
int buscaRecursivaPorNome(Filosofo* vetor, int inicio, int fim, const string& nomeBuscado) {
    if (inicio > fim) return -1;
    if (vetor[inicio].ativo && vetor[inicio].nome == nomeBuscado) return inicio;
    return buscaRecursivaPorNome(vetor, inicio + 1, fim, nomeBuscado);
}

// Ordenacao 1: Insertion Sort por ID
void ordenacaoInsertionSortID(Filosofo* vetor, int tamanho) {
    for (int i = 1; i < tamanho; i++) {
        Filosofo chave = vetor[i];
        int j = i - 1;
        while (j >= 0 && vetor[j].identificador > chave.identificador) {
            vetor[j + 1] = vetor[j];
            j--;
        }
        vetor[j + 1] = chave;
    }
    cout << "Vetor ordenado por ID via Insertion Sort.\n";
}

// Ordenacao 2: Selection Sort por Nome
void ordenacaoSelectionSortNome(Filosofo* vetor, int tamanho) {
    for (int i = 0; i < tamanho - 1; i++) {
        int minIdx = i;
        for (int j = i + 1; j < tamanho; j++) {
            if (vetor[j].nome < vetor[minIdx].nome) {
                minIdx = j;
            }
        }
        if (minIdx != i) {
            Filosofo temp = vetor[i];
            vetor[i] = vetor[minIdx];
            vetor[minIdx] = temp;
        }
    }
    cout << "Vetor ordenado por Nome via Selection Sort.\n";
}

void imprimirTodos(Filosofo* vetor, int tamanho) {
    cout << "\n------------------- LISTA DE FILOSOFOS -------------------\n";
    for (int i = 0; i < tamanho; i++) {
        if (!vetor[i].ativo) continue; // Pula os removidos logicamente
        cout << "ID: " << vetor[i].identificador 
             << " | Nome: " << vetor[i].nome 
             << " | Ano: " << (vetor[i].anoNascimento < 0 ? to_string(-vetor[i].anoNascimento) + " A.C." : to_string(vetor[i].anoNascimento) + " D.C.")
             << "\nIdeias: " << vetor[i].principaisIdeias 
             << "\nObra: " << vetor[i].livroMaisConhecido << "\n";
        cout << "---------------------------------------------------------\n";
    }
}

void imprimirAntesDeCristo(Filosofo* vetor, int tamanho) {
    cout << "\n--------------- FILOSOFOS ANTES DE CRISTO ---------------\n";
    for (int i = 0; i < tamanho; i++) {
        if (vetor[i].ativo && vetor[i].anoNascimento < 0) {
            cout << "ID: " << vetor[i].identificador << " | Nome: " << vetor[i].nome << " (" << -vetor[i].anoNascimento << " A.C.)\n";
        }
    }
    cout << "---------------------------------------------------------\n";
}