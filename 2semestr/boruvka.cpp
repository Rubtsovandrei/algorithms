#include <iostream>
#include <vector>
#include <climits>

struct Edge {
  int64_t weight;
  int64_t u;
  int64_t v;
};

class Graph {
  std::vector<int64_t> parent_;
  std::vector<int64_t> rank_;
  std::vector<Edge> edges_;
  int64_t size_;

 public:
  explicit Graph(int64_t n) : size_(n) {
    parent_.resize(size_);
    rank_.resize(size_, 1);
    for (int64_t i = 0; i < size_; ++i) {
      parent_[i] = i;
    }
  }

  void Insert(int64_t u, int64_t v, int64_t w) {
    edges_.push_back({w, u, v});
  }

  int64_t Root(int64_t x) {
    if (parent_[x] != x) {
      parent_[x] = Root(parent_[x]);
    }
    return parent_[x];
  }

  void InsertDsu(int64_t x, int64_t y) {
    x = Root(x);
    y = Root(y);
    if (x == y) {
      return;
    }
    if (rank_[x] < rank_[y]) {
      parent_[x] = y;
    } else {
      parent_[y] = x;
      if (rank_[x] == rank_[y]) {
        ++rank_[x];
      }
    }
  }

  int64_t Boruvka() {
    int64_t total = 0;
    int64_t components = size_;
    while (components > 1) {
      std::vector<int64_t> min_edge(size_, -1);
      for (size_t i = 0; i < edges_.size(); ++i) {
        int64_t u = edges_[i].u;
        int64_t v = edges_[i].v;
        int64_t w = edges_[i].weight;
        int64_t root_u = Root(u);
        int64_t root_v = Root(v);
        if (root_u != root_v) {
          if (min_edge[root_u] == -1 || edges_[min_edge[root_u]].weight > w) {
            min_edge[root_u] = static_cast<int64_t>(i);
          }
          if (min_edge[root_v] == -1 || edges_[min_edge[root_v]].weight > w) {
            min_edge[root_v] = static_cast<int64_t>(i);
          }
        }
      }
      for (int64_t i = 0; i < size_; ++i) {
        if (min_edge[i] != -1) {
          int64_t u = edges_[min_edge[i]].u;
          int64_t v = edges_[min_edge[i]].v;
          int64_t w = edges_[min_edge[i]].weight;
          int64_t root_u = Root(u);
          int64_t root_v = Root(v);
          if (root_u != root_v) {
            total += w;
            InsertDsu(root_u, root_v);
            --components;
          }
        }
      }
    }
    return total;
  }
};

int main() {
  std::ios_base::sync_with_stdio(false);
  std::cin.tie(nullptr);
  int64_t n = 0;
  int64_t m = 0;
  std::cin >> n >> m;
  Graph graph(n);
  for (int64_t i = 0; i < m; ++i) {
    int64_t u = 0;
    int64_t v = 0;
    int64_t w = 0;
    std::cin >> u >> v >> w;
    graph.Insert(u - 1, v - 1, w);
  }
  int64_t result = graph.Boruvka();
  std::cout << result << '\n';
  return 0;
}
