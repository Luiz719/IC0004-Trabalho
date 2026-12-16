
#include "grafo.hpp"

#include <exception>
#include <iostream>
#include <string>

using namespace std;

static Resultado resolver(const Grafo& G, const string& problema, bool usar_backtracking) {
    if (problema == "ci") {
        return conjunto_independente_maximo(G, usar_backtracking);
    }

    if (problema == "cv") {
        return cobertura_minima(G, usar_backtracking);
    }

    return clique_maxima(G, usar_backtracking);
}

int main(int argc, char* argv[]) {
    if (argc != 3) {
        cerr << "Uso: programa <arquivo> <problema>\n";
        cerr << "Problemas: ci, cv ou clique\n";
        return 1;
    }

    string caminho = argv[1];
    string problema = argv[2];

    if (problema != "ci" && problema != "cv" && problema != "clique") {
        cerr << "Problema invalido. Use: ci, cv ou clique.\n";
        return 1;
    }

    try {
        Grafo G = ler_grafo(caminho);

        Resultado resultado_fb = resolver(G, problema, false);
        Resultado resultado_bt = resolver(G, problema, true);

        imprimir_resultados(resultado_fb, resultado_bt);
    }
    catch (const exception& e) {
        cerr << "Erro: " << e.what() << "\n";
        return 1;
    }

    return 0;
}
