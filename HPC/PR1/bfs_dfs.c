// Practical 1
// Parallel BFS and DFS using OpenMP
// Compile: gcc bfs_dfs.c -fopenmp -o run
// Run: run

#include <stdio.h>
#include <omp.h>

#define MAX 10

int graph[MAX][MAX];
int visited[MAX];
int n;

// Parallel BFS
void bfs(int start)
{
    int queue[MAX], front = 0, rear = 0;
    int i, node;

    for(i = 0; i < n; i++)
        visited[i] = 0;

    visited[start] = 1;
    queue[rear++] = start;

    printf("\nBFS Traversal: ");

    while(front < rear)
    {
        node = queue[front++];
        printf("%d ", node);

        #pragma omp parallel for
        for(i = 0; i < n; i++)
        {
            if(graph[node][i] == 1 && visited[i] == 0)
            {
                visited[i] = 1;

                #pragma omp critical
                {
                    queue[rear++] = i;
                }
            }
        }
    }
}

// DFS Utility
void dfsUtil(int node)
{
    int i;
    visited[node] = 1;
    printf("%d ", node);

    for(i = 0; i < n; i++)
    {
        if(graph[node][i] == 1 && visited[i] == 0)
        {
            dfsUtil(i);
        }
    }
}
// Parallel DFS
void dfs(int start)
{
    int i;
    for(i = 0; i < n; i++)
        visited[i] = 0;

    printf("\nDFS Traversal: ");
    dfsUtil(start);
}

int main()
{
    int i, j, start;

    printf("Enter number of vertices: ");
    scanf("%d", &n);

    printf("Enter adjacency matrix:\n");
    for(i = 0; i < n; i++)
    {
        for(j = 0; j < n; j++)
        {
            scanf("%d", &graph[i][j]);
        }
    }

    printf("Enter starting vertex: ");
    scanf("%d", &start);

    bfs(start);
    dfs(start);

    return 0;
}