#include <iostream>
#include <vector>
#include <algorithm>
#include <tuple>
#include <numeric>

class DSU {
private:
    std::vector<int> parent;
    std::vector<int> rank;
    std::vector<bool> has_depot;

public:
    DSU(int n, const std::vector<bool>& depots) : parent(n + 1), rank(n + 1, 1), has_depot(depots) {
        for (int i = 0; i <= n; ++i) {
            parent[i] = i;
        }
    }

    int find(int u) {
        if (parent[u] != u) {
            parent[u] = find(parent[u]);
        }
        return parent[u];
    }

    void unite(int u, int v) {
        u = find(u);
        v = find(v);
        if (u == v) return;

        if (rank[u] < rank[v]) {
            std::swap(u, v);
        }
        parent[v] = u;
        if (rank[u] == rank[v]) {
            rank[u]++;
        }
        has_depot[u] = has_depot[u] || has_depot[v];
    }

    bool has_depot_in_set(int u) {
        return has_depot[find(u)];
    }
};

struct Edge {
    int u, v, d;
    Edge(int u, int v, int d) : u(u), v(v), d(d) {}
};

struct Query {
    int x, y, b, idx;
    Query(int x, int y, int b, int idx) : x(x), y(y), b(b), idx(idx) {}
};

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, s, m;
    std::cin >> n >> s >> m;

    std::vector<bool> depots(n + 1, false);
    for (int i = 0; i < s; ++i) {
        int c;
        std::cin >> c;
        depots[c] = true;
    }

    std::vector<Edge> edges;
    for (int i = 0; i < m; ++i) {
        int u, v, d;
        std::cin >> u >> v >> d;
        edges.emplace_back(u, v, d);
    }

    std::sort(edges.begin(), edges.end(), [](const Edge& a, const Edge& b) {
        return a.d < b.d;
    });

    int q;
    std::cin >> q;
    std::vector<Query> queries;
    for (int i = 0; i < q; ++i) {
        int x, y, b;
        std::cin >> x >> y >> b;
        queries.emplace_back(x, y, b, i);
    }

    std::vector<int> order(q);
    std::iota(order.begin(), order.end(), 0);
    std::sort(order.begin(), order.end(), [&queries](int a, int b) {
        return queries[a].b < queries[b].b;
    });

    DSU dsu(n, depots);
    std::vector<bool> ans(q);
    int edge_idx = 0;

    for (int idx : order) {
        auto& query = queries[idx];
        int b = query.b;

        while (edge_idx < m && edges[edge_idx].d <= b) {
            dsu.unite(edges[edge_idx].u, edges[edge_idx].v);
            edge_idx++;
        }

        bool x_depot = depots[query.x];
        bool y_depot = depots[query.y];
        bool x_has = dsu.has_depot_in_set(query.x);
        bool y_has = dsu.has_depot_in_set(query.y);

        ans[query.idx] = (dsu.find(query.x) == dsu.find(query.y)) && x_has && y_has;
    }

    for (bool a : ans) {
        std::cout << (a ? "YES" : "NO") << '\n';
    }

    return 0;
}