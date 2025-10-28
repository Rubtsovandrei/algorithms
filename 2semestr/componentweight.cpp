#include <iostream>
#include <vector>

class Graph {
 private:
  std::vector<int64_t> parent_;
  std::vector<int64_t> rank_;
  std::vector<int64_t> weights_;

 public:
  explicit Graph(int64_t n) {
    parent_.resize(n + 1);
    rank_.resize(n + 1, 0);
    weights_.resize(n + 1, 0);
    for (int64_t i = 1; i <= n; ++i) {
      parent_[i] = i;
    }
  }

  int64_t Root(int64_t x) {
    while (parent_[x] != x) {
      parent_[x] = parent_[parent_[x]];
      x = parent_[x];
    }
    return x;
  }

  void Insert(int64_t x, int64_t y, int64_t w) {
    int64_t x_root = Root(x);
    int64_t y_root = Root(y);
    if (x_root == y_root) {
      weights_[x_root] += w;
      return;
    }
    if (rank_[x_root] < rank_[y_root]) {
      parent_[x_root] = y_root;
      weights_[y_root] += weights_[x_root] + w;
    } else {
      parent_[y_root] = x_root;
      weights_[x_root] += weights_[y_root] + w;
      if (rank_[x_root] == rank_[y_root]) {
        rank_[x_root]++;
      }
    }
  }

  int64_t Weight(int64_t x) {
    return weights_[Root(x)];
  }
};

int main() {
  int64_t n = 0;
  int64_t m = 0;
  std::cin >> n >> m;
  Graph graph(n);
  for (int64_t i = 0; i < m; ++i) {
    int64_t operation = 0;
    std::cin >> operation;
    if (operation == 1) {
      int64_t x = 0;
      int64_t y = 0;
      int64_t w = 0;
      std::cin >> x >> y >> w;
      graph.Insert(x, y, w);
    } else {
      int64_t x = 0;
      std::cin >> x;
      std::cout << graph.Weight(x) << "\n";
    }
  }
  return 0;
}
