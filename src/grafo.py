# Representação de grafos por matriz e lista de adjacência

class Grafo:
    """Representa um grafo simples, não direcionado e sem laços."""

    def __init__(self, n):
        if n < 0:
            raise ValueError("O número de vértices não pode ser negativo.")

        self.n = n
        self.m = 0

        # matriz[u][v] indica se existe aresta entre u e v
        self.matriz = [[False] * n for _ in range(n)]

        # lista[u] contém os vizinhos do vértice u
        self.lista = [[] for _ in range(n)]

    def adicionar_aresta(self, u, v):
        """Adiciona uma aresta não direcionada entre u e v."""

        if not (0 <= u < self.n and 0 <= v < self.n):
            raise ValueError(f"Vértice inválido: ({u}, {v}).")

        if u == v:
            raise ValueError("O grafo não pode possuir laços.")

        if self.matriz[u][v]:
            raise ValueError(f"Aresta repetida: ({u}, {v}).")

        # Atualiza as duas representações.
        self.matriz[u][v] = True
        self.matriz[v][u] = True

        self.lista[u].append(v)
        self.lista[v].append(u)

        self.m += 1

    def tem_aresta(self, u, v):
        """Verifica se existe uma aresta entre u e v."""
        return self.matriz[u][v]


def ler_grafo(caminho):
    """
    Lê um grafo de um arquivo texto.

    Formato:
        n m
        u v
        u v
        ...

    Linhas iniciadas por # e linhas vazias são ignoradas.
    """

    with open(caminho, "r", encoding="utf-8") as arquivo:
        linhas = [
            (numero, linha.strip())
            for numero, linha in enumerate(arquivo, start=1)
            if linha.strip() and not linha.strip().startswith("#")
        ]

    if not linhas:
        raise ValueError("Arquivo vazio ou sem dados.")

    # Lê o número de vértices e de arestas.
    try:
        dados = linhas[0][1].split()

        if len(dados) != 2:
            raise ValueError

        n, m = map(int, dados)

        if n < 0 or m < 0:
            raise ValueError

    except ValueError:
        raise ValueError("A primeira linha válida deve conter n e m.")

    if len(linhas) - 1 != m:
        raise ValueError(
            f"Esperadas {m} arestas, mas foram encontradas "
            f"{len(linhas) - 1}."
        )

    G = Grafo(n)

    # Lê e adiciona as arestas.
    for numero, linha in linhas[1:]:
        try:
            dados = linha.split()

            if len(dados) != 2:
                raise ValueError

            u, v = map(int, dados)
            G.adicionar_aresta(u, v)

        except ValueError as erro:
            raise ValueError(
                f"Erro na linha {numero}: {erro}"
            ) from erro

    return G


def complemento(G):
    """
    Constrói e retorna o grafo complemento de G.
    """

    H = Grafo(G.n)

    for u in range(G.n):
        for v in range(u + 1, G.n):

            if not G.matriz[u][v]:
                H.adicionar_aresta(u, v)

    return H
