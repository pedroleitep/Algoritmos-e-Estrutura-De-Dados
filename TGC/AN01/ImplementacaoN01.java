import java.io.*;
import java.util.Scanner;

class Node {
    int vertice;
    Node prox;

    Node(int v) {
        vertice = v;
        prox = null;
    }
}

public class ImplementacaoN01 {

    public static void main(String[] args) {

        Scanner sc = new Scanner(System.in);

        System.out.print("Digite o nome do arquivo: ");
        String arquivo = sc.nextLine();

        System.out.print("Digite o vértice que deseja analisar: ");
        int vConsulta = sc.nextInt();

        try {

            BufferedReader br = new BufferedReader(new FileReader(arquivo));

            String linha = br.readLine();
            String[] dados = linha.trim().split("\\s+");

            int n = Integer.parseInt(dados[0]);
            int m = Integer.parseInt(dados[1]);

            // Listas de adjacência
            Node[] sucessores = new Node[n + 1];
            Node[] predecessores = new Node[n + 1];

            // Graus
            int[] grauSaida = new int[n + 1];
            int[] grauEntrada = new int[n + 1];

            for (int i = 1; i <= n; i++) {
                sucessores[i] = null;
                predecessores[i] = null;
            }

            // Leitura das arestas
            while ((linha = br.readLine()) != null) {

                linha = linha.trim();
                if (linha.isEmpty()) continue;

                String[] partes = linha.split("\\s+");

                int origem = Integer.parseInt(partes[0]);
                int destino = Integer.parseInt(partes[1]);

                // adiciona sucessor
                Node novo = new Node(destino);
                novo.prox = sucessores[origem];
                sucessores[origem] = novo;

                // adiciona predecessor
                Node novoPred = new Node(origem);
                novoPred.prox = predecessores[destino];
                predecessores[destino] = novoPred;

                grauSaida[origem]++;
                grauEntrada[destino]++;
            }

            br.close();

            // Resultados
            System.out.println("\nVértice: " + vConsulta);

            System.out.println("Grau de saída: " + grauSaida[vConsulta]);
            System.out.println("Grau de entrada: " + grauEntrada[vConsulta]);

            System.out.print("Sucessores: ");
            Node atual = sucessores[vConsulta];
            while (atual != null) {
                System.out.print(atual.vertice + " ");
                atual = atual.prox;
            }

            System.out.print("\nPredecessores: ");
            atual = predecessores[vConsulta];
            while (atual != null) {
                System.out.print(atual.vertice + " ");
                atual = atual.prox;
            }

            System.out.println();

        } catch (IOException e) {
            System.out.println("Erro ao ler o arquivo.");
        }

        sc.close();
    }
}