# 📖 CHEATSHEET: 15 Алгоритмов на C++

## 📊 Сводная таблица
| Алгоритм | Идея | Время | Память |
|---|---|---|---|
| **Бинарный поиск** | Деление области пополам | O(log n) | O(1) |
| **Quick Sort** | Разделяй и властвуй + partition | O(n log n) | O(log n) |
| **Merge Sort** | Слияние отсортированных половин | O(n log n) | O(n) |
| **Radix Sort** | Поразрядная сортировка | O(d·n) | O(n+b) |
| **BFS** | Очередь, обход по уровням | O(V+E) | O(V) |
| **DFS** | Стек/рекурсия, обход вглубь | O(V+E) | O(V) |
| **Dijkstra** | Жадный выбор + приоритетная очередь | O((V+E)log V) | O(V) |
| **Kruskal** | Сортировка рёбер + DSU | O(E log E) | O(V) |
| **Knapsack 0/1** | ДП, обратный порядок цикла | O(N·W) | O(W) |
| **LCS** | ДП на префиксах строк | O(N·M) | O(N·M) |
| **Kadane** | Локальный/глобальный максимум | O(n) | O(1) |
| **KMP** | Префикс-функция, без отката | O(N+M) | O(M) |
| **Trie** | Префиксное дерево | O(L) | O(N·L·Σ) |
| **Sieve** | Вычёркивание кратных до √n | O(N log log N) | O(N) |
| **BinPow** | Двоичное разложение степени | O(log n) | O(1) |

---

## 1. Бинарный поиск
// Идея: Деление отсортированной области пополам. O(log n)
int binSearch(const vector<int>& a, int t) {
    int l = 0, r = a.size() - 1;
    while (l <= r) {
        int m = l + (r - l) / 2;
        if (a[m] == t) return m;
        if (a[m] < t) l = m + 1; else r = m - 1;
    }
    return -1;
}

## 2. Quick Sort
// Идея: Разделяй и властвуй + partition. O(n log n) среднее
int partition(vector<int>& a, int l, int r) {
    int p = a[r], i = l - 1;
    for (int j = l; j < r; j++) if (a[j] <= p) swap(a[++i], a[j]);
    swap(a[i + 1], a[r]); return i + 1;
}
void quickSort(vector<int>& a, int l, int r) {
    if (l < r) { int p = partition(a, l, r); quickSort(a, l, p - 1); quickSort(a, p + 1, r); }
}

## 3. Merge Sort
// Идея: Рекурсивное слияние отсортированных половин. O(n log n), стабильная
void merge(vector<int>& a, int l, int m, int r) {
    vector<int> t(r - l + 1); int i = l, j = m + 1, k = 0;
    while (i <= m && j <= r) t[k++] = (a[i] <= a[j]) ? a[i++] : a[j++];
    while (i <= m) t[k++] = a[i++]; while (j <= r) t[k++] = a[j++];
    for (int p = 0; p < k; p++) a[l + p] = t[p];
}
void mergeSort(vector<int>& a, int l, int r) {
    if (l >= r) return; int m = l + (r - l) / 2;
    mergeSort(a, l, m); mergeSort(a, m + 1, r); merge(a, l, m, r);
}

## 4. Radix Sort
// Идея: Поразрядная сортировка через counting sort. O(d*n)
void countSort(vector<int>& a, int exp) {
    int n = a.size(); vector<int> out(n), cnt(10, 0);
    for (int x : a) cnt[(x / exp) % 10]++;
    for (int i = 1; i < 10; i++) cnt[i] += cnt[i - 1];
    for (int i = n - 1; i >= 0; i--) { out[cnt[(a[i] / exp) % 10] - 1] = a[i]; cnt[(a[i] / exp) % 10]--; }
    a = out;
}
void radixSort(vector<int>& a) {
    int mx = *max_element(a.begin(), a.end());
    for (int e = 1; mx / e > 0; e *= 10) countSort(a, e);
}

## 5. BFS (Поиск в ширину)
// Идея: Очередь, обход по уровням. O(V+E)
void bfs(const vector<vector<int>>& adj, int s) {
    vector<bool> vis(adj.size(), false); queue<int> q;
    vis[s] = true; q.push(s);
    while (!q.empty()) {
        int u = q.front(); q.pop();
        for (int v : adj[u]) if (!vis[v]) { vis[v] = true; q.push(v); }
    }
}

## 6. DFS (Поиск в глубину)
// Идея: Стек/рекурсия, обход вглубь. O(V+E)
void dfs(const vector<vector<int>>& adj, int u, vector<bool>& vis) {
    vis[u] = true;
    for (int v : adj[u]) if (!vis[v]) dfs(adj, v, vis);
}

## 7. Dijkstra
// Идея: Жадный выбор + приоритетная очередь (min-heap). O((V+E)log V)
void dijkstra(const vector<vector<pair<int,int>>>& adj, int s) {
    vector<int> d(adj.size(), INT_MAX);
    priority_queue<pair<int,int>, vector<pair<int,int>>, greater<>> pq;
    d[s] = 0; pq.push({0, s});
    while (!pq.empty()) {
        auto [dist, u] = pq.top(); pq.pop();
        if (dist > d[u]) continue;
        for (auto [w, v] : adj[u]) if (d[u] + w < d[v]) { d[v] = d[u] + w; pq.push({d[v], v}); }
    }
}

