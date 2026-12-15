
#include "grafo.hpp"

#include <chrono>
#include <exception>
#include <iostream>
#include <string>

using namespace std;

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

    // Por enquanto, somente Conjunto Independente esta implementado
    if (problema != "ci") {
        cerr << "Este problema ainda nao foi implementado.\n";
        return 1;
    }

    try {
        Grafo G = ler_grafo(caminho);

        Resultado resultado_fb;
        resultado_fb.disponivel = true;
        resultado_fb.excedido = false;
        resultado_fb.nos_explorados = 0;

        // Executa a forca bruta e mede o tempo
        auto inicio = chrono::steady_clock::now();

        resultado_fb.vertices = forca_bruta(
            G,
            resultado_fb.nos_explorados,
            resultado_fb.excedido
        );

        auto fim = chrono::steady_clock::now();

        resultado_fb.tempo_ms =
            chrono::duration<double, milli>(fim - inicio).count();

        resultado_fb.valido =
            !resultado_fb.excedido &&
            eh_independente(G, resultado_fb.vertices);

        Resultado resultado_bt;
        resultado_bt.disponivel = true;
        resultado_bt.excedido = false;
        resultado_bt.nos_explorados = 0;

        // executa o backtracking e mede o tempo
        inicio = chrono::steady_clock::now();

        resultado_bt.vertices = backtracking(
            G,
            resultado_bt.nos_explorados,
            resultado_bt.excedido
        );

        fim = chrono::steady_clock::now();

        resultado_bt.tempo_ms =
            chrono::duration<double, milli>(fim - inicio).count();

        resultado_bt.valido =
            !resultado_bt.excedido &&
            eh_independente(G, resultado_bt.vertices);

        imprimir_resultados(resultado_fb, resultado_bt);
    }
    catch (const exception& e) {
        cerr << "Erro: " << e.what() << "\n";
        return 1;
    }

    return 0;
}
