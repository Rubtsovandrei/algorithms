#include <iostream>
#include <vector>
#include <queue>
#include <climits>
#include <algorithm>

struct Edge {
  int to;
  int weight;
};

class Graph {
 private:
  int size_;
  std::vector<std::vector<Edge>> graph_;

 public:
  explicit Graph(int num_vertices) : size_(num_vertices), graph_(num_vertices) {
  }

  void Insert(int from, int to, int weight) {
    graph_[from].push_back({to, weight});
  }

  std::vector<int> Ford(int start) {
    std::vector<int> dist(size_, INT_MAX);
    dist[start] = 0;
    std::vector<std::pair<std::pair<int, int>, int>> edges;
    for (int u = 0; u < size_; ++u) {
      for (const Edge& edge : graph_[u]) {
        edges.push_back({{u, edge.to}, edge.weight});
      }
    }
    for (int i = 0; i < size_ - 1; ++i) {
      for (const auto& edge : edges) {
        int u = edge.first.first;
        int v = edge.first.second;
        int w = edge.second;
        if (dist[u] != INT_MAX && dist[v] > dist[u] + w) {
          dist[v] = dist[u] + w;
        }
      }
    }
    return dist;
  }

  std::vector<int> Dijkstra(int start) {
    std::vector<int> dist(size_, INT_MAX);
    dist[start] = 0;
    std::priority_queue<std::pair<int, int>, std::vector<std::pair<int, int>>, std::greater<std::pair<int, int>>> queue;
    queue.emplace(0, start);
    while (!queue.empty()) {
      auto current = queue.top();
      queue.pop();
      int d = current.first;
      int u = current.second;
      if (d > dist[u]) {
        continue;
      }
      for (const Edge& edge : graph_[u]) {
        int v = edge.to;
        int w = edge.weight;
        if (dist[v] > dist[u] + w) {
          dist[v] = dist[u] + w;
          queue.emplace(dist[v], v);
        }
      }
    }
    return dist;
  }

  int Johnson() {
    Graph tmp(size_ + 1);
    for (int u = 0; u < size_; ++u) {
      for (const Edge& edge : graph_[u]) {
        tmp.Insert(u, edge.to, edge.weight);
      }
    }
    int vertex = size_;
    for (int i = 0; i < size_; ++i) {
      tmp.Insert(vertex, i, 0);
    }
    std::vector<int> ford = tmp.Ford(vertex);
    Graph reweight(size_);
    for (int u = 0; u < size_; ++u) {
      for (const Edge& edge : graph_[u]) {
        int new_weight = edge.weight + ford[u] - ford[edge.to];
        reweight.Insert(u, edge.to, new_weight);
      }
    }
    int max_distance = INT_MIN;
    for (int u = 0; u < size_; ++u) {
      std::vector<int> dist = reweight.Dijkstra(u);
      for (int v = 0; v < size_; ++v) {
        if (dist[v] != INT_MAX) {
          int original_dist = dist[v] + ford[v] - ford[u];
          max_distance = std::max(max_distance, original_dist);
        }
      }
    }
    return max_distance;
  }
};

int main() {
  int n = 0;
  int m = 0;
  std::cin >> n >> m;
  Graph graph(n);
  for (int i = 0; i < m; ++i) {
    int a = 0;
    int b = 0;
    int w = 0;
    std::cin >> a >> b >> w;
    graph.Insert(a, b, w);
  }
  std::cout << graph.Johnson() << '\n';
  return 0;
}