## 8. Kruskal + DSU
// Идея: Сортировка рёбер + система непересекающихся множеств. O(E log E)
struct Edge { int u, v, w; };
class DSU {
    vector<int> p, r;
public:
    DSU(int n) : p(n), r(n, 0) { iota(p.begin(), p.end(), 0); }
    int find(int i) { return p[i] == i ? i : p[i] = find(p[i]); }
    bool unite(int i, int j) {
        int a = find(i), b = find(j); if (a == b) return false;
        if (r[a] < r[b]) swap(a, b); p[b] = a; if (r[a] == r[b]) r[a]++; return true;
    }
};
int kruskal(int n, vector<Edge>& edges) {
    sort(edges.begin(), edges.end(), [](auto& a, auto& b){ return a.w < b.w; });
    DSU dsu(n); int mst = 0;
    for (auto& e : edges) if (dsu.unite(e.u, e.v)) mst += e.w;
    return mst;
}

## 9. Knapsack 0/1
// Идея: ДП, обратный порядок цикла для оптимизации памяти. O(N*W)
int knapsack(int W, const vector<int>& wt, const vector<int>& val) {
    vector<int> dp(W + 1, 0);
    for (int i = 0; i < wt.size(); i++)
        for (int j = W; j >= wt[i]; j--) 
            dp[j] = max(dp[j], dp[j - wt[i]] + val[i]);
    return dp[W];
}

## 10. LCS (Наибольшая общая подпоследовательность)
// Идея: ДП на префиксах строк. O(N*M)
string lcs(const string& a, const string& b) {
    int n = a.size(), m = b.size();
    vector<vector<int>> dp(n + 1, vector<int>(m + 1, 0));
    for (int i = 1; i <= n; i++)
        for (int j = 1; j <= m; j++)
            dp[i][j] = (a[i-1] == b[j-1]) ? dp[i-1][j-1] + 1 : max(dp[i-1][j], dp[i][j-1]);
    string res; int i = n, j = m;
    while (i > 0 && j > 0) {
        if (a[i-1] == b[j-1]) { res = a[--i] + res; j--; }
        else if (dp[i-1][j] > dp[i][j-1]) i--; else j--;
    }
    return res;
}

## 11. Kadane (Максимальный подмассив)
// Идея: Локальный и глобальный максимум. O(n), O(1) память
int maxSubarray(const vector<int>& a) {
    int mx = INT_MIN, cur = 0;
    for (int x : a) { cur = max(x, cur + x); mx = max(mx, cur); }
    return mx;
}

## 12. KMP (Кнут-Моррис-Пратт)
// Идея: Префикс-функция, поиск без отката по тексту. O(N+M)
vector<int> computeLPS(const string& p) {
    int m = p.size(); vector<int> lps(m, 0); int len = 0, i = 1;
    while (i < m) {
        if (p[i] == p[len]) lps[i++] = ++len;
        else if (len) len = lps[len - 1]; else lps[i++] = 0;
    } return lps;
}
vector<int> kmpSearch(const string& t, const string& p) {
    vector<int> res, lps = computeLPS(p); int i = 0, j = 0;
    while (i < t.size()) {
        if (p[j] == t[i]) { i++; j++; }
        if (j == p.size()) { res.push_back(i - j); j = lps[j - 1]; }
        else if (i < t.size() && p[j] != t[i]) { if (j) j = lps[j - 1]; else i++; }
    } return res;
}

## 13. Trie (Префиксное дерево)
// Идея: Дерево с 26 детьми для быстрого поиска префиксов. O(L)
struct TrieNode { vector<unique_ptr<TrieNode>> ch; bool end; TrieNode() : ch(26), end(false) {} };
class Trie {
    unique_ptr<TrieNode> root;
public:
    Trie() : root(make_unique<TrieNode>()) {}
    void insert(const string& w) {
        auto* n = root.get();
        for (char c : w) { int i = c - 'a'; if (!n->ch[i]) n->ch[i] = make_unique<TrieNode>(); n = n->ch[i].get(); }
        n->end = true;
    }
    bool search(const string& w) {
        auto* n = root.get();
        for (char c : w) { int i = c - 'a'; if (!n->ch[i]) return false; n = n->ch[i].get(); }
        return n->end;
    }
};

## 14. Sieve of Eratosthenes (Решето)
// Идея: Вычёркивание кратных до √n. O(N log log N)
vector<int> sieve(int n) {
    vector<bool> is_p(n + 1, true); is_p[0] = is_p[1] = false;
    for (int p = 2; p * p <= n; p++) if (is_p[p]) for (int i = p * p; i <= n; i += p) is_p[i] = false;
    vector<int> res; for (int p = 2; p <= n; p++) if (is_p[p]) res.push_back(p);
    return res;
}

## 15. Binary Exponentiation (Быстрое возведение в степень)
// Идея: Двоичное разложение степени. O(log n)
long long binPow(long long a, long long n, long long m) {
    long long res = 1; a %= m;
    while (n > 0) {
        if (n & 1) res = (res * a) % m;
        a = (a * a) % m; n >>= 1;
    } return res;
}