#include <iostream>
#include <vector>
#include <queue>
#include <climits>

const int kMaxInt = std::numeric_limits<int>::max();

struct Edge {
  int w;
  int v;

  Edge(int w, int v) : w(w), v(v) {
  }
};

class Graph {
 private:
  std::vector<std::vector<Edge>> graph_;
  int start_;
  int size_;
  int up_cost_;
  int down_cost_;
  int entry_cost_;
  int exit_cost_;
  int tp_num_;

 public:
  explicit Graph(int n, int up_cost, int down_cost, int entry_cost, int exit_cost, int l)
      : up_cost_(up_cost), down_cost_(down_cost), entry_cost_(entry_cost), exit_cost_(exit_cost), tp_num_(0) {
    size_ = n - 1;
    start_ = 1000000;
    graph_.resize(start_ + l);
  }

  void Insert(const std::vector<int>& levels) {
    int teleport_id = start_ + tp_num_;
    ++tp_num_;
    for (int level : levels) {
      int cur_level = level - 1;
      if (cur_level > size_) {
        size_ = cur_level;
      }
      graph_[cur_level].emplace_back(entry_cost_, teleport_id);
      graph_[teleport_id].emplace_back(exit_cost_, cur_level);
    }
  }

  void CrossLeveling() {
    for (int i = 0; i < size_; ++i) {
      graph_[i].emplace_back(up_cost_, i + 1);
      graph_[i + 1].emplace_back(down_cost_, i);
    }
  }

  int Dijkstra(int start, int finish) {
    std::vector<int> dist(graph_.size(), kMaxInt);
    dist[start] = 0;
    std::priority_queue<std::pair<int, int>, std::vector<std::pair<int, int>>, std::greater<std::pair<int, int>>> queue;
    queue.emplace(0, start);
    while (!queue.empty()) {
      auto current = queue.top();
      int cur_dist = current.first;
      int cur_level = current.second;
      queue.pop();
      if (cur_level == finish) {
        break;
      }
      if (cur_dist > dist[cur_level]) {
        continue;
      }
      for (const Edge& edge : graph_[cur_level]) {
        int vert = edge.v;
        int weight = edge.w;
        if (dist[vert] > dist[cur_level] + weight) {
          dist[vert] = dist[cur_level] + weight;
          queue.emplace(dist[vert], vert);
        }
      }
    }
    return dist[finish];
  }
};

int main() {
  int n = 0;
  int u = 0;
  int d = 0;
  int i = 0;
  int j = 0;
  int l = 0;
  std::cin >> n >> u >> d >> i >> j >> l;
  Graph graph(n, u, d, i, j, l);
  for (int i = 0; i < l; ++i) {
    int k_i = 0;
    std::cin >> k_i;
    std::vector<int> levels(k_i);
    for (int j = 0; j < k_i; ++j) {
      std::cin >> levels[j];
    }
    graph.Insert(levels);
  }
  graph.CrossLeveling();
  std::cout << graph.Dijkstra(0, n - 1) << '\n';
  return 0;
}
