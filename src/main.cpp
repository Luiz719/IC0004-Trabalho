
#include "grafo.hpp"

#include <chrono>
#include <exception>
#include <iostream>
#include <string>

using namespace std;

static Resultado executar(
    const Grafo& G,
    const string& problema,
    ResolvedorCI resolver_ci
) {
    Resultado R;
    R.disponivel = (resolver_ci != nullptr);
    R.excedido = false;
    R.valido = false;
    R.nos_explorados = 0;
    R.tempo_ms = 0;

    if (!R.disponivel) {
        return R;
    }

    auto inicio = chrono::steady_clock::now();

    if (problema == "ci") {
        R.vertices = resolver_ci(G, R.nos_explorados, R.excedido);
    }
    else if (problema == "cv") {
        R.vertices = cobertura_minima(G, resolver_ci, R.nos_explorados, R.excedido);
    }
    else {
        R.vertices = clique_maxima(G, resolver_ci, R.nos_explorados, R.excedido);
    }

    auto fim = chrono::steady_clock::now();
    R.tempo_ms = chrono::duration<double, milli>(fim - inicio).count();

    if (!R.excedido) {
        if (problema == "ci")      R.valido = eh_independente(G, R.vertices);
        else if (problema == "cv") R.valido = eh_cobertura(G, R.vertices);
        else                       R.valido = eh_clique(G, R.vertices);
    }

    return R;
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

        Resultado resultado_fb = executar(G, problema, forca_bruta);

        // Quando o backtracking estiver pronto, declare-o em grafo.hpp com
        // a mesma assinatura de forca_bruta e troque nullptr por backtracking.
        Resultado resultado_bt = executar(G, problema, nullptr);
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
