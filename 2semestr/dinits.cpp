#include <iostream>
#include <vector>
#include <queue>
#include <limits>

struct Edge {
  int64_t to;
  int64_t capacity;
  int64_t rev;
};

class Graph {
 private:
  int64_t size_;
  std::vector<std::vector<Edge>> graph_;
  std::vector<int64_t> level_;
  std::vector<int64_t> ptr_;

  bool BFS(int64_t start, int64_t t) {
    level_.assign(size_, -1);
    level_[start] = 0;
    std::queue<int64_t> queue;
    queue.push(start);
    while (!queue.empty()) {
      int64_t u = queue.front();
      queue.pop();
      for (const Edge& edge : graph_[u]) {
        if (edge.capacity > 0 && level_[edge.to] == -1) {
          level_[edge.to] = level_[u] + 1;
          queue.push(edge.to);
          if (edge.to == t) {
            return true;
          }
        }
      }
    }
    return level_[t] != -1;
  }

  int64_t DFS(int64_t u, int64_t t, int64_t flow) {
    if (u == t || flow == 0) {
      return flow;
    }
    for (int64_t& i = ptr_[u]; i < static_cast<int64_t>(graph_[u].size()); ++i) {
      Edge& edge = graph_[u][i];
      if (edge.capacity > 0 && level_[edge.to] == level_[u] + 1) {
        int64_t min_flow = std::min(flow, edge.capacity);
        int64_t pushed = DFS(edge.to, t, min_flow);
        if (pushed > 0) {
          edge.capacity -= pushed;
          graph_[edge.to][edge.rev].capacity += pushed;
          return pushed;
        }
      }
    }
    return 0;
  }

 public:
  explicit Graph(int64_t n) : size_(n), graph_(n) {
  }

  void Insert(int64_t u, int64_t v, int64_t capacity) {
    graph_[u].push_back({v, capacity, static_cast<int64_t>(graph_[v].size())});
    graph_[v].push_back({u, 0, static_cast<int64_t>(graph_[u].size())});
  }

  int64_t Dinits(int64_t start, int64_t t) {
    int64_t total_flow = 0;
    while (BFS(start, t)) {
      ptr_.assign(size_, 0);
      int64_t pushed = DFS(start, t, std::numeric_limits<int64_t>::max());
      while (pushed > 0) {
        total_flow += pushed;
        pushed = DFS(start, t, std::numeric_limits<int64_t>::max());
      }
    }
    return total_flow;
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
    int64_t c = 0;
    std::cin >> u >> v >> c;
    graph.Insert(u - 1, v - 1, c);
  }
  std::cout << graph.Dinits(0, n - 1) << '\n';
  return 0;
}
