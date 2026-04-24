import java.io.*;
import java.util.*;

public class Main {

    static List<Integer>[] adj;
    static int[] cor;
    static int[] descoberta;
    static int[] finalizacao;
    static int tempo = 0;

    static Set<String> arestasArvore = new HashSet<>();
    static int verticeEscolhido;

    public static void main(String[] args) throws IOException {
        Scanner sc = new Scanner(System.in);

        System.out.print("Digite o nome do arquivo: ");
        String nomeArquivo = sc.next();

        System.out.print("Digite o vertice para classificar as arestas: ");
        verticeEscolhido = sc.nextInt();

        BufferedReader br = new BufferedReader(new FileReader(nomeArquivo));

        String[] primeiraLinha = br.readLine().trim().split("\\s+");
        int n = Integer.parseInt(primeiraLinha[0]);
        int m = Integer.parseInt(primeiraLinha[1]);

        adj = new ArrayList[n + 1];
        for (int i = 1; i <= n; i++) {
            adj[i] = new ArrayList<>();
        }

        for (int i = 0; i < m; i++) {
            String[] linha = br.readLine().trim().split("\\s+");
            int u = Integer.parseInt(linha[0]);
            int v = Integer.parseInt(linha[1]);
            adj[u].add(v);
        }

        br.close();

        for (int i = 1; i <= n; i++) {
            Collections.sort(adj[i]);
        }

        cor = new int[n + 1];
        descoberta = new int[n + 1];
        finalizacao = new int[n + 1];

        for (int i = 1; i <= n; i++) {
            if (cor[i] == 0) {
                dfsIterativo(i);
            }
        }

        System.out.println("\nArestas de árvore:");
        for (String s : arestasArvore) {
            System.out.println(s);
        }

        System.out.println("\nClassificação das arestas que saem do vértice " + verticeEscolhido + ":");
        classificarArestasSaida();

        sc.close();
    }

    static void dfsIterativo(int start) {
        Stack<int[]> stack = new Stack<>();
        stack.push(new int[]{start, 0});

        while (!stack.isEmpty()) {
            int[] topo = stack.peek();
            int u = topo[0];
            int idx = topo[1];

            if (cor[u] == 0) {
                cor[u] = 1;
                descoberta[u] = ++tempo;
            }

            if (idx < adj[u].size()) {
                int v = adj[u].get(idx);
                topo[1]++;

                if (cor[v] == 0) {
                    arestasArvore.add(u + " -> " + v);
                    stack.push(new int[]{v, 0});
                }

            } else {
                stack.pop();
                if (cor[u] != 2) {
                    cor[u] = 2;
                    finalizacao[u] = ++tempo;
                }
            }
        }
    }

    static void classificarArestasSaida() {
        for (int v : adj[verticeEscolhido]) {

            if (descoberta[verticeEscolhido] < descoberta[v] &&
                finalizacao[v] < finalizacao[verticeEscolhido]) {

                if (arestasArvore.contains(verticeEscolhido + " -> " + v)) {
                    System.out.println(verticeEscolhido + " -> " + v + " : Árvore");
                } else {
                    System.out.println(verticeEscolhido + " -> " + v + " : Avanço");
                }

            } else if (descoberta[v] < descoberta[verticeEscolhido] &&
                       finalizacao[verticeEscolhido] < finalizacao[v]) {

                System.out.println(verticeEscolhido + " -> " + v + " : Retorno");

            } else {
                System.out.println(verticeEscolhido + " -> " + v + " : Cruzamento");
            }
        }
    }
}