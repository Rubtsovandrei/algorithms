#include <iostream>
#include <vector>
#include <queue>

enum Colors { W, G, B };

class Graph {
 private:
  std::vector<std::vector<int64_t>> graph_;
  std::vector<Colors> used_;

 public:
  explicit Graph(size_t size) : graph_(size), used_(size, W) {
  }

  void Insert(int64_t first, int64_t second) {
    graph_[first - 1].push_back(second - 1);
    graph_[second - 1].push_back(first - 1);
  }

  bool Bipartition() {
    for (size_t i = 0; i < graph_.size(); ++i) {
      if (used_[i] == W) {
        std::queue<int64_t> queue;
        queue.push(static_cast<int64_t>(i));
        used_[i] = G;
        while (!queue.empty()) {
          int64_t checked = queue.front();
          queue.pop();
          for (int64_t neighbor : graph_[checked]) {
            if (used_[neighbor] == W) {
              if (used_[checked] == G) {
                used_[neighbor] = B;
              } else {
                used_[neighbor] = G;
              }
              queue.push(neighbor);
            } else if (used_[neighbor] == used_[checked]) {
              return false;
            }
          }
        }
      }
    }
    return true;
  }
};

int main() {
  size_t n = 0;
  size_t m = 0;
  std::cin >> n >> m;
  Graph graph(n);
  for (size_t i = 0; i < m; ++i) {
    int64_t first = 0;
    int64_t second = 0;
    std::cin >> first >> second;
    graph.Insert(first, second);
  }
  if (graph.Bipartition()) {
    std::cout << "YES" << '\n';
  } else {
    std::cout << "NO" << '\n';
  }
  return 0;
}
