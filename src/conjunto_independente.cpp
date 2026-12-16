
#include "grafo.hpp"

#include <algorithm>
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


static const Grafo* grafo_bt;
static vector<bool> disponivel;
static int qtd_disponiveis;
static vector<int> solucao_parcial;
static vector<int> melhor_solucao;
static unsigned long long nos;
static bool tempo_excedido;
static chrono::steady_clock::time_point inicio_bt;

// conta os vizinhos de v que ainda estao disponives
static int grau_disponivel(int v) {
    int grau = 0;

    for (int u : grafo_bt->lista[v]) {
        if (disponivel[u]) {
            grau++;
        }
    }

    return grau;
}

// procura um vertice disponivel com grau 0 ou 1
static int buscar_vertice_grau_0_e_1() {
    for (int u = 0; u < grafo_bt->n; u++) {
        if (disponivel[u] && grau_disponivel(u) <= 1) {
            return u;
        }
    }

    return -1;
}

// escolhe o vertice disponivel com mais vizinhos disponiveis
static int buscar_vertice_maior_grau() {
    int v = -1;
    int maior_grau = -1;

    for (int u = 0; u < grafo_bt->n; u++) {
        if (disponivel[u]) {
            int grau = grau_disponivel(u);

            if (grau > maior_grau) {
                maior_grau = grau;
                v = u;
            }
        }
    }

    return v;
}

// vertices com grau 0 ou 1 entram direto na solucao e o vizinho do vertice de grau 1 fica indisponivel
static vector<int> incluir_vertices_grau_0_e_1() {
    vector<int> bloqueados_grau_0_e_1;
    int u = buscar_vertice_grau_0_e_1();

    while (u != -1) {
        disponivel[u] = false;
        bloqueados_grau_0_e_1.push_back(u);
        solucao_parcial.push_back(u);

        for (int w : grafo_bt->lista[u]) {
            if (disponivel[w]) {
                disponivel[w] = false;
                bloqueados_grau_0_e_1.push_back(w);
            }
        }

        u = buscar_vertice_grau_0_e_1();
    }

    qtd_disponiveis -= (int)bloqueados_grau_0_e_1.size();

    return bloqueados_grau_0_e_1;
}

// devolve a solucao parcial e os vertices bloqueados ao estado anterior a inclusao dos vertices de grau 0 e 1
static void desfazer_grau_0_e_1(int tamanho_antes, const vector<int>& bloqueados_grau_0_e_1) {
    solucao_parcial.resize(tamanho_antes);

    for (int u : bloqueados_grau_0_e_1) {
        disponivel[u] = true;
    }

    qtd_disponiveis += (int)bloqueados_grau_0_e_1.size();
}

static void backtrack() {
    if (tempo_excedido) {
        return;
    }

    nos++;

    if (chrono::steady_clock::now() - inicio_bt >= chrono::seconds(60)) {
        tempo_excedido = true;
        return;
    }

    int tamanho_antes = (int)solucao_parcial.size();
    vector<int> bloqueados_grau_0_e_1 = incluir_vertices_grau_0_e_1();

    // poda: mesmo usando todos os disponiveis, o ramo nao supera a melhor solucao
    if ((int)solucao_parcial.size() + qtd_disponiveis <= (int)melhor_solucao.size()) {
        desfazer_grau_0_e_1(tamanho_antes, bloqueados_grau_0_e_1);
        return;
    }

    // caso base: todos os vertices deste ramo ja foram decididos
    if (qtd_disponiveis == 0) {
        if (solucao_parcial.size() > melhor_solucao.size()) {
            melhor_solucao = solucao_parcial;
        }

        desfazer_grau_0_e_1(tamanho_antes, bloqueados_grau_0_e_1);
        return;
    }

    int v = buscar_vertice_maior_grau();

    // ramo 1: v entra na solucao, entao v e seus vizinhso ficam indisponiveis
    vector<int> bloqueados;
    bloqueados.push_back(v);

    for (int u : grafo_bt->lista[v]) {
        if (disponivel[u]) {
            bloqueados.push_back(u);
        }
    }

    for (int u : bloqueados) {
        disponivel[u] = false;
    }

    qtd_disponiveis -= (int)bloqueados.size();
    solucao_parcial.push_back(v);

    backtrack();

    solucao_parcial.pop_back();

    for (int u : bloqueados) {
        disponivel[u] = true;
    }

    qtd_disponiveis += (int)bloqueados.size();

    // ramo 2: v nao entra na solucao, entao somente v fica indisponivel
    disponivel[v] = false;
    qtd_disponiveis--;

    backtrack();

    disponivel[v] = true;
    qtd_disponiveis++;

    desfazer_grau_0_e_1(tamanho_antes, bloqueados_grau_0_e_1);
}

// backtracking com poda para encontrar o conjunto independente maximo
vector<int> backtracking(
    const Grafo& G,
    unsigned long long& nos_explorados,
    bool& excedido
) {
    grafo_bt = &G;
    disponivel.assign(G.n, true);
    qtd_disponiveis = G.n;
    solucao_parcial.clear();
    melhor_solucao.clear();
    nos = 0;
    tempo_excedido = false;
    inicio_bt = chrono::steady_clock::now();

    backtrack();

    nos_explorados = nos;
    excedido = tempo_excedido;

    sort(melhor_solucao.begin(), melhor_solucao.end());

    return melhor_solucao;
}
