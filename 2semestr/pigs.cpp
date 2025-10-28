#include <iostream>
#include <vector>

enum Colors { W, G, B };

class Graph {
 private:
  std::vector<std::vector<int64_t>> graph_;
  std::vector<Colors> colors_;
  int64_t cycle_count_;

  void DFS(int64_t vertex) {
    colors_[vertex] = G;
    for (int64_t current : graph_[vertex]) {
      if (colors_[current] == W) {
        DFS(current);
      } else if (colors_[current] == G) {
        ++cycle_count_;
      }
    }
    colors_[vertex] = B;
  }

 public:
  explicit Graph(size_t size) : graph_(size), colors_(size, W), cycle_count_(0) {
  }

  void Insert(int64_t from, int64_t to) {
    graph_[from].push_back(to);
  }

  int64_t CountCycles() {
    cycle_count_ = 0;
    for (size_t i = 0; i < graph_.size(); ++i) {
      if (colors_[i] == W) {
        DFS(static_cast<int64_t>(i));
      }
    }
    return cycle_count_;
  }
};

int main() {
  int64_t n = 0;
  std::cin >> n;
  Graph graph(n);
  for (int64_t i = 0; i < n; ++i) {
    int64_t starter = 0;
    std::cin >> starter;
    graph.Insert(i, starter - 1);
  }
  std::cout << graph.CountCycles() << '\n';
  return 0;
}
