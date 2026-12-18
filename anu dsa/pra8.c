
#include <stdio.h>
#include <string.h>

#define MAX 10
#define INF 999999

int main()
{
    int graph[MAX][MAX];
    int distance[MAX], visited[MAX];
    int parent[MAX];
    int n, i, j, count;
    int source, destination;
    int min, u, v;
    int path[MAX], pathCount = 0;

    char city[MAX][50];
    char home[50], college[50];

    printf("Enter number of areas in the city: ");
    scanf("%d", &n);

    if (n < 1 || n > MAX)
    {
        printf("Invalid number of areas!\n");
        return 0;
    }

    // Enter area names
    for (i = 0; i < n; i++)
    {
        printf("Enter area %d name: ", i + 1);
        scanf("%49s", city[i]);
    }

    // Enter adjacency matrix
    printf("\nEnter distance matrix (0 = no direct road):\n");

    for (i = 0; i < n; i++)
    {
        for (j = 0; j < n; j++)
        {
            printf("Distance from %s to %s: ", city[i], city[j]);
            scanf("%d", &graph[i][j]);
        }
    }

    // Display adjacency matrix
    printf("\nCity Distance Matrix:\n");

    for (i = 0; i < n; i++)
    {
        for (j = 0; j < n; j++)
        {
            printf("%5d", graph[i][j]);
        }
        printf("\n");
    }

    // Enter home and college
    printf("\nEnter your home area: ");
    scanf("%49s", home);

    printf("Enter your college area: ");
    scanf("%49s", college);

    source = -1;
    destination = -1;

    for (i = 0; i < n; i++)
    {
        if (strcmp(city[i], home) == 0)
            source = i;

        if (strcmp(city[i], college) == 0)
            destination = i;
    }

    if (source == -1 || destination == -1)
    {
        printf("\nHome or college area not found!\n");
        return 0;
    }

    // Initialize Dijkstra's algorithm
    for (i = 0; i < n; i++)
    {
        distance[i] = INF;
        visited[i] = 0;
        parent[i] = -1;
    }

    distance[source] = 0;

    // Dijkstra's algorithm
    for (count = 0; count < n - 1; count++)
    {
        min = INF;
        u = -1;

        // Find the nearest unvisited area
        for (i = 0; i < n; i++)
        {
            if (!visited[i] && distance[i] < min)
            {
                min = distance[i];
                u = i;
            }
        }

        if (u == -1)
            break;

        visited[u] = 1;

        // Update distances of neighbouring areas
        for (v = 0; v < n; v++)
        {
            if (!visited[v] && graph[u][v] > 0 &&
                distance[u] + graph[u][v] < distance[v])
            {
                distance[v] = distance[u] + graph[u][v];
                parent[v] = u;
            }
        }
    }

    // Display shortest distance and path
    if (distance[destination] == INF)
    {
        printf("\nNo route available from home to college.\n");
    }
    else
    {
        printf("\nShortest distance from %s to %s = %d km\n",
               home, college, distance[destination]);

        // Trace path backwards
        v = destination;

        while (v != -1)
        {
            path[pathCount++] = v;
            v = parent[v];
        }

        printf("Shortest Path: ");

        for (i = pathCount - 1; i >= 0; i--)
        {
            printf("%s", city[path[i]]);

            if (i > 0)
                printf(" -> ");
        }

        printf("\n");
    }

    return 0;
}
