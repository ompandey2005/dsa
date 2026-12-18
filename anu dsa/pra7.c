#include <stdio.h>
#include <string.h>

#define SIZE 10

// Store city names and connections
char city[SIZE][50];
int graph[SIZE][SIZE];
int total = 0;

// Visited array
int visited[SIZE];

// Function to add a city
void addCity()
{
    if (total == SIZE)
    {
        printf("\nCity list is full!\n");
        return;
    }

    printf("\nEnter City Name: ");
    scanf(" %49[^\n]", city[total]);

    total++;

    printf("\nCity added successfully!\n");
}

// Function to connect two cities
void addRoad()
{
    int a, b, i;

    if (total < 2)
    {
        printf("\nAdd at least two cities first!\n");
        return;
    }

    printf("\nAvailable Cities:\n");

    for (i = 0; i < total; i++)
    {
        printf("%d. %s\n", i, city[i]);
    }

    printf("\nEnter first city number: ");
    scanf("%d", &a);

    printf("Enter second city number: ");
    scanf("%d", &b);

    if (a < 0 || a >= total || b < 0 || b >= total || a == b)
    {
        printf("\nInvalid city numbers!\n");
        return;
    }

    graph[a][b] = 1;
    graph[b][a] = 1;

    printf("\nRoad added successfully!\n");
}

// Function to display city connections
void displayGraph()
{
    int i, j;

    if (total == 0)
    {
        printf("\nNo cities available!\n");
        return;
    }

    printf("\n----- CITY MAP -----\n");

    for (i = 0; i < total; i++)
    {
        printf("\n%s is connected to: ", city[i]);

        for (j = 0; j < total; j++)
        {
            if (graph[i][j] == 1)
            {
                printf("%s  ", city[j]);
            }
        }
    }

    printf("\n");
}

// DFS function
void DFS(int v)
{
    int i;

    visited[v] = 1;

    printf("%s ", city[v]);

    for (i = 0; i < total; i++)
    {
        if (graph[v][i] == 1 && visited[i] == 0)
        {
            DFS(i);
        }
    }
}

// BFS function
void BFS(int start)
{
    int queue[SIZE];
    int front = 0, rear = 0;
    int i, v;

    for (i = 0; i < total; i++)
    {
        visited[i] = 0;
    }

    queue[rear++] = start;
    visited[start] = 1;

    while (front < rear)
    {
        v = queue[front++];

        printf("%s ", city[v]);

        for (i = 0; i < total; i++)
        {
            if (graph[v][i] == 1 && visited[i] == 0)
            {
                queue[rear++] = i;
                visited[i] = 1;
            }
        }
    }
}

// Main function
int main()
{
    int choice, start, i;

    while (1)
    {
        printf("\n===== CITY MAP SYSTEM =====");
        printf("\n1. Add City");
        printf("\n2. Add Road");
        printf("\n3. Display City Map");
        printf("\n4. DFS Traversal");
        printf("\n5. BFS Traversal");
        printf("\n6. Exit");

        printf("\n\nEnter Your Choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
            case 1:
                addCity();
                break;

            case 2:
                addRoad();
                break;

            case 3:
                displayGraph();
                break;

            case 4:
                if (total == 0)
                {
                    printf("\nNo cities available!\n");
                    break;
                }

                printf("\nAvailable Cities:\n");

                for (i = 0; i < total; i++)
                {
                    printf("%d. %s\n", i, city[i]);
                }

                printf("\nEnter starting city number: ");
                scanf("%d", &start);

                if (start < 0 || start >= total)
                {
                    printf("\nInvalid city number!\n");
                    break;
                }

                for (i = 0; i < total; i++)
                {
                    visited[i] = 0;
                }

                printf("\nDFS Traversal: ");
                DFS(start);
                printf("\n");

                break;

            case 5:
                if (total == 0)
                {
                    printf("\nNo cities available!\n");
                    break;
                }

                printf("\nAvailable Cities:\n");

                for (i = 0; i < total; i++)
                {
                    printf("%d. %s\n", i, city[i]);
                }

                printf("\nEnter starting city number: ");
                scanf("%d", &start);

                if (start < 0 || start >= total)
                {
                    printf("\nInvalid city number!\n");
                    break;
                }

                printf("\nBFS Traversal: ");
                BFS(start);
                printf("\n");

                break;

            case 6:
                printf("\nThank You!\n");
                return 0;

            default:
                printf("\nInvalid Choice! Try Again.\n");
        }
    }

    return 0;
}
