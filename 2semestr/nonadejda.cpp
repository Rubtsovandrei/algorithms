#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>
#include <limits>

const int32_t kMaxInt = std::numeric_limits<int32_t>::max();

struct Edge {
  int32_t to;
  int32_t cost_;
  int32_t time;

  Edge(int32_t t, int32_t c, int32_t tm) : to(t), cost_(c), time(tm) {
  }
};

struct PQEdge {
  int32_t cost_;
  int32_t vertex;
  int32_t time;

  PQEdge(int32_t c, int32_t v, int32_t t) : cost_(c), vertex(v), time(t) {
  }

  bool operator<(const PQEdge& other) const {
    return cost_ > other.cost_;
  }
};

class Graph {
 private:
  int32_t size_;
  std::vector<std::vector<Edge>> graph_;
  std::vector<std::vector<int32_t>> cost_;
  std::vector<std::vector<int32_t>> prev_vert_;
  std::vector<std::vector<int32_t>> prev_time_;

 public:
  explicit Graph(int32_t n) : size_(n), graph_(n + 1) {
  }

  void Insert(int32_t a, int32_t b, int32_t p, int32_t t) {
    graph_[a].emplace_back(b, p, t);
    graph_[b].emplace_back(a, p, t);
  }

  void FindPath(int32_t start, int32_t max_time) {
    cost_.assign(size_ + 1, std::vector<int32_t>(max_time + 1, kMaxInt));
    prev_vert_.assign(size_ + 1, std::vector<int32_t>(max_time + 1, -1));
    prev_time_.assign(size_ + 1, std::vector<int32_t>(max_time + 1, -1));
    cost_[start][0] = 0;
    std::priority_queue<PQEdge, std::vector<PQEdge>> queue;
    queue.emplace(0, start, 0);
    while (!queue.empty()) {
      auto current = queue.top();
      queue.pop();
      if (current.cost_ > cost_[current.vertex][current.time]) {
        continue;
      }
      Relax(current, queue, max_time);
    }
  }

  int32_t MinCost(int32_t end, int32_t max_time) {
    int32_t min_cost = kMaxInt;
    for (int32_t t = 0; t <= max_time; ++t) {
      if (cost_[end][t] < min_cost) {
        min_cost = cost_[end][t];
      }
    }
    return min_cost;
  }

  std::vector<int32_t> ReconPath(int32_t end, int32_t max_time) {
    std::vector<int32_t> path;
    int32_t min_cost = kMaxInt;
    int32_t best_t = -1;
    for (int32_t t = 0; t <= max_time; ++t) {
      if (cost_[end][t] < min_cost) {
        min_cost = cost_[end][t];
        best_t = t;
      }
    }
    if (min_cost == kMaxInt) {
      return {};
    }
    int32_t current_v = end;
    int32_t current_t = best_t;
    while (current_v != -1) {
      path.push_back(current_v);
      int32_t next_v = prev_vert_[current_v][current_t];
      int32_t next_t = prev_time_[current_v][current_t];
      if (next_v == -1) {
        break;
      }
      current_v = next_v;
      current_t = next_t;
    }
    reverse(path.begin(), path.end());
    return path;
  }

 private:
  void Relax(const PQEdge& current, std::priority_queue<PQEdge, std::vector<PQEdge>>& queue, int32_t max_time) {
    for (const Edge& edge : graph_[current.vertex]) {
      int32_t new_time = current.time + edge.time;
      if (new_time > max_time) {
        continue;
      }
      int32_t new_cost = current.cost_ + edge.cost_;
      if (new_cost < cost_[edge.to][new_time]) {
        cost_[edge.to][new_time] = new_cost;
        prev_vert_[edge.to][new_time] = current.vertex;
        prev_time_[edge.to][new_time] = current.time;
        queue.emplace(new_cost, edge.to, new_time);
      }
    }
  }
};

int main() {
  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);
  int32_t n = 0;
  int32_t m = 0;
  int32_t t = 0;
  std::cin >> n >> m >> t;
  Graph graph(n);
  for (int32_t i = 0; i < m; ++i) {
    int32_t a = 0;
    int32_t b = 0;
    int32_t p = 0;
    int32_t t = 0;
    std::cin >> a >> b >> p >> t;
    graph.Insert(a, b, p, t);
  }
  if (n == 1) {
    std::cout << 0 << '\n';
    std::cout << 0 << '\n';
    return 0;
  }
  graph.FindPath(1, t);
  int32_t min_cost = graph.MinCost(n, t);
  std::vector<int32_t> path = graph.ReconPath(n, t);
  if (path.empty() || path[0] != 1) {
    std::cout << -1 << '\n';
    return 0;
  }
  std::cout << min_cost << '\n';
  std::cout << path.size() << '\n';
  for (size_t i = 0; i < path.size(); ++i) {
    if (i > 0) {
      std::cout << " ";
    }
    std::cout << path[i];
  }
  std::cout << '\n';
  return 0;
}
