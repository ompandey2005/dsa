// Pawan Bhagwan Patil | Roll No. 47 | Div A
// Shortest path from home to college (Dijkstra)
#include <stdio.h>
#define N 6
#define INF 9999

char *area[N] = {"CBS", "Panchavati", "KK Wagh College", "Dwarka", "CIDCO", "Nashik Road"};
int g[N][N];

void addRoad(int a, int b, int km) { g[a][b] = g[b][a] = km; }

void printPath(int parent[], int v) {
    if (parent[v] != -1) {
        printPath(parent, parent[v]);
        printf(" -> ");
    }
    printf("%s", area[v]);
}

int main() {
    // sample distances in km: change as per your map
    addRoad(0, 1, 2); addRoad(0, 3, 3); addRoad(0, 4, 6);
    addRoad(1, 2, 4); addRoad(2, 3, 5); addRoad(3, 5, 7);

    int dist[N], done[N] = {0}, parent[N], home, college = 2;

    for (int i = 0; i < N; i++) printf("%d. %s\n", i, area[i]);
    printf("Enter your home area number: ");
    if (scanf("%d", &home) != 1 || home < 0 || home >= N) {
        printf("Invalid area\n");
        return 1;
    }

    for (int i = 0; i < N; i++) { dist[i] = INF; parent[i] = -1; }
    dist[home] = 0;

    for (int count = 0; count < N; count++) {
        // pick the nearest unvisited area
        int u = -1;
        for (int i = 0; i < N; i++)
            if (!done[i] && (u == -1 || dist[i] < dist[u])) u = i;
        done[u] = 1;

        // update distances of its neighbours
        for (int v = 0; v < N; v++)
            if (g[u][v] && !done[v] && dist[u] + g[u][v] < dist[v]) {
                dist[v] = dist[u] + g[u][v];
                parent[v] = u;
            }
    }

    printf("Shortest distance: %d km\nPath: ", dist[college]);
    printPath(parent, college);
    printf("\n");
    return 0;
}