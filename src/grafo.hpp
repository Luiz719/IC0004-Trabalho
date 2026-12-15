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

#endif