#include <iostream>
#include <fstream> 
#include <sstream>
#include <string>

using namespace std;

int main(){
    //  Abrir arquivo para leitura (ifstream)
    ifstream arquivoOrigem("filosofos.csv");
    if (!arquivoOrigem.is_open()) {
        cerr << "Erro ao abrir o arquivo de origem!" << endl;
        return 1;
    }

    // Abrir arquivo para escrita (ofstream)
    ofstream arquivoDestino("filosofos.csv");
    if (!arquivoDestino.is_open()) {
        cerr << "Erro ao abrir o arquivo de destino!" << endl;
        arquivoOrigem.close();
        return 1;
    }

    string linha;
    
    // Ler linha por linha
    while (getline(arquivoOrigem, linha)) {
        stringstream ss(linha);
        string celula;
        string linhaModificada = "";

        // Ler cada célula separada por vírgula
        while (getline(ss, celula, ',')) {
            // Processamento do dado (Exemplo: apenas copiando a célula)
            linhaModificada += celula + ",";
        }

        // Remover a última vírgula adicionada no loop
        if (!linhaModificada.empty()) {
            linhaModificada.pop_back();
        }

        // Escrever no novo arquivo CSV
        arquivoDestino << linhaModificada << endl;
    }

    

    // Fechar os arquivos
    arquivoOrigem.close();
    arquivoDestino.close();

    return 0;
}