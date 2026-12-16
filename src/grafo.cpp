
#include "grafo.hpp"

#include <algorithm>
#include <fstream>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

#ifdef _WIN32
#include <windows.h>
#else
#include <dirent.h>
#endif

Grafo::Grafo(int n) {
    if (n < 0) {
        throw std::invalid_argument("Numero de vertices invalido.");
    }

    this->n = n;
    m = 0;

    matriz.assign(n, std::vector<bool>(n, false));
    lista.resize(n);
}

void Grafo::adicionar_aresta(int u, int v) {
    if (u < 0 || u >= n || v < 0 || v >= n) {
        throw std::invalid_argument("Vertice invalido.");
    }

    if (u == v) {
        throw std::invalid_argument("O grafo nao pode possuir lacos.");
    }

    if (matriz[u][v]) {
        throw std::invalid_argument("Aresta repetida.");
    }

    matriz[u][v] = matriz[v][u] = true;

    lista[u].push_back(v);
    lista[v].push_back(u);

    m++;
}

bool Grafo::tem_aresta(int u, int v) const {
    if (u < 0 || u >= n || v < 0 || v >= n) {
        throw std::out_of_range("Vertice invalido.");
    }

    return matriz[u][v];
}

Grafo ler_grafo(const std::string& caminho) {
    std::ifstream arquivo(caminho);

    if (!arquivo) {
        throw std::runtime_error("Nao foi possivel abrir: " + caminho);
    }

    std::string linha;
    int n = 0, m = 0;
    int numero_linha = 0;
    bool encontrou_cabecalho = false;

    while (std::getline(arquivo, linha)) {
        numero_linha++;

        std::istringstream entrada(linha);
        entrada >> std::ws;

        if (entrada.eof() || entrada.peek() == '#') {
            continue;
        }

        std::string extra;

        if (!(entrada >> n >> m) || (entrada >> extra) || n < 0 || m < 0) {
            throw std::runtime_error("Cabecalho invalido.");
        }

        encontrou_cabecalho = true;
        break;
    }

    if (!encontrou_cabecalho) {
        throw std::runtime_error("Arquivo vazio ou sem cabecalho valido.");
    }

    Grafo G(n);
    int arestas_lidas = 0;

    while (std::getline(arquivo, linha)) {
        numero_linha++;

        std::istringstream entrada(linha);
        entrada >> std::ws;

        if (entrada.eof() || entrada.peek() == '#') {
            continue;
        }

        int u, v;
        std::string extra;

        if (!(entrada >> u >> v) || (entrada >> extra)) {
            throw std::runtime_error(
                "Formato invalido na linha " + std::to_string(numero_linha)
            );
        }

        try {
            G.adicionar_aresta(u, v);
        }
        catch (const std::exception& erro) {
            throw std::runtime_error(
                "Linha " + std::to_string(numero_linha) + ": " + erro.what()
            );
        }

        arestas_lidas++;
    }

    if (arestas_lidas != m) {
        throw std::runtime_error(
            "Quantidade de arestas incorreta em " + caminho
        );
    }

    return G;
}

Grafo complemento(const Grafo& G) {
    Grafo H(G.n);

    for (int u = 0; u < G.n; u++) {
        for (int v = u + 1; v < G.n; v++) {
            if (!G.matriz[u][v]) {
                H.adicionar_aresta(u, v);
            }
        }
    }

    return H;
}
