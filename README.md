# Trabalho Prático — Algoritmos e Grafos

**Disciplina:** IC0004 – Algoritmos e Grafos  
**Instituição:** Universidade Federal da Bahia (UFBA)  
**Semestre:** 2026.2  
**Tema:** Interferência na Rede Sem Fio do Campus  
**Alunos:** Luiz Gonzaga Santana dos Santos, Guilherme Castro Hora Fontes e Gustavo Jorge Novaes Silva

## 1. Descrição

Implementação de algoritmos para os problemas de Conjunto Independente Máximo, Cobertura de Vértices Mínima e Clique Máxima, considerando a interferência entre pontos de acesso de uma rede sem fio.

## 2. Estrutura do projeto

```text
ic0004-trabalho/
│
├── instancias/
│   ├── gabarito_publico.json
│   ├── g_n10_p01_1.txt
│   ├── g_n10_p03_1.txt
│   ├── ...
│   └── predio_exemplo.txt
│
├── src/
│   ├── conjunto_independente.py
│   ├── grafo.py
│   ├── main.py
│   ├── output.py
│   ├── reducoes.py
│   └── verificadores.py
│
├── testar_grafo.py
└── README.md
```

## 3. Requisitos

- Python 3.
- Nenhuma biblioteca externa.

## 4. Representação do grafo

O módulo `grafo.py` implementa a classe `Grafo`, utilizando matriz e lista de adjacência.

Principais operações:

| Função | Descrição |
|---|---|
| `Grafo(n)` | Cria um grafo com `n` vértices. |
| `adicionar_aresta(u, v)` | Adiciona uma aresta. |
| `tem_aresta(u, v)` | Verifica a existência de uma aresta. |
| `ler_grafo(caminho)` | Lê um grafo de um arquivo. |
| `complemento(G)` | Constrói o complemento de um grafo. |

### Como executar

Para testar a leitura das instâncias e a construção dos complementos:

```bash
python testar_grafo.py
```

## 5. Verificadores