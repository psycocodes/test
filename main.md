# MinMax(d & c)
typedef struct {
    int min;
    int max;
} MinMax;
MinMax findMinMax(int arr[], int low, int high){
    MinMax result, left, right;
    // One element
    if (low == high) {
        result.min = arr[low];
        result.max = arr[low];
        return result;
    }
    // Two elements
    if (high == low + 1) {
        if (arr[low] < arr[high]) {
            result.min = arr[low];
            result.max = arr[high];
        } else {
            result.min = arr[high];
            result.max = arr[low];
        }
        return result;
    }
    // Divide
    int mid = (low + high) / 2;
    left = findMinMax(arr, low, mid);
    right = findMinMax(arr, mid + 1, high);
    // Conquer
    result.min = (left.min < right.min) ? left.min : right.min;
    result.max = (left.max > right.max) ? left.max : right.max;
    return result;
}
# 0/1 KnapSack
int main(void){
    int p[5] = {0,1,2,5,6};
    int w[5] = {0,2,3,4,5};
    int m = 8, n = 4;
    int k[n+1][m+1];
    
    for (int i = 0; i<n+1;i++){
        for (int j = 0; j<m+1; j++){
            if(j == 0 || i == 0) k[i][j] = 0;
            else if (w[i] <= j) k[i][j] = max(k[i-1][j], k[i-1][j-w[i]] + p[i]);
            else k[i][j] = k[i-1][j];
        }
    }

    int i=n; int j=m;
    while(i>0){
        if (k[i][j] == k[i-1][j]) printf("%d = %d\n", i, 0);
        else { printf("%d = %d\n", i, 1); j-=w[i];}
        i--;
    }
}
# Fractional Knapsack
int main(void)
{
    int profit[] = {10, 5, 15, 7, 6, 18, 3};
    int weight[] = {2, 3, 5, 7, 1, 4, 1};
    int n = 7;
    int capacity = 15;
    float ratio[n];
    float x[n];
    // Calculate ratios
    for (int i = 0; i < n; i++) ratio[i] = (float)profit[i] / weight[i];
    // Sort by ratio (descending)
    for (int i = 0; i < n - 1; i++)
    {
        for (int j = 0; j < n - i - 1; j++)
        {
            if (ratio[j] < ratio[j + 1])
            {
                float tr = ratio[j];
                ratio[j] = ratio[j + 1];
                ratio[j + 1] = tr;

                int tp = profit[j];
                profit[j] = profit[j + 1];
                profit[j + 1] = tp;

                int tw = weight[j];
                weight[j] = weight[j + 1];
                weight[j + 1] = tw;
            }
        }
    }

    // Initialize solution array
    for (int i = 0; i < n; i++)
        x[i] = 0.0;
    int remaining = capacity;
    // Greedy selection
    for (int i = 0; i < n; i++)
    {
        if (weight[i] <= remaining)
        {
            x[i] = 1.0;
            remaining -= weight[i];
        }
        else
        {
            x[i] = (float)remaining / weight[i];
            break;
        }
    }
    // Calculate total profit
    float totalProfit = 0;
    for (int i = 0; i < n; i++) totalProfit += x[i] * profit[i];
    printf("Solution Vector:\n");
    for (int i = 0; i < n; i++) printf("%.2f ", x[i]);
    printf("\nMaximum Profit = %.2f\n", totalProfit);
    return 0;
}

# Common Greedy Algorithms
void coinChange(int amount, int coins[], int n){
    int count = 0;
    printf("Coins used: ");
    for (int i = n - 1; i >= 0; i--)
    {
        while (amount >= coins[i])
        {
            printf("%d ", coins[i]);
            amount -= coins[i];
            count++;
        }
    }
    printf("\nTotal Coins = %d\n", count);
}
int main(void)
{
    int coins[] = {1, 2, 5, 10, 20, 50, 100};
    int n = sizeof(coins) / sizeof(coins[0]);
    int amount = 93;
    coinChange(amount, coins, n);
    return 0;
}

# Bellmann-Ford
typedef struct { int src; int dest; int weight; } Edge;

