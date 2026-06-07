/*
 * Nama File    : network_sim.c
 * Deskripsi    : Simulasi Pengiriman Paket Data (Kompilasi Terminal Ubuntu)
 * Nama Pembuat : Syuraih Umar Khotthob
 * NIM          :(24060124130092)
 * Tanggal      : 4 Juni 2026
 */

#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include <time.h>
#include <stdbool.h>

#define MAX_NODES 250
#define INF 999999

int adj_matrix[MAX_NODES][MAX_NODES];

typedef struct {
    int source, dest, weight;
} Edge;

typedef struct {
    int V, E;
    Edge edges[MAX_NODES * MAX_NODES];
} NetworkGraph;

void initGraph(NetworkGraph* graph, int nodes) {
    graph->V = nodes;
    graph->E = 0;
    for (int i = 0; i < nodes; i++) {
        for (int j = 0; j < nodes; j++) {
            adj_matrix[i][j] = (i == j) ? 0 : INF;
        }
    }
}

void addLink(NetworkGraph* graph, int u, int v, int weight) {
    adj_matrix[u][v] = weight;
    graph->edges[graph->E++] = (Edge){u, v, weight};
}

void generateTopology(NetworkGraph* graph, int nodes) {
    // Backbone terhubung
    for (int i = 0; i < nodes - 1; i++) addLink(graph, i, i + 1, 10);
    
    // Cross-link
    addLink(graph, 0, 5, 45);   addLink(graph, 2, 8, 20);
    addLink(graph, 5, 15, 30);  addLink(graph, 10, 25, 40);
    addLink(graph, 20, 45, 15); addLink(graph, 40, 70, 50);
    addLink(graph, 60, 99, 35); addLink(graph, 15, 85, 60);
    
    // Jebakan Untuk Dijkstra
    addLink(graph, 0, 90, 50);
    addLink(graph, 0, 95, 20);
    addLink(graph, 90, 95, -40);
}

void runDijkstra(NetworkGraph* graph, int src, int target) {
    int dist[MAX_NODES];
    bool sptSet[MAX_NODES];
    for (int i = 0; i < graph->V; i++) { dist[i] = INF; sptSet[i] = false; }
    dist[src] = 0;

    for (int count = 0; count < graph->V - 1; count++) {
        int min = INF, u = -1;
        for (int v = 0; v < graph->V; v++)
            if (!sptSet[v] && dist[v] <= min) { min = dist[v]; u = v; }
        
        if (u == -1) break;
        sptSet[u] = true;

        for (int v = 0; v < graph->V; v++)
            if (!sptSet[v] && adj_matrix[u][v] != INF && dist[u] != INF 
                && dist[u] + adj_matrix[u][v] < dist[v])
                dist[v] = dist[u] + adj_matrix[u][v];
    }
    printf("    -> [HASIL] Total Jarak ke Node %d: %d ms\n", target, dist[target]);
}

void runBellmanFord(NetworkGraph* graph, int src, int target) {
    int dist[MAX_NODES];
    for (int i = 0; i < graph->V; i++) dist[i] = INF;
    dist[src] = 0;

    for (int i = 1; i <= graph->V - 1; i++) {
        for (int j = 0; j < graph->E; j++) {
            int u = graph->edges[j].source;
            int v = graph->edges[j].dest;
            int weight = graph->edges[j].weight;
            if (dist[u] != INF && dist[u] + weight < dist[v])
                dist[v] = dist[u] + weight;
        }
    }
    printf("    -> [HASIL] Total Jarak ke Node %d: %d ms\n", target, dist[target]);
}

void runFloydWarshall(NetworkGraph* graph, int src, int target) {
    int dist[MAX_NODES][MAX_NODES];
    for (int i = 0; i < graph->V; i++)
        for (int j = 0; j < graph->V; j++)
            dist[i][j] = adj_matrix[i][j];

    for (int k = 0; k < graph->V; k++) {
        for (int i = 0; i < graph->V; i++) {
            for (int j = 0; j < graph->V; j++) {
                if (dist[i][k] != INF && dist[k][j] != INF && dist[i][k] + dist[k][j] < dist[i][j])
                    dist[i][j] = dist[i][k] + dist[k][j];
            }
        }
    }
    printf("    -> [HASIL] Total Jarak ke Node %d: %d ms\n", target, dist[src][target]);
}

void runBFS(NetworkGraph* graph, int src, int target) {
    bool visited[MAX_NODES] = {false};
    int queue[MAX_NODES];
    int front = 0, rear = 0;
    
    visited[src] = true;
    queue[rear++] = src;
    
    while (front < rear) {
        int current = queue[front++];
        for (int i = 0; i < graph->V; i++) {
            if (adj_matrix[current][i] != INF && !visited[i]) {
                visited[i] = true;
                queue[rear++] = i;
            }
        }
    }
    printf("    -> [HASIL] Rute ditemukan (Pencarian Tanpa Bobot)\n");
}

void DFSUtil(int v, bool visited[], int V) {
    visited[v] = true;
    for (int i = 0; i < V; i++) {
        if (adj_matrix[v][i] != INF && !visited[i]) DFSUtil(i, visited, V);
    }
}
void runDFS(NetworkGraph* graph, int src, int target) {
    bool visited[MAX_NODES] = {false};
    DFSUtil(src, visited, graph->V);
    printf("    -> [HASIL] Rute ditemukan (Pencarian Tanpa Bobot)\n");
}

void measureExecution(void (*func)(NetworkGraph*, int, int), NetworkGraph* graph, int src, int target, const char* name) {
    clock_t start = clock();
    func(graph, src, target);
    clock_t end = clock();
    double cpu_time_used = ((double) (end - start)) / CLOCKS_PER_SEC * 1000.0;
    printf("[%s] Waktu CPU: %f ms\n\n", name, cpu_time_used);
}

int main() {
    NetworkGraph net;
    int nodes = 100;
    int target_node = 95; // Node akhir
    
    initGraph(&net, nodes);
    generateTopology(&net, nodes);
    
    printf("Mencari rute terpendek dari Node 0 ke Node %d\n\n", target_node);
    
    measureExecution(runDijkstra, &net, 0, target_node, "Dijkstra (Greedy)  ");
    measureExecution(runBellmanFord, &net, 0, target_node, "Bellman-Ford       ");
    measureExecution(runFloydWarshall, &net, 0, target_node, "Floyd-Warshall (DP)");
    measureExecution(runBFS, &net, 0, target_node, "BFS (Hop Count)    ");
    measureExecution(runDFS, &net, 0, target_node, "DFS (Hop Count)    ");
    
    return 0;
}