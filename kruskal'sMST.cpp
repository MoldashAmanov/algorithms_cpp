#include <iostream>
#include <vector>
#include <algorithm>
#include <numeric>

struct Edge 
{
    int u, v, weight;
    bool operator<(const Edge& other) const
    {
        return weight < other.weight;
    }
};

class DSU
{
    std::vector<int> parent, rank;

    public:
        DSU(int n) : parent(n), rank(n, 0)
        {
            std::iota(parent.begin(), parent.end(), 0);
        }
        int find(int i)
        {
            return parent[i] == i ? i : parent[i] = find(parent[i]);
        }
        bool unite(int i, int j)
        {
            int root_i = find(i), root_j = find(j);
            if (root_i == root_j)
                return false;
            if (rank[root_i] < rank[root_j])
                std::swap(root_i, root_j);
            parent[root_j] = root_i;
            if (rank[root_i] == rank[root_j])
                rank[root_i]++;
            return true;
        }
};

int kruskal(int n, std::vector<Edge>& edges)
{
    std::sort(edges.begin(), edges.end());
    DSU dsu(n);
    int mst_weight = 0;
    for (const auto& edge : edges)
    {
        if (dsu.unite(edge.u, edge.v))
        {
            mst_weight += edge.weight;
            std::cout << " Добавлено ребро " << edge.u << " - " << edge.v << " (вес " << edge.weight <<")\n";
        }
    }
    return mst_weight;
}

int main()
{
    // Неориентированный взвешенный граф на 7 вершин (0..6)
    //
    //        0
    //      / | \
    //   (2)/ (3)\ (1)
    //    /   |   \
    //   1    2    3
    //   |   / \   |
    // (4)| (5) (6)|(7)
    //   | /     \ |
    //   4         5
    //    \       /
    //  (8)\     /(9)
    //      \   /
    //        6
    //

    std::vector<Edge> edges = {
        {0, 1, 2}, {0, 2, 3}, {0, 3, 1},
        {1, 4, 4}, {2, 4, 5}, {2, 5, 6},
        {3, 5, 7}, {4, 6, 8}, {5, 6, 9}
    };

    int n = 7;
    std::cout << "Ребра, входящие в MST:\n";
    int mst = kruskal(n, edges);
    std::cout << "\nВес минимального остовного дерева: " << mst << "\n";

    return 0;
}