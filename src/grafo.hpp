#ifndef GRAFO_HPP
#define GRAFO_HPP

#include <string>
#include <vector>

class Grafo {
public:
    int n, m;

    std::vector<std::vector<bool>> matriz;
    std::vector<std::vector<int>> lista;

    Grafo(int n);

    void adicionar_aresta(int u, int v);
    bool tem_aresta(int u, int v) const;
};

Grafo ler_grafo(const std::string& caminho);

Grafo complemento(const Grafo& G);

bool eh_independente(const Grafo& G, const std::vector<int>& S);

bool eh_cobertura(const Grafo& G, const std::vector<int>& C);

bool eh_clique(const Grafo& G, const std::vector<int>& K);

std::vector<int> forca_bruta(
    const Grafo& G,
    unsigned long long& nos_explorados,
    bool& excedido
);

typedef std::vector<int> (*ResolvedorCI)(
std::vector<int> backtracking(
    const Grafo& G,
    unsigned long long& nos_explorados,
    bool& excedido
);

std::vector<int> cobertura_minima(
    const Grafo& G,
    ResolvedorCI resolver_ci,
    unsigned long long& nos_explorados,
    bool& excedido
);

std::vector<int> clique_maxima(
    const Grafo& G,
    ResolvedorCI resolver_ci,
    unsigned long long& nos_explorados,
    bool& excedido
);

struct Resultado {
    std::vector<int> vertices;
    bool valido;
    unsigned long long nos_explorados;
    double tempo_ms;
    bool excedido;
    bool disponivel;
};

void imprimir_resultados(
    const Resultado& forca_bruta,
    const Resultado& backtracking
);

#endif