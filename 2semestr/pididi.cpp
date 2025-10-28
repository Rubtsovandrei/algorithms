#include <iostream>
#include <vector>
#include <deque>
struct Edge {
  int64_t to;
  int64_t cost;
};

class Graph {
 private:
  std::vector<std::vector<Edge>> graph_;

 public:
  explicit Graph(size_t size) : graph_(size) {
  }

  void Insert(int64_t from, int64_t to, int64_t cost) {
    graph_[from].emplace_back(Edge{to, cost});
  }

  std::vector<int64_t> BFS(int64_t start) {
    size_t n = graph_.size();
    std::vector<int64_t> distances(n, 100000);
    distances[start] = 0;
    std::deque<int64_t> deque;
    deque.push_back(start);
    while (!deque.empty()) {
      int64_t current = deque.front();
      deque.pop_front();
      for (const Edge& edge : graph_[current]) {
        int64_t new_dist = distances[current] + edge.cost;
        if (new_dist < distances[edge.to]) {
          distances[edge.to] = new_dist;
          if (edge.cost == 0) {
            deque.push_front(edge.to);
          } else {
            deque.push_back(edge.to);
          }
        }
      }
    }
    return distances;
  }
};

int main() {
  int64_t n = 0;
  int64_t m = 0;
  std::cin >> n >> m;
  Graph graph(n);
  for (int64_t i = 0; i < m; ++i) {
    int64_t u = 0;
    int64_t v = 0;
    std::cin >> u >> v;
    graph.Insert(u - 1, v - 1, 0);
    graph.Insert(v - 1, u - 1, 1);
  }
  int64_t k = 0;
  std::cin >> k;
  for (int64_t i = 0; i < k; ++i) {
    int64_t a = 0;
    int64_t b = 0;
    std::cin >> a >> b;
    --a;
    --b;
    std::vector<int64_t> distances = graph.BFS(a);
    if (distances[b] == 100000) {
      std::cout << -1 << '\n';
    } else {
      std::cout << distances[b] << '\n';
    }
  }
  return 0;
}
