#include <iostream>
#include <fstream>
#include <vector>
#include <stack>
#include <algorithm>
using namespace std;

const int MAXIMO = 50001;

vector<int> adj[MAXIMO];
int cor[MAXIMO];
int descoberta[MAXIMO];
int finalizacao[MAXIMO];
int tempo_global = 0;
int verticeEscolhido;

// Guarda as arestas de arvore no formato "u v"
vector<string> arestasArvore;

bool ehArestaArvore(int u, int v) {
    string aresta = to_string(u) + " " + to_string(v);
    for (int i = 0; i < (int)arestasArvore.size(); i++) {
        if (arestasArvore[i] == aresta) {
            return true;
        }
    }
    return false;
}

void dfs(int inicio) {
    // Pilha guarda: {vertice, indice do proximo vizinho a visitar}
    stack<pair<int, int>> pilha;
    pilha.push(make_pair(inicio, 0));

    while (!pilha.empty()) {
        int u   = pilha.top().first;
        int idx = pilha.top().second;

        // Primeira vez que visitamos u
        if (cor[u] == 0) {
            cor[u] = 1; // cinza = em visita
            descoberta[u] = ++tempo_global;
        }

        // Ainda tem vizinhos para explorar
        if (idx < (int)adj[u].size()) {
            int v = adj[u][idx];
            pilha.top().second++; // avanca o indice

            if (cor[v] == 0) {
                // v ainda nao foi visitado: aresta de arvore
                arestasArvore.push_back(to_string(u) + " " + to_string(v));
                pilha.push(make_pair(v, 0));
            }

        } else {
            // Todos os vizinhos ja foram explorados: finaliza u
            pilha.pop();
            cor[u] = 2; // preto = finalizado
            finalizacao[u] = ++tempo_global;
        }
    }
}

void classificarArestas() {
    cout << "\nClassificacao das arestas que saem do vertice " << verticeEscolhido << ":\n";

    for (int i = 0; i < (int)adj[verticeEscolhido].size(); i++) {
        int v = adj[verticeEscolhido][i];
        int u = verticeEscolhido;

        cout << u << " -> " << v << " : ";

        if (descoberta[u] < descoberta[v] && finalizacao[v] < finalizacao[u]) {
            // v foi descoberto depois e finalizado antes: descendente
            if (ehArestaArvore(u, v)) {
                cout << "Arvore\n";
            } else {
                cout << "Avanco\n";
            }
        } else if (descoberta[v] < descoberta[u] && finalizacao[u] < finalizacao[v]) {
            // v foi descoberto antes e finalizado depois: ancestral
            cout << "Retorno\n";
        } else {
            // Nenhum e ancestral do outro
            cout << "Cruzamento\n";
        }
    }
}

int main() {
    string nomeArquivo;
    cout << "Digite o nome do arquivo: ";
    cin >> nomeArquivo;

    cout << "Digite o vertice para classificar as arestas: ";
    cin >> verticeEscolhido;

    ifstream arquivo(nomeArquivo);
    if (!arquivo.is_open()) {
        // Tenta no diretório pai
        string caminhoAjustado = "../" + nomeArquivo;
        arquivo.open(caminhoAjustado);
    }
    
    if (!arquivo.is_open()) {
        cout << "Erro ao abrir o arquivo.\n";
        return 1;
    }

    int n, m;
    arquivo >> n >> m;

    for (int i = 0; i < m; i++) {
        int u, v;
        arquivo >> u >> v;
        adj[u].push_back(v);
    }

    arquivo.close();

    // Ordena os vizinhos de cada vertice (ordem lexicografica)
    for (int i = 1; i <= n; i++) {
        sort(adj[i].begin(), adj[i].end());
    }

    // Executa DFS a partir de cada vertice ainda nao visitado
    for (int i = 1; i <= n; i++) {
        if (cor[i] == 0) {
            dfs(i);
        }
    }

    cout << "\nArestas de arvore:\n";
    for (int i = 0; i < (int)arestasArvore.size(); i++) {
        cout << arestasArvore[i] << "\n";
    }

    classificarArestas();

    return 0;
}
