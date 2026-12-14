
from pathlib import Path

from src.grafo import ler_grafo, complemento


# Localiza a pasta de instâncias.
pasta = Path("instancias")

# Percorre todos os arquivos de instância.
for arquivo in sorted(pasta.glob("*.txt")):
    G = ler_grafo(arquivo)
    H = complemento(G)

    # Verifica a quantidade de arestas do complemento.
    esperado = G.n * (G.n - 1) // 2 - G.m

    assert H.n == G.n
    assert H.m == esperado

    print(
        f"{arquivo.name:25} "
        f"Vértices: {G.n:3} | "
        f"Arestas: {G.m:5} | "
        f"Arestas no complemento: {H.m:5} | OK"
    )

print("\nTodas as instâncias foram testadas com sucesso!")
