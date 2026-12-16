
#include "grafo.hpp"

#include <algorithm>
#include <chrono>
#include <vector>

using namespace std;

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

        vector<int> S;

        for (int i = 0; i < G.n; i++) {
            if (bits[i]) {
                S.push_back(i);
            }
        }

        nos_explorados++;

        if (S.size() > melhor.size() && eh_independente(G, S)) {
            melhor = S;
        }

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

static int grau_disponivel(int v) {
    int grau = 0;

    for (int u : grafo_bt->lista[v]) {
        if (disponivel[u]) {
            grau++;
        }
    }

    return grau;
}

static int buscar_vertice_grau_0_e_1() {
    for (int u = 0; u < grafo_bt->n; u++) {
        if (disponivel[u] && grau_disponivel(u) <= 1) {
            return u;
        }
    }

    return -1;
}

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

    if ((int)solucao_parcial.size() + qtd_disponiveis <= (int)melhor_solucao.size()) {
        desfazer_grau_0_e_1(tamanho_antes, bloqueados_grau_0_e_1);
        return;
    }

    if (qtd_disponiveis == 0) {
        if (solucao_parcial.size() > melhor_solucao.size()) {
            melhor_solucao = solucao_parcial;
        }

        desfazer_grau_0_e_1(tamanho_antes, bloqueados_grau_0_e_1);
        return;
    }

    int v = buscar_vertice_maior_grau();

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

    disponivel[v] = false;
    qtd_disponiveis--;

    backtrack();

    disponivel[v] = true;
    qtd_disponiveis++;

    desfazer_grau_0_e_1(tamanho_antes, bloqueados_grau_0_e_1);
}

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
