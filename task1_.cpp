
#include <iostream>
using namespace std;

const int INF = 999999;

struct Edge {
    int u, v, weight;
};

int parent[100];

// Find parent for Kruskal
int findParent(int x) {
    if (parent[x] == x)
        return x;

    return parent[x] = findParent(parent[x]);
}

// Join two sets
void unionSet(int a, int b) {
    int x = findParent(a);
    int y = findParent(b);

    parent[x] = y;
}

// ---------------- PRIM'S ALGORITHM ----------------

int prim(int graph[100][100], int n,
         int selected[][2]) {

    bool visited[100] = {false};

    int totalCost = 0;

    visited[0] = true;

    cout << "\n--- Prim's Algorithm ---\n";

    for (int i = 0; i < n - 1; i++) {

        int minWeight = INF;
        int u = -1, v = -1;

        for (int j = 0; j < n; j++) {

            if (visited[j]) {

                for (int k = 0; k < n; k++) {

                    if (!visited[k] &&
                        graph[j][k] != INF &&
                        graph[j][k] < minWeight) {

                        minWeight = graph[j][k];
                        u = j;
                        v = k;
                    }
                }
            }
        }

        if (u == -1) {
            cout << "MST does not exist!\n";
            return -1;
        }

        visited[v] = true;

        selected[i][0] = u;
        selected[i][1] = v;

        cout << u << " - " << v
             << " Weight: " << minWeight << endl;

        totalCost += minWeight;
    }

    cout << "Total Cost: " << totalCost << endl;

    return totalCost;
}

// ---------------- KRUSKAL'S ALGORITHM ----------------

int kruskal(Edge edges[], int n, int e,
            int selected[][2]) {

    // Sort edges by weight using Bubble Sort
    for (int i = 0; i < e - 1; i++) {

        for (int j = 0; j < e - i - 1; j++) {

            if (edges[j].weight > edges[j + 1].weight) {

                Edge temp = edges[j];
                edges[j] = edges[j + 1];
                edges[j + 1] = temp;
            }
        }
    }

    for (int i = 0; i < n; i++) {
        parent[i] = i;
    }

    int totalCost = 0;
    int count = 0;

    cout << "\n--- Kruskal's Algorithm ---\n";

    for (int i = 0; i < e; i++) {

        int u = edges[i].u;
        int v = edges[i].v;

        if (findParent(u) != findParent(v)) {

            unionSet(u, v);

            selected[count][0] = u;
            selected[count][1] = v;

            cout << u << " - " << v
                 << " Weight: " << edges[i].weight << endl;

            totalCost += edges[i].weight;
            count++;

            if (count == n - 1)
                break;
        }
    }

    if (count != n - 1) {
        cout << "MST does not exist!\n";
        return -1;
    }

    cout << "Total Cost: " << totalCost << endl;

    return totalCost;
}

// ---------------- MAIN ----------------

int main() {

    int n, e;

    int graph[100][100];
    Edge edges[4950];

    int primEdges[100][2];
    int kruskalEdges[100][2];

    cout << "Enter number of vertices: ";
    cin >> n;

    cout << "Enter number of edges: ";
    cin >> e;

    if (n < 1 || n > 100 || e < 0 || e > 4950) {
        cout << "Invalid graph size!";
        return 0;
    }

    // Initialize adjacency matrix
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {

            if (i == j)
                graph[i][j] = 0;
            else
                graph[i][j] = INF;
        }
    }

    cout << "\nEnter edges (u v weight):\n";

    for (int i = 0; i < e; i++) {

        int u, v, w;
        cin >> u >> v >> w;

        if (u < 0 || u >= n || v < 0 || v >= n ||
            u == v) {
            cout << "Invalid edge!";
            return 0;
        }

        graph[u][v] = w;
        graph[v][u] = w;

        edges[i].u = u;
        edges[i].v = v;
        edges[i].weight = w;
    }

    int primCost = prim(graph, n, primEdges);

    int kruskalCost = kruskal(edges, n, e, kruskalEdges);

    cout << "\n--- MST COMPARISON ---\n";

    if (primCost != -1 && kruskalCost != -1) {

        if (primCost == kruskalCost)
            cout << "Both MST costs are the same.\n";
        else
            cout << "MST costs are different.\n";

        bool identical = true;

        for (int i = 0; i < n - 1; i++) {

            bool found = false;

            for (int j = 0; j < n - 1; j++) {

                int a = primEdges[i][0];
                int b = primEdges[i][1];

                int c = kruskalEdges[j][0];
                int d = kruskalEdges[j][1];

                if ((a == c && b == d) ||
                    (a == d && b == c)) {

                    found = true;
                    break;
                }
            }

            if (!found)
                identical = false;
        }

        if (identical)
            cout << "Edge sets are identical.\n";
        else
            cout << "Edge sets are different.\n";
    }

    return 0;
}
