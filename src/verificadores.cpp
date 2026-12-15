
#include "grafo.hpp"

#include <vector>
#include <cassert>
#include <iostream>

// Verifica se os vertices existem e se nao ha repeticoes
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


// Verifica se nenhum par de vertices do conjunto possui aresta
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


// Verifica se toda aresta possui pelo menos uma extremidade no conjunto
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


// Verifica se todos os pares de vertices do conjunto sao adjacentes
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


#ifdef TESTE_VERIFICADORES

int main() {
    // Grafo em caminho: 0 -- 1 -- 2 -- 3
    Grafo G(4);
    G.adicionar_aresta(0, 1);
    G.adicionar_aresta(1, 2);
    G.adicionar_aresta(2, 3);

    // Conjunto independente
    assert(eh_independente(G, {0, 2}));
    assert(!eh_independente(G, {0, 1}));

    // Cobertura de vertices
    assert(eh_cobertura(G, {1, 2}));
    assert(!eh_cobertura(G, {0, 3}));

    // Clique
    assert(eh_clique(G, {1, 2}));
    assert(!eh_clique(G, {0, 2}));

    // Conjunto com vertice repetido ou invalido
    assert(!eh_independente(G, {0, 0}));
    assert(!eh_clique(G, {0, 5}));

    // Grafo com um unico vertice
    Grafo H(1);
    assert(eh_independente(H, {0}));
    assert(eh_cobertura(H, {}));
    assert(eh_clique(H, {0}));

    std::cout << "Todos os testes dos verificadores passaram!\n";

    return 0;
}

#endif
