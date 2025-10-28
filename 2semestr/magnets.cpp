#include <iostream>
#include <vector>
#include <algorithm>

class Graph {
 private:
  std::vector<std::vector<int64_t>> graph_;
  std::vector<int64_t> time_in_;
  std::vector<int64_t> time_min_;
  std::vector<int64_t> parent_;
  std::vector<bool> artic_;
  std::vector<bool> used_;

  void DFS(int64_t vertex, int64_t& timer) {
    used_[vertex] = true;
    time_in_[vertex] = time_min_[vertex] = timer++;
    int64_t children = 0;
    for (int64_t current : graph_[vertex]) {
      if (current == parent_[vertex]) {
        continue;
      }
      if (used_[current]) {
        time_min_[vertex] = std::min(time_min_[vertex], time_in_[current]);
      } else {
        parent_[current] = vertex;
        DFS(current, timer);
        time_min_[vertex] = std::min(time_min_[vertex], time_min_[current]);
        if (time_min_[current] >= time_in_[vertex] && parent_[vertex] != -1) {
          artic_[vertex] = true;
        }
        ++children;
      }
    }
    if (parent_[vertex] == -1 && children > 1) {
      artic_[vertex] = true;
    }
  }

 public:
  explicit Graph(int64_t size)
      : graph_(size + 1)
      , time_in_(size + 1)
      , time_min_(size + 1)
      , parent_(size + 1, -1)
      , artic_(size + 1, false)
      , used_(size + 1, false) {
  }

  void Insert(int64_t u, int64_t v) {
    graph_[u].push_back(v);
    graph_[v].push_back(u);
  }

  void Articulation() {
    for (int64_t vertex = 1; vertex < static_cast<int64_t>(graph_.size()); ++vertex) {
      if (!used_[vertex]) {
        int64_t timer = 0;
        DFS(vertex, timer);
      }
    }
  }

  bool IsArtic(int64_t vertex) const {
    return artic_[vertex];
  }
};

int main() {
  int64_t n = 0;
  int64_t m = 0;
  std::cin >> n >> m;
  Graph graph(n + m);
  for (int64_t i = 1; i <= m; ++i) {
    int64_t a = 0;
    int64_t b = 0;
    int64_t c = 0;
    std::cin >> a >> b >> c;
    int64_t magnet = n + i;
    graph.Insert(a, magnet);
    graph.Insert(b, magnet);
    graph.Insert(c, magnet);
  }
  graph.Articulation();
  std::vector<int64_t> magnet_crit;
  for (int64_t i = 1; i <= m; ++i) {
    if (graph.IsArtic(n + i)) {
      magnet_crit.push_back(i);
    }
  }
  std::cout << magnet_crit.size() << '\n';
  for (size_t i = 0; i < magnet_crit.size(); ++i) {
    std::cout << magnet_crit[i] << ' ';
  }
  std::cout << "\n";
  return 0;
}
