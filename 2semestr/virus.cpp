#include <iostream>
#include <vector>
#include <queue>
#include <limits>
#include <algorithm>

const int64_t kMaxInt = std::numeric_limits<int64_t>::max();

struct Edge {
  int64_t to;
  int64_t weight;
};

class Graph {
 private:
  int64_t size_;
  std::vector<std::vector<Edge>> graph_;

 public:
  explicit Graph(int64_t n) : size_(n), graph_(n) {
  }

  void Insert(int64_t from, int64_t to, int64_t weight) {
    graph_[from].push_back({to, weight});
    graph_[to].push_back({from, weight});
  }

  std::vector<int64_t> Dijkstra(int64_t start) {
    std::vector<int64_t> dist(size_, kMaxInt);
    dist[start] = 0;
    std::priority_queue<std::pair<int64_t, int64_t>, std::vector<std::pair<int64_t, int64_t>>,
                        std::greater<std::pair<int64_t, int64_t>>>
        queue;
    queue.emplace(0, start);
    while (!queue.empty()) {
      auto current = queue.top();
      queue.pop();
      int64_t d = current.first;
      int64_t u = current.second;
      if (d > dist[u]) {
        continue;
      }
      for (const Edge& edge : graph_[u]) {
        int64_t v = edge.to;
        int64_t w = edge.weight;
        if (dist[v] > dist[u] + w) {
          dist[v] = dist[u] + w;
          queue.emplace(dist[v], v);
        }
      }
    }
    return dist;
  }
};

int main() {
  int64_t n = 0;
  int64_t m = 0;
  int64_t k = 0;
  std::cin >> n >> m >> k;
  std::vector<int64_t> infected(k);
  for (int64_t i = 0; i < k; ++i) {
    std::cin >> infected[i];
    --infected[i];
  }
  Graph graph(n);
  for (int64_t i = 0; i < m; ++i) {
    int64_t x = 0;
    int64_t y = 0;
    int64_t l = 0;
    std::cin >> x >> y >> l;
    graph.Insert(x - 1, y - 1, l);
  }
  int64_t s = 0;
  int64_t t = 0;
  std::cin >> s >> t;
  std::vector<int64_t> dist = graph.Dijkstra(t - 1);
  int64_t min_infected = kMaxInt;
  for (int64_t a : infected) {
    if (dist[a] < min_infected) {
      min_infected = dist[a];
    }
  }
  if (dist[s - 1] != kMaxInt && (min_infected == kMaxInt || dist[s - 1] < min_infected)) {
    std::cout << dist[s - 1] << '\n';
  } else {
    std::cout << -1 << '\n';
  }
  return 0;
}
