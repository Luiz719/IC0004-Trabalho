
#include "grafo.hpp"

#include <vector>
#include <cassert>
#include <iostream>

bool conjunto_valido(const Grafo& G, const std::vector<int>& S) {
    std::vector<bool> selecionado(G.n, false);

    for (int v : S) {
        if (v < 0 || v >= G.n || selecionado[v]) {
            return false;
        }

        selecionado[v] = true;
    }

    return true;
}

bool eh_independente(const Grafo& G, const std::vector<int>& S) {
    if (!conjunto_valido(G, S)) {
        return false;
    }

    for (int i = 0; i < (int)S.size(); i++) {
        for (int j = i + 1; j < (int)S.size(); j++) {
            if (G.tem_aresta(S[i], S[j])) {
                return false;
            }
        }
    }

    return true;
}

bool eh_cobertura(const Grafo& G, const std::vector<int>& C) {
    if (!conjunto_valido(G, C)) {
        return false;
    }

    std::vector<bool> selecionado(G.n, false);

    for (int v : C) {
        selecionado[v] = true;
    }

    for (int u = 0; u < G.n; u++) {
        for (int v = u + 1; v < G.n; v++) {
            if (G.tem_aresta(u, v) &&
                !selecionado[u] && !selecionado[v]) {
                return false;
            }
        }
    }

    return true;
}

bool eh_clique(const Grafo& G, const std::vector<int>& K) {
    if (!conjunto_valido(G, K)) {
        return false;
    }

    for (int i = 0; i < (int)K.size(); i++) {
        for (int j = i + 1; j < (int)K.size(); j++) {
            if (!G.tem_aresta(K[i], K[j])) {
                return false;
            }
        }
    }

    return true;
}
