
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


// Cria um grafo com n vertices
Grafo::Grafo(int n) {
    if (n < 0) {
        throw std::invalid_argument("Numero de vertices invalido.");
    }

    this->n = n;
    m = 0;

    matriz.assign(n, std::vector<bool>(n, false));
    lista.resize(n);
}


// Adiciona uma aresta nao direcionada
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


// Verifica se existe uma aresta entre u e v
bool Grafo::tem_aresta(int u, int v) const {
    if (u < 0 || u >= n || v < 0 || v >= n) {
        throw std::out_of_range("Vertice invalido.");
    }

    return matriz[u][v];
}


// Le um grafo de um arquivo.
Grafo ler_grafo(const std::string& caminho) {
    std::ifstream arquivo(caminho);

    if (!arquivo) {
        throw std::runtime_error("Nao foi possivel abrir: " + caminho);
    }

    std::string linha;
    int n = 0, m = 0;
    int numero_linha = 0;
    bool encontrou_cabecalho = false;

    // Le o cabecalho, ignorando comentarios e linhas vazias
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

    // Le as arestas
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


// Constroi o grafo complementar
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


// ============================================================
// TESTES DO MODULO GRAFO
// Compilar com -DTESTE_GRAFO para incluir este trecho.
// ============================================================

#ifdef TESTE_GRAFO

// Imprime a matriz de adjacencia
void imprimir_matriz(const Grafo& G) {
    std::cout << "\nMatriz de adjacencia:\n";

    for (int i = 0; i < G.n; i++) {
        for (int j = 0; j < G.n; j++) {
            std::cout << G.matriz[i][j] << " ";
        }

        std::cout << "\n";
    }
}


// Imprime a lista de adjacencia
void imprimir_lista(const Grafo& G) {
    std::cout << "\nLista de adjacencia:\n";

    for (int i = 0; i < G.n; i++) {
        std::cout << i << ": ";

        for (int v : G.lista[i]) {
            std::cout << v << " ";
        }

        std::cout << "\n";
    }
}


int main() {
    try {
        std::vector<std::string> arquivos;

        // Localiza todos os arquivos .txt da pasta instancias
#ifdef _WIN32
        WIN32_FIND_DATAA dados;
        HANDLE busca = FindFirstFileA("instancias\\*.txt", &dados);

        if (busca != INVALID_HANDLE_VALUE) {
            do {
                if (!(dados.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)) {
                    arquivos.push_back(dados.cFileName);
                }
            } while (FindNextFileA(busca, &dados));

            FindClose(busca);
        }
#else
        DIR* pasta = opendir("instancias");

        if (pasta != nullptr) {
            dirent* entrada;

            while ((entrada = readdir(pasta)) != nullptr) {
                std::string nome = entrada->d_name;

                if (nome.size() >= 4 &&
                    nome.substr(nome.size() - 4) == ".txt") {
                    arquivos.push_back(nome);
                }
            }

            closedir(pasta);
        }
#endif

        std::sort(arquivos.begin(), arquivos.end());
        
        // Testa casos-limite.
        
        // Grafo com um unico vertice.
        Grafo G1(1);
        Grafo H1 = complemento(G1);

        if (G1.m != 0 || H1.m != 0) {
            throw std::runtime_error("Falha no teste de um vertice.");
        }

        // Grafo sem arestas.
        Grafo G2(4);
        Grafo H2 = complemento(G2);

        if (G2.m != 0 || H2.m != 6) {
            throw std::runtime_error("Falha no teste de grafo sem arestas.");
        }

        // Grafo completo.
        Grafo G3(4);

        for (int u = 0; u < G3.n; u++) {
            for (int v = u + 1; v < G3.n; v++) {
                G3.adicionar_aresta(u, v);
            }
        }

        Grafo H3 = complemento(G3);

        if (G3.m != 6 || H3.m != 0) {
            throw std::runtime_error("Falha no teste de grafo completo.");
        }

        std::cout << "Casos-limite: OK\n";

        if (arquivos.empty()) {
            throw std::runtime_error("Nenhum arquivo .txt encontrado.");
        }

        // Testa a leitura e o complemento de todas as instancias
        for (const std::string& nome : arquivos) {
#ifdef _WIN32
            std::string caminho = "instancias\\" + nome;
#else
            std::string caminho = "instancias/" + nome;
#endif

            Grafo G = ler_grafo(caminho);
            Grafo H = complemento(G);

            int esperado = G.n * (G.n - 1) / 2 - G.m;

            if (H.m != esperado) {
                throw std::runtime_error("Falha no complemento: " + nome);
            }

            std::cout << nome
                      << " | Vertices: " << G.n
                      << " | Arestas: " << G.m
                      << " | Complemento: " << H.m
                      << " | OK\n";

            // Mostra as representacoes do predio de exemplo
            if (nome == "predio_exemplo.txt") {
                imprimir_matriz(G);
                imprimir_lista(G);
            }
        }

        std::cout << "\nTodos os testes passaram!\n";
    }
    catch (const std::exception& erro) {
        std::cerr << "Erro: " << erro.what() << "\n";
        return 1;
    }

    return 0;
}

#endif
