#include <iostream>
#include <vector>
#include <queue>
#include <climits>

using pii = std::pair<int, int>;    // {расстояние, вершина}

void dijkstra(const std::vector<std::vector<pii>>& adj, int start)
{
    int n = adj.size();
    std::vector<int> dist(n, INT_MAX);
    std::priority_queue<pii, std::vector<pii>, std::greater<pii>> pq;

    dist[start] = 0;
    pq.push({0, start});

    while (!pq.empty())
    {
        auto [d, u] = pq.top();
        pq.pop();
        if (d > dist[u])
            continue;   // Устаревшая запись
        
        for (auto [weight, v] : adj[u])
        {
            if (dist[u] + weight < dist[v])
            {
                dist[v] = dist[u] + weight;
                pq.push({dist[v], v});
            }
        }
    }
    // Вывод расстояний
    for (int i = 0; i < n; i++)
        std::cout << "Dist to " << i << ": " << dist[i] << "\n";
}

int main()
{
    // Взвешенный ориентированный граф на 6 вершин (0..5)
    //
    //        (4)
    //    0 ------> 1
    //    | \       |
    // (2)|  (1)\   |(2)
    //    v   \    v
    //    2 -->3-->4
    //    |       ^
    // (5)|       |(1)
    //    +--> 5 -+
    //
    int n = 6;
    std::vector<std::vector<pii>> adj(n);

    auto addEdge = [&](int u, int v, int w)
    {
        adj[u].push_back({w, v});   // {вес, куда}
    };

    addEdge(0, 1, 4);
    addEdge(0, 2, 2);
    addEdge(0, 3, 1);
    addEdge(1, 4, 2);
    addEdge(2, 3, 1);
    addEdge(2, 5, 5);
    addEdge(3, 4, 3);
    addEdge(5, 4, 1);

    std::cout << "=== Дейкстра от вершины 0 ===\n";
    dijkstra(adj, 0);

    std::cout << "\n=== Дейкстра от вершины 2 ===\n";
    dijkstra(adj, 2);

    // Пример с недостижимой вершиной
    std::cout << "\n=== Недостижимая вершина ===\n";
    std::vector<std::vector<pii>> adj2(4);
    adj2[0].push_back({5, 1});      // 0 -> 1 (вес 5)
    adj2[1].push_back({3, 2});      // 1 -> 2 (вес 3)
    // Вершина 3 недостижима

    std::cout << "Граф: 0->1(5), 1->2(3), вершина 3 изолирована\n";
    dijkstra(adj2, 0);

    return 0;
}