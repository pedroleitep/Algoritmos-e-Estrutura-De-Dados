import java.io.*;
import java.util.*;

public class N01J {

    public static void main(String[] args) {

        Scanner input = new Scanner(System.in);

        System.out.print("Digite o nome do arquivo do grafo: ");
        String nomeArquivo = input.nextLine();

        System.out.print("Digite o vértice que deseja consultar: ");
        int v = input.nextInt();

        try {

            BufferedReader br = new BufferedReader(new FileReader(nomeArquivo));

            String linha = br.readLine();
            String[] primeiraLinha = linha.trim().split("\\s+");

            int n = Integer.parseInt(primeiraLinha[0]);
            int m = Integer.parseInt(primeiraLinha[1]);

            // Listas de adjacência
            ArrayList<Integer>[] adj = new ArrayList[n + 1];
            ArrayList<Integer>[] pred = new ArrayList[n + 1];

            // Graus
            int[] grauEntrada = new int[n + 1];
            int[] grauSaida = new int[n + 1];

            for (int i = 1; i <= n; i++) {
                adj[i] = new ArrayList<>();
                pred[i] = new ArrayList<>();
            }

            // Leitura das arestas
            while ((linha = br.readLine()) != null) {

                linha = linha.trim();
                if (linha.isEmpty()) continue;

                String[] partes = linha.split("\\s+");

                int origem = Integer.parseInt(partes[0]);
                int destino = Integer.parseInt(partes[1]);

                adj[origem].add(destino);
                pred[destino].add(origem);

                grauSaida[origem]++;
                grauEntrada[destino]++;
            }

            br.close();

            // Resultados
            System.out.println("\nVértice: " + v);

            System.out.println("Grau de saída: " + grauSaida[v]);
            System.out.println("Grau de entrada: " + grauEntrada[v]);

            System.out.print("Sucessores: ");
            for (int s : adj[v]) {
                System.out.print(s + " ");
            }

            System.out.print("\nPredecessores: ");
            for (int p : pred[v]) {
                System.out.print(p + " ");
            }

            System.out.println();

        } catch (IOException e) {
            System.out.println("Erro ao ler o arquivo.");
        }

        input.close();
    }
}