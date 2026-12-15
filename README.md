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

Os arquivos `grafo.hpp` e `grafo.cpp` implementam a estrutura do grafo, utilizando matriz e lista de adjacência, além da leitura de arquivos e construção do complemento.

### Como testar separadamente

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

O arquivo `src/verificadores.cpp` implementa as funções `eh_independente`, `eh_cobertura` e `eh_clique`, utilizadas para verificar a validade dos conjuntos de vértices.

### Como testar separadamente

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

## 6. Resolvedor de Conjunto Independente Máximo

O arquivo `src/conjunto_independente.cpp` implementa os algoritmos de força bruta e backtracking com poda para encontrar um conjunto independente máximo.

## 7. Reduções

O arquivo `src/reducoes.cpp` implementa as transformações da Cobertura de Vértices Mínima e da Clique Máxima para o problema de Conjunto Independente Máximo.

## 8. Execução do programa

O arquivo `src/main.cpp` coordena a execução do programa, recebendo o arquivo de entrada e o problema desejado. O arquivo `src/output.cpp` organiza a apresentação dos resultados no formato de tabela exigido.

O programa recebe o caminho do arquivo e o identificador do problema:

```text
programa <arquivo> <problema>
```

Os identificadores são `ci`, `cv` e `clique`.

### Compilação

**Windows:**

```powershell
New-Item -ItemType Directory -Force build
g++ -std=c++11 -O2 src/grafo.cpp src/verificadores.cpp src/conjunto_independente.cpp src/reducoes.cpp src/output.cpp src/main.cpp -o build/programa.exe
```

**Linux:**

```bash
mkdir -p build
g++ -std=c++11 -O2 src/grafo.cpp src/verificadores.cpp src/conjunto_independente.cpp src/reducoes.cpp src/output.cpp src/main.cpp -o build/programa
```

### Exemplo de execução

**Windows:**

```powershell
.\build\programa.exe instancias/predio_exemplo.txt ci
```

**Linux:**

```bash
./build/programa instancias/predio_exemplo.txt ci
```

A saída apresenta o tamanho da solução, os vértices selecionados, sua validade, o número de nós explorados e o tempo de execução de cada método.