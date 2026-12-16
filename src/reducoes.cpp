
#include "grafo.hpp"

#include <chrono>
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

using namespace std;

static Resultado novo_resultado() {
    Resultado R;
    R.disponivel = true;
    R.excedido = false;
    R.valido = false;
    R.nos_explorados = 0;
    R.tempo_ms = 0;
    return R;
}

static vector<int> resolver_ci(const Grafo& H, bool usar_backtracking, Resultado& R) {
    if (usar_backtracking) {
        return backtracking(H, R.nos_explorados, R.excedido);
    }

    return forca_bruta(H, R.nos_explorados, R.excedido);
}

static double ms_desde(chrono::steady_clock::time_point inicio) {
    auto fim = chrono::steady_clock::now();
    return chrono::duration<double, milli>(fim - inicio).count();
}


Resultado conjunto_independente_maximo(const Grafo& G, bool usar_backtracking) {
    Resultado R = novo_resultado();
    auto inicio = chrono::steady_clock::now();

    R.vertices = resolver_ci(G, usar_backtracking, R);

    R.tempo_ms = ms_desde(inicio);
    R.valido = !R.excedido && eh_independente(G, R.vertices);
    return R;
}


Resultado cobertura_minima(const Grafo& G, bool usar_backtracking) {
    Resultado R = novo_resultado();
    auto inicio = chrono::steady_clock::now();

    vector<int> S = resolver_ci(G, usar_backtracking, R);

    if (!R.excedido) {
        vector<bool> em_S(G.n, false);

        for (int v : S) {
            em_S[v] = true;
        }

        for (int v = 0; v < G.n; v++) {
            if (!em_S[v]) {
                R.vertices.push_back(v);
            }
        }
    }

    R.tempo_ms = ms_desde(inicio);
    R.valido = !R.excedido && eh_cobertura(G, R.vertices);
    return R;
}


Resultado clique_maxima(const Grafo& G, bool usar_backtracking) {
    Resultado R = novo_resultado();
    auto inicio = chrono::steady_clock::now();

    Grafo H = complemento(G);
    vector<int> K = resolver_ci(H, usar_backtracking, R);

    if (!R.excedido) {
        R.vertices = K;
    }

    R.tempo_ms = ms_desde(inicio);
    R.valido = !R.excedido && eh_clique(G, R.vertices);  
    return R;
}

