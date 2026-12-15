
#include "grafo.hpp"

#include <chrono>
#include <vector>

using namespace std;

// Forca bruta para encontrar o conjunto independente maximo
vector<int> forca_bruta(
    const Grafo& G,
    unsigned long long& nos_explorados,
    bool& excedido
) {
    vector<int> melhor;
    vector<bool> bits(G.n, false);

    nos_explorados = 0;
    excedido = false;

    auto inicio = chrono::steady_clock::now();
    const auto limite = chrono::seconds(60);

    bool continuar = true;

    while (continuar) {
        if (chrono::steady_clock::now() - inicio >= limite) {
            excedido = true;
            break;
        }

        // Constroi o subconjunto representado pelos bits
        vector<int> S;

        for (int i = 0; i < G.n; i++) {
            if (bits[i]) {
                S.push_back(i);
            }
        }

        nos_explorados++;

        // Verifica se o subconjunto e independente
        if (S.size() > melhor.size() && eh_independente(G, S)) {
            melhor = S;
        }

        // Incrementa o contador binario
        int i = 0;

        while (i < G.n && bits[i]) {
            bits[i] = false;
            i++;
        }

        if (i == G.n) {
            continuar = false;
        } else {
            bits[i] = true;
        }
    }

    // Verifica novamente o tempo antes de retornar
    if (chrono::steady_clock::now() - inicio >= limite) {
        excedido = true;
    }

    return melhor;
}
