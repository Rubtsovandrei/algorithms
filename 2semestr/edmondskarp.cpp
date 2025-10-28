#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>
#include <limits>

struct Edge {
  int64_t to;
  int64_t rev;
  int64_t capacity;
};

class Graph {
 private:
  int64_t size_;
  std::vector<std::vector<Edge>> graph_;

  bool BFS(int64_t source, int64_t sink, std::vector<int64_t>& parent, std::vector<Edge*>& parent_edge,
           std::vector<int64_t>& min_cap) {
    std::fill(parent.begin(), parent.end(), -1);
    std::fill(parent_edge.begin(), parent_edge.end(), nullptr);
    std::fill(min_cap.begin(), min_cap.end(), 0);
    std::queue<int64_t> queue;
    queue.push(source);
    parent[source] = -2;
    min_cap[source] = std::numeric_limits<int64_t>::max();
    while (!queue.empty() && parent[sink] == -1) {
      int64_t u = queue.front();
      queue.pop();
      for (Edge& edge : graph_[u]) {
        if (parent[edge.to] == -1 && edge.capacity > 0) {
          parent[edge.to] = u;
          parent_edge[edge.to] = &edge;
          min_cap[edge.to] = std::min(min_cap[u], edge.capacity);
          if (edge.to == sink) {
            break;
          }
          queue.push(edge.to);
        }
      }
    }
    return parent[sink] != -1;
  }

 public:
  explicit Graph(int64_t num_nodes) : size_(num_nodes), graph_(num_nodes + 1) {
  }

  void Insert(int64_t u, int64_t v, int64_t capacity) {
    graph_[u].push_back({v, static_cast<int64_t>(graph_[v].size()), capacity});
    graph_[v].push_back({u, static_cast<int64_t>(graph_[u].size()) - 1, 0});
  }

  int64_t Edmonds(int64_t source, int64_t sink) {
    int64_t flow = 0;
    std::vector<int64_t> parent(size_ + 1);
    std::vector<Edge*> parent_edge(size_ + 1);
    std::vector<int64_t> min_cap(size_ + 1);
    while (BFS(source, sink, parent, parent_edge, min_cap)) {
      int64_t inc = min_cap[sink];
      flow += inc;
      int64_t v = sink;
      while (v != source) {
        Edge* edge = parent_edge[v];
        edge->capacity -= inc;
        graph_[edge->to][edge->rev].capacity += inc;
        v = parent[v];
      }
    }
    return flow;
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
    graph.Insert(u, v, c);
  }
  std::cout << graph.Edmonds(1, n) << '\n';
  return 0;
}
