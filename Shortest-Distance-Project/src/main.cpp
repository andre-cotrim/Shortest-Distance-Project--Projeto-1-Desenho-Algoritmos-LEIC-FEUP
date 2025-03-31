//
// Created by Manuel Pedro on 29/03/2025.
//

#include <iostream>
#include <stack>
#include "../data_structures/Graph.h"
#include "global.h"
#include "parse.h"
#include "terminal.h"
#include <cstring>
/**
 * @brief Exibe uma mensagem de erro sobre o uso incorreto do programa.
 *
 * Informa o usuário sobre os formatos corretos de entrada, tanto para o modo
 * batch quanto para o modo interativo (input mode).
 *
 * Time complexity: O(1)
 */
void erromensage() {
    std::cerr << "Uso incorreto. O formato correto é:\n";
    std::cerr << "./main batch <numero do tipo> <arquivo_vertices> <arquivo_arestas> <input-file> <output-file>\n";
    std::cerr << "Os ficheiros tem de esta na pasta graph_data\nTipos:\n 1-independent\n 2-restricted\n 3-environment-friendly\n";
    std::cerr << "Ou\n./main input para input mode\n";
}

/**
 * @brief Função principal que inicializa o programa.
 *
 * @param argc Número de argumentos da linha de comando.
 * @param argv Vetor de strings contendo os argumentos da linha de comando.
 * @return Retorna 0 se a execução for bem-sucedida, 1 se houver erro.
 *
 * Time complexity: O(1)
 */
int main(int argc, char* argv[]) {
    string vertexFiles, edgesFile, type, inputFile;
    bool correct = false;
    if (argc != 6 and argc != 2) {
        erromensage();
        return  1;
    }
    if (argc == 2 and strcmp(argv[1], "input") == 0) {
        vertexFiles = "../graph_data/testingLocations.csv";
        edgesFile = "../graph_data/testingDistances.csv";
        type = "input";
        inputFile = "...";
        correct = true;
    }
    else if (argc == 6 and strcmp(argv[1], "batch") == 0 ) {
        type = argv[2];
        if (type != "1" and type != "2" and type != "3"){
            cout<< "wrong routePlaning" << endl;
            return 1;
        }
        vertexFiles = "../graph_data/"+string(argv[3]);
        edgesFile = "../graph_data/"+string(argv[4]);
        inputFile = argv[5];
        correct = true;
    }
    if (!correct) {
        erromensage();
        return 1;
    }
    Graph<int> myGraph;
    if (!parse(&myGraph, vertexFiles, edgesFile)){cerr << "incapaz de ler os ficheiros de input" << endl; return 1;}
    terminal(&myGraph, type, inputFile);
    return 0;
}

