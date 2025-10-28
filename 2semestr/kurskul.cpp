#include <iostream>
#include <vector>

class Graph {
 private:
  struct Edge {
    int from;
    int to;
    int weight;
  };

  std::vector<Edge> edges_;
  std::vector<int> parent_;
  std::vector<int> rank_;

  int Root(int x) {
    if (parent_[x] != x) {
      parent_[x] = Root(parent_[x]);
    }
    return parent_[x];
  }

  void InsertDsu(int a, int b) {
    a = Root(a);
    b = Root(b);
    if (a != b) {
      if (rank_[a] < rank_[b]) {
        std::swap(a, b);
      }
      parent_[b] = a;
      if (rank_[a] == rank_[b]) {
        ++rank_[a];
      }
    }
  }

 public:
  explicit Graph(int n) : parent_(n), rank_(n, 1) {
    for (int i = 0; i < n; ++i) {
      parent_[i] = i;
    }
  }

  void Insert(int u, int v, int w) {
    edges_.push_back({u, v, w});
  }

  int Kruskal() {
    int total = 0;
    for (const auto& edge : edges_) {
      int u = edge.from;
      int v = edge.to;
      if (Root(u) != Root(v)) {
        total += edge.weight;
        InsertDsu(u, v);
      }
    }
    return total;
  }
};

int main() {
  std::ios_base::sync_with_stdio(false);
  std::cin.tie(nullptr);
  int n = 0;
  int m = 0;
  std::cin >> n >> m;
  Graph graph(n);
  for (int i = 0; i < m; ++i) {
    int u = 0;
    int v = 0;
    int w = 0;
    std::cin >> u >> v >> w;
    graph.Insert(u - 1, v - 1, w);
  }
  std::cout << graph.Kruskal() << '\n';
}
