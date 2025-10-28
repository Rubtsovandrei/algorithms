#include <iostream>
#include <vector>
#include <stack>

enum Colors { W, G, B };

class Graph {
 private:
  std::vector<std::vector<int64_t>> graph_;
  std::vector<Colors> colors_;
  std::vector<int64_t> parent_;
  std::stack<int64_t> cycle_path_;
  bool cycled_;

  void DFS(int64_t vertex) {
    colors_[vertex] = G;
    for (int64_t cur : graph_[vertex]) {
      if (colors_[cur] == W) {
        parent_[cur] = vertex;
        DFS(cur);
        if (cycled_) {
          return;
        }
      } else if (colors_[cur] == G) {
        cycled_ = true;
        cycle_path_.push(cur);
        int64_t i = vertex;
        while (i != cur) {
          cycle_path_.push(i);
          i = parent_[i];
        }
        cycle_path_.push(cur);
        return;
      }
    }
    colors_[vertex] = B;
  }

 public:
  explicit Graph(size_t size) : graph_(size), colors_(size, W), parent_(size, -1), cycled_(false) {
  }

  void Insert(int64_t a, int64_t b) {
    graph_[a - 1].push_back(b - 1);
  }

  bool HasCycle() {
    for (size_t i = 0; i < graph_.size(); ++i) {
      if (colors_[i] == W) {
        DFS(static_cast<int64_t>(i));
        if (cycled_) {
          return true;
        }
      }
    }
    return false;
  }

  std::stack<int64_t> GetCycle() {
    return cycle_path_;
  }
};

int main() {
  int64_t n = 0;
  int64_t m = 0;
  std::cin >> n >> m;
  Graph graph(n);
  for (int64_t i = 0; i < m; ++i) {
    int64_t a = 0;
    int64_t b = 0;
    std::cin >> a >> b;
    graph.Insert(a, b);
  }
  if (graph.HasCycle()) {
    std::cout << "YES" << '\n';
    std::stack<int64_t> cycle = graph.GetCycle();
    std::vector<int64_t> tmp;
    while (!cycle.empty()) {
      tmp.push_back(cycle.top() + 1);
      cycle.pop();
    }
    for (size_t i = 0; i < tmp.size() - 1; ++i) {
      std::cout << tmp[i] << " ";
    }
  } else {
    std::cout << "NO" << '\n';
  }
  return 0;
}
