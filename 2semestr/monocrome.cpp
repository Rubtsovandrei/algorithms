#include <iostream>
#include <vector>
#include <string>
#include <queue>

class Graph {
 private:
  std::vector<std::vector<int64_t>> graph_;

 public:
  explicit Graph(int64_t n) : graph_(n) {
  }

  void Insert(int64_t current, int64_t vertex) {
    graph_[current].push_back(vertex);
  }

  bool Acyclic() {
    size_t n = graph_.size();
    std::vector<int64_t> used(n, 0);
    for (size_t vert = 0; vert < n; ++vert) {
      for (int64_t cur : graph_[vert]) {
        ++used[cur];
      }
    }
    std::queue<int64_t> queue;
    for (size_t i = 0; i < n; ++i) {
      if (used[i] == 0) {
        queue.push(static_cast<int64_t>(i));
      }
    }
    int64_t counter = 0;
    while (!queue.empty()) {
      int64_t current = queue.front();
      queue.pop();
      ++counter;
      for (int64_t vertex : graph_[current]) {
        --used[vertex];
        if (used[vertex] == 0) {
          queue.push(vertex);
        }
      }
    }
    return (counter == static_cast<int64_t>(n));
  }
};

int main() {
  std::ios_base::sync_with_stdio(false);
  std::cin.tie(nullptr);
  int64_t n = 0;
  std::cin >> n;
  Graph graph(n);
  for (int64_t i = 0; i < n - 1; ++i) {
    std::string str;
    std::cin >> str;
    auto len = static_cast<int64_t>(str.size());
    for (int64_t k = 0; k < len; ++k) {
      int64_t j = i + 1 + k;
      char c = str[k];
      if (c == 'R') {
        graph.Insert(i, j);
      } else {
        graph.Insert(j, i);
      }
    }
  }
  bool monochrom = graph.Acyclic();
  if (monochrom) {
    std::cout << "YES" << '\n';
  } else {
    std::cout << "NO" << '\n';
  }
  return 0;
}
