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
│   └── ...
│
├── src/
│   ├── conjunto_independente.cpp
│   ├── grafo.cpp
│   ├── grafo.hpp
│   ├── main.cpp
│   ├── output.cpp
│   ├── reducoes.cpp
│   └── verificadores.cpp
│
├── .gitignore
└── README.md
```

## 3. Requisitos

- Compilador C++ com suporte ao C++11 ou superior (ex.: g++).
- Nenhuma biblioteca externa.

## 4. Representação do grafo

Os arquivos `grafo.hpp` e `grafo.cpp` implementam a classe `Grafo`, utilizando matriz e lista de adjacência.

Principais operações:

| Função | Descrição |
|---|---|
| `Grafo(n)` | Cria um grafo com `n` vértices. |
| `adicionar_aresta(u, v)` | Adiciona uma aresta. |
| `tem_aresta(u, v)` | Verifica a existência de uma aresta. |
| `ler_grafo(caminho)` | Lê um grafo de um arquivo. |
| `complemento(G)` | Constrói o complemento de um grafo. |

### Como testar

Para testar a leitura das instâncias, a construção dos complementos e a impressão da matriz e da lista de adjacência, compile e execute `grafo.cpp` na raiz do projeto.

**Windows:**

```powershell
New-Item -ItemType Directory -Force build
g++ -DTESTE_GRAFO -O2 src/grafo.cpp -o build/testar_grafo.exe
.\build\testar_grafo.exe
```

**Linux:**

```bash
mkdir -p build
g++ -DTESTE_GRAFO -O2 src/grafo.cpp -o build/testar_grafo
./build/testar_grafo
```

## 5. Verificadores

O arquivo `src/verificadores.cpp` implementa três funções para verificar se um conjunto de vértices satisfaz as propriedades dos problemas:

| Função | Verificação |
|---|---|
| `eh_independente(G, S)` | Nenhum par de vértices de S possui aresta entre si. |
| `eh_cobertura(G, C)` | Toda aresta de G possui pelo menos uma extremidade em C. |
| `eh_clique(G, K)` | Todos os pares de vértices de K possuem aresta entre si. |

As funções retornam `true` quando o conjunto é válido e `false` caso contrário.

### Como testar

Para testar o funcionamento dos três verificadores, compile e execute `verificadores.cpp` na raiz do projeto.

**Windows:**

```powershell
New-Item -ItemType Directory -Force build
g++ -DTESTE_VERIFICADORES -O2 src/grafo.cpp src/verificadores.cpp -o build/testar_verificadores.exe
.\build\testar_verificadores.exe
```

**Linux:**

```bash
mkdir -p build
g++ -DTESTE_VERIFICADORES -O2 src/grafo.cpp src/verificadores.cpp -o build/testar_verificadores
./build/testar_verificadores
```