void bellmanFord(Edge edges[], int V, int E, int source)
{
    int dist[V];
    // Initialize distances
    for (int i = 0; i < V; i++)
        dist[i] = INT_MAX;
    dist[source] = 0;
    // Relax all edges V-1 times
    for (int i = 1; i <= V - 1; i++)
    {
        for (int j = 0; j < E; j++)
        {
            int u = edges[j].src;
            int v = edges[j].dest;
            int w = edges[j].weight;
            if (dist[u] != INT_MAX &&
                dist[u] + w < dist[v])
            {
                dist[v] = dist[u] + w;
            }
        }
    }

    // Check for negative weight cycle
    for (int j = 0; j < E; j++)
    {
        int u = edges[j].src;
        int v = edges[j].dest;
        int w = edges[j].weight;

        if (dist[u] != INT_MAX &&
            dist[u] + w < dist[v])
        {
            printf("Negative Weight Cycle Detected\n");
            return;
        }
    }
    printf("Vertex\tDistance from Source\n");
    for (int i = 0; i < V; i++) printf("%d\t%d\n", i, dist[i]);
}
int main(void)
{
    Edge edges[] = {
        {0,1,6},
        {0,2,7},
        {1,2,8},
        {1,3,5},
        {1,4,-4},
        {2,3,-3},
        {2,4,9},
        {3,1,-2},
        {4,0,2},
        {4,3,7}
    };
    int V = 5;
    int E = sizeof(edges) / sizeof(edges[0]);
    bellmanFord(edges, V, E, 0); 
    return 0;
}

# Floyd Warshall
void floydWarshall(int dist[][4], int V)
{
    for (int k = 0; k < V; k++)
    {
        for (int i = 0; i < V; i++)
        {
            for (int j = 0; j < V; j++)
            {
                if (dist[i][k] != INF &&
                    dist[k][j] != INF &&
                    dist[i][k] + dist[k][j] < dist[i][j])
                {
                    dist[i][j] = dist[i][k] + dist[k][j];
                }
            }
        }
    }
    printf("Shortest Distance Matrix:\n");
    for (int i = 0; i < V; i++)
    {
        for (int j = 0; j < V; j++)
        {
            if (dist[i][j] == INF)
                printf("INF ");
            else
                printf("%3d ", dist[i][j]);
        }
        printf("\n");
    }
}

int main(void)
{
    int dist[4][4] = {
        {0,   5,   INF, 10},
        {INF, 0,   3,   INF},
        {INF, INF, 0,   1},
        {INF, INF, INF, 0}
    };
    floydWarshall(dist, 4);
    return 0;
}

# Merge Sort
void merge(int arr[], int low, int mid, int high)
{
    int n1 = mid - low + 1;
    int n2 = high - mid;
    int left[n1];
    int right[n2];
    for (int i = 0; i < n1; i++)
        left[i] = arr[low + i];
    for (int i = 0; i < n2; i++)
        right[i] = arr[mid + 1 + i];
    int i = 0, j = 0, k = low;
    while (i < n1 && j < n2)
    {
        if (left[i] <= right[j])
            arr[k++] = left[i++];
        else
            arr[k++] = right[j++];
    }
    while (i < n1)
        arr[k++] = left[i++];
    while (j < n2)
        arr[k++] = right[j++];
}

void mergeSort(int arr[], int low, int high)
{
    if (low < high)
    {
        int mid = (low + high) / 2;
        mergeSort(arr, low, mid);
        mergeSort(arr, mid + 1, high);
        merge(arr, low, mid, high);
    }
}

int main(void)
{
    int arr[] = {38, 27, 43, 3, 9, 82, 10};
    int n = sizeof(arr) / sizeof(arr[0]);
    mergeSort(arr, 0, n - 1);
    printf("Sorted Array:\n");
    for (int i = 0; i < n; i++)
        printf("%d ", arr[i]);
    printf("\n");
    return 0;
}
# Quick Sort
int partition(int arr[], int low, int high)
{
    int pivot = arr[high];
    int i = low - 1;  
    for (int j = low; j < high; j++)
    {
        if (arr[j] <= pivot)
        {
            i++;
            swap(&arr[i], &arr[j]);
        }
    }
    swap(&arr[i + 1], &arr[high]);
    return i + 1;
}
int randomizedPartition(int arr[], int low, int high)
{
    int randomIndex = low + rand() % (high - low + 1);
    swap(&arr[randomIndex], &arr[high]);
    return partition(arr, low, high);
}
void quickSort(int arr[], int low, int high)
{
    if (low < high)
    {
        int p = partition(arr, low, high);
        quickSort(arr, low, p - 1);
        quickSort(arr, p + 1, high);
    }
}
# QuickSort-UniquePermutations
#include <stdio.h>

void swap(int *a, int *b)
{
    int temp = *a;
    *a = *b;
    *b = temp;
}

void printArray(int arr[], int n)
{
    for (int i = 0; i < n; i++)
        printf("%d ", arr[i]);
    printf("\n");
}

void permute(int arr[], int index, int n)
{
    if (index == n)
    {
        printArray(arr, n);
        return;
    }
    for (int i = index; i < n; i++)
    {
        swap(&arr[index], &arr[i]);
        permute(arr, index + 1, n);
        swap(&arr[index], &arr[i]); // backtrack
    }
}

int main(void)
{
    int arr[] = {1,2,3,4,5,6,7,8,9,10};
    permute(arr, 0, 10);
    return 0;
}

