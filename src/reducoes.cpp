
#include "grafo.hpp"

#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>


std::vector<int> cobertura_minima(
    const Grafo& G,
    ResolvedorCI resolver_ci,
    unsigned long long& nos_explorados,
    bool& excedido
) {
    std::vector<int> S = resolver_ci(G, nos_explorados, excedido);

    if (excedido) {
        return std::vector<int>();
    }

    std::vector<bool> em_S(G.n, false);

    for (int v : S) {
        em_S[v] = true;
    }

    std::vector<int> C;

    for (int v = 0; v < G.n; v++) {
        if (!em_S[v]) {
            C.push_back(v);
        }
    }

    return C;
}


std::vector<int> clique_maxima(
    const Grafo& G,
    ResolvedorCI resolver_ci,
    unsigned long long& nos_explorados,
    bool& excedido
) {
    Grafo H = complemento(G);

    std::vector<int> K = resolver_ci(H, nos_explorados, excedido);

    if (excedido) {
        return std::vector<int>();
    }

    return K;
}

