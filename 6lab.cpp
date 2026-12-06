#include <iostream>
#include <vector>
#include <queue>
#include <limits>
#include <algorithm>

using namespace std;

const int INF = numeric_limits<int>::max();

struct Edge {
    int to;
    int weight;
};

class WeightedGraph {
private:
    int numVertices;
    vector<vector<Edge>> adj;

public:
    WeightedGraph(int n) : numVertices(n), adj(n) {}

    void addUndirectedEdge(int u, int v, int weight) {
        adj[u].push_back({v, weight});
        adj[v].push_back({u, weight});
    }

    void dijkstra(int startNode, int endNode, bool verbose = true) {
        vector<int> dist(numVertices, INF);
        vector<int> parent(numVertices, -1);
        vector<bool> visited(numVertices, false);

        // Мін-купа: пара (поточна_відстань, вершина)
        priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;

        dist[startNode] = 0;
        pq.push({0, startNode});

        if (verbose) {
            cout << "Етапи роботи алгоритму Дейкстри (V" << startNode << " -> V" << endNode << "):\n";
            cout << "-------------------------------------------------------------\n";
        }

        int step = 1;
        while (!pq.empty()) {
            int d = pq.top().first;
            int u = pq.top().second;
            pq.pop();

            if (visited[u]) continue;
            visited[u] = true;

            if (verbose) {
                cout << "Крок " << step++ << ": обрано V" << u << " (d = " << d << ")";
            }

            bool relaxed = false;
            for (const auto& edge : adj[u]) {
                int v = edge.to;
                int w = edge.weight;

                if (!visited[v] && dist[u] != INF && dist[u] + w < dist[v]) {
                    dist[v] = dist[u] + w;
                    parent[v] = u;
                    pq.push({dist[v], v});
                    if (verbose) {
                        if (!relaxed) cout << " | оновлення: ";
                        else cout << ", ";
                        cout << "d[V" << v << "]=" << dist[v];
                        relaxed = true;
                    }
                }
            }

            if (verbose) cout << "\n";
        }

        cout << "\nРезультат пошуку найкоротшого шляху V" << startNode << " -> V" << endNode << ":\n";
        if (dist[endNode] == INF) {
            cout << "Шлях між вершинами не існує.\n";
            return;
        }

        vector<int> path;
        for (int curr = endNode; curr != -1; curr = parent[curr]) {
            path.push_back(curr);
        }
        reverse(path.begin(), path.end());

        cout << "Оптимальний маршрут: ";
        for (size_t i = 0; i < path.size(); ++i) {
            cout << "V" << path[i] << (i + 1 < path.size() ? " -> " : "");
        }
        cout << "\nСумарна вага шляху: " << dist[endNode] << "\n";
    }
};

int main() {
    // Ініціалізація графа варіанта 7 (сітка 4x7 = 28 вершин)
    WeightedGraph g(28);

    int horiz[4][6] = {
        {1, 6, 1, 5, 8, 4},
        {6, 2, 6, 8, 3, 6},
        {7, 1, 9, 1, 3, 9},
        {9, 3, 7, 7, 3, 9}
    };

    int vert[3][7] = {
        {8, 4, 2, 8, 3, 2, 4},
        {8, 7, 5, 1, 2, 9, 1},
        {2, 8, 3, 5, 8, 7, 9}
    };

    // Додавання горизонтальних ребер
    for (int r = 0; r < 4; ++r) {
        for (int c = 0; c < 6; ++c) {
            int u = r * 7 + c;
            g.addUndirectedEdge(u, u + 1, horiz[r][c]);
        }
    }

    // Додавання вертикальних ребер
    for (int r = 0; r < 3; ++r) {
        for (int c = 0; c < 7; ++c) {
            int u = r * 7 + c;
            int v = (r + 1) * 7 + c;
            g.addUndirectedEdge(u, v, vert[r][c]);
        }
    }

    // Експериментальна валідація на даних Завдання 1 (V0 -> V27)
    g.dijkstra(0, 27, true);

    return 0;
}