# KMP 
void computeLPS(char pattern[], int m, int lps[])
{
    int len = 0;
    lps[0] = 0;
    int i = 1;
    while (i < m)
    {
        if (pattern[i] == pattern[len])
        {
            len++;
            lps[i] = len;
            i++;
        }
        else
        {
            if (len != 0)
            {
                len = lps[len - 1];
            }
            else
            {
                lps[i] = 0;
                i++;
            }
        }
    }
}

void KMP(char text[], char pattern[])
{
    int n = strlen(text);
    int m = strlen(pattern);

    int lps[m];

    computeLPS(pattern, m, lps);

    int i = 0; // text index
    int j = 0; // pattern index

    while (i < n)
    {
        if (text[i] == pattern[j]) { i++; j++; }
        if (j == m)
        {
            printf("Pattern found at index %d\n", i - j);
            j = lps[j - 1];
        }
        else if (i < n && text[i] != pattern[j])
        {
            if (j != 0) j = lps[j - 1];
            else i++;
        }
    }
}

int main(void)
{
    char text[] = "ABABDABACDABABCABAB";
    char pattern[] = "ABABCABAB";

    KMP(text, pattern);

    return 0;
}

# Matrix Chain Multiplication
void printOptimalParenthesis(int s[][100], int i, int j)
{
    if (i == j)
    {
        printf("A%d", i);
        return;
    }
    printf("(");
    printOptimalParenthesis(s, i, s[i][j]);
    printOptimalParenthesis(s, s[i][j] + 1, j);
    printf(")");
}

void matrixChainOrder(int p[], int n)
{
    int m[100][100];
    int s[100][100];

    for (int i = 1; i < n; i++)
        m[i][i] = 0;

    for (int length = 2; length < n; length++)
    {
        for (int i = 1; i <= n - length; i++)
        {
            int j = i + length - 1;
            m[i][j] = INT_MAX;
            for (int k = i; k < j; k++)
            {
                int cost =
                    m[i][k] +
                    m[k + 1][j] +
                    p[i - 1] * p[k] * p[j];

                if (cost < m[i][j])
                {
                    m[i][j] = cost;
                    s[i][j] = k;
                }
            }
        }
    }

    printf("Minimum Cost = %d\n", m[1][n - 1]);
    printf("Optimal Parenthesization = ");
    printOptimalParenthesis(s, 1, n - 1);
    printf("\n");
}

int main(void)
{
    int p[] = {10, 20, 30, 40, 30};
    int n = sizeof(p) / sizeof(p[0]);
    matrixChainOrder(p, n);
    return 0;
}

# Kruskal and Union Find
typedef struct {
    int src;
    int dest;
    int weight;
} Edge;

void swap(Edge *a, Edge *b)
{
    Edge temp = *a;
    *a = *b;
    *b = temp;
}

/* Sort edges by weight */
void sortEdges(Edge edges[], int E)
{
    for (int i = 0; i < E - 1; i++)
    {
        for (int j = 0; j < E - i - 1; j++)
        {
            if (edges[j].weight > edges[j + 1].weight)
            {
                swap(&edges[j], &edges[j + 1]);
            }
        }
    }
}

/* Find with path compression */
int find(int parent[], int x)
{
    if (parent[x] != x)
        parent[x] = find(parent, parent[x]);

    return parent[x];
}

/* Union by rank */
void unionSet(int parent[], int rank[], int x, int y)
{
    int rootX = find(parent, x);
    int rootY = find(parent, y);

    if (rootX == rootY)
        return;

    if (rank[rootX] < rank[rootY])
    {
        parent[rootX] = rootY;
    }
    else if (rank[rootX] > rank[rootY])
    {
        parent[rootY] = rootX;
    }
    else
    {
        parent[rootY] = rootX;
        rank[rootX]++;
    }
}

void kruskal(Edge edges[], int V, int E)
{
    sortEdges(edges, E);

    int parent[V];
    int rank[V];

    for (int i = 0; i < V; i++)
    {
        parent[i] = i;
        rank[i] = 0;
    }

    int mstCost = 0;
    int edgeCount = 0;

    printf("Edges in MST:\n");

    for (int i = 0; i < E && edgeCount < V - 1; i++)
    {
        int u = edges[i].src;
        int v = edges[i].dest;
        int w = edges[i].weight;

        if (find(parent, u) != find(parent, v))
        {
            printf("%d -- %d  (%d)\n", u, v, w);

            mstCost += w;
            edgeCount++;

            unionSet(parent, rank, u, v);
        }
    }

    printf("Total MST Cost = %d\n", mstCost);
}

int main(void)
{
    Edge edges[] = {
        {0,1,10},
        {0,2,6},
        {0,3,5},
        {1,3,15},
        {2,3,4}
    };

    int V = 4;
    int E = sizeof(edges) / sizeof(edges[0]);

    kruskal(edges, V, E);

    return 0;
}