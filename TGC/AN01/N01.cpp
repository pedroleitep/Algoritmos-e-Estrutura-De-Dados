#include <iostream>
#include <fstream>
#include <vector>
#include <unordered_set>
#include <string>
#include <algorithm>

using namespace std;

// Usamos lista de adjacência para representar o grafo direcionado.
// Para cada vértice armazenamos:
//   - successors: conjunto de vértices para os quais ele aponta (arestas de saída)
//   - predecessors: conjunto de vértices que apontam para ele (arestas de entrada)
// Isso permite obter grau de entrada/saída e vizinhança em O(1) ou O(grau).
// É eficiente para grafos esparsos com centenas de milhares de vértices e milhões de arestas.

int main() {
    string filename;
    int vertice;

    cout << "Nome do arquivo: ";
    cin >> filename;
    cout << "Numero do vertice: ";
    cin >> vertice;

    ifstream file;
    file.open(filename);

    if (!file.is_open()) {
        string fallbackPath = "../" + filename;
        file.clear();
        file.open(fallbackPath);
    }

    if (!file.is_open()) {
        cerr << "Erro ao abrir o arquivo: " << filename << endl;
        return 1;
    }

    int n, m;
    file >> n >> m;

    if (vertice < 1 || vertice > n) {
        cerr << "Vertice invalido. O grafo possui vertices de 1 a " << n << "." << endl;
        return 1;
    }

    // Lista de adjacência usando vetores de unordered_set para evitar duplicatas
    // e permitir busca O(1) (útil se for necessário verificar existência de aresta)
    vector<unordered_set<int>> successors(n + 1);
    vector<unordered_set<int>> predecessors(n + 1);

    for (int i = 0; i < m; i++) {
        int u, v;
        file >> u >> v;
        successors[u].insert(v);
        predecessors[v].insert(u);
    }

    file.close();

    // Graus
    int grau_saida  = successors[vertice].size();
    int grau_entrada = predecessors[vertice].size();

    cout << "\n=== Informacoes do Vertice " << vertice << " ===" << endl;
    cout << "Grau de saida:  " << grau_saida  << endl;
    cout << "Grau de entrada: " << grau_entrada << endl;

    // Sucessores (ordenados para facilitar leitura)
    vector<int> sucs(successors[vertice].begin(), successors[vertice].end());
    sort(sucs.begin(), sucs.end());
    cout << "Conjunto de sucessores (" << sucs.size() << "): { ";
    for (int v : sucs) cout << v << " ";
    cout << "}" << endl;

    // Predecessores (ordenados)
    vector<int> preds(predecessors[vertice].begin(), predecessors[vertice].end());
    sort(preds.begin(), preds.end());
    cout << "Conjunto de predecessores (" << preds.size() << "): { ";
    for (int v : preds) cout << v << " ";
    cout << "}" << endl;

    return 0;
}