
#include "grafo.hpp"

#include <iostream>
#include <string>
#include <iomanip>

using namespace std;

// Converte os vertices para o formato exigido na saida
static string formatar_vertices(const vector<int>& vertices) {
    if (vertices.empty()) {
        return "-";
    }

    string resultado;

    for (size_t i = 0; i < vertices.size(); i++) {
        if (i > 0) {
            resultado += ",";
        }

        resultado += to_string(vertices[i]);
    }

    return resultado;
}

// Imprime os dados de um metodo
static void imprimir_coluna(const Resultado& R, const string& campo) {
    if (!R.disponivel) {
        cout << "-";
        return;
    }

    if (campo == "tamanho") {
        cout << (R.excedido ? "-" : to_string(R.vertices.size()));
    }
    else if (campo == "vertices") {
        cout << (R.excedido ? "-" : formatar_vertices(R.vertices));
    }
    else if (campo == "valido") {
        if (R.excedido) cout << "-";
        else cout << (R.valido ? "sim" : "nao");
    }
    else if (campo == "nos_explorados") {
        if (R.excedido) cout << "-";
        else cout << R.nos_explorados;
    }
    else if (campo == "tempo_ms") {
        if (R.excedido) cout << "excedido";
        else cout << R.tempo_ms;
    }
}

void imprimir_resultados(
    const Resultado& forca_bruta,
    const Resultado& backtracking
) {
    cout << fixed << setprecision(3);

    const string campos[] = {
        "tamanho",
        "vertices",
        "valido",
        "nos_explorados",
        "tempo_ms"
    };

    cout << "campo forca-bruta backtracking\n";

    for (const string& campo : campos) {
        cout << campo << " ";

        imprimir_coluna(forca_bruta, campo);

        cout << " ";

        imprimir_coluna(backtracking, campo);

        cout << "\n";
    }
}
