#include <iostream>
#include <vector>
#include <algorithm>

const int64_t kMaxInt = 1000000000;

struct Edge {
  int to;
  int weight;
};

class Graph {
 private:
  std::vector<std::vector<Edge>> edges_;
  std::vector<int> curr_;
  std::vector<int> prev_;
  std::vector<int> active_;
  std::vector<bool> is_active_;

 public:
  explicit Graph(int n) : edges_(n), curr_(n, kMaxInt), prev_(n, kMaxInt), is_active_(n, false) {
  }

  void Insert(int u, int v, int w) {
    edges_[u].push_back({v, w});
  }

  int ProfessorFord(int start, int finish, int max_steps) {
    if (start == finish) {
      return 0;
    }
    prev_[start] = 0;
    active_.clear();
    active_.push_back(start);
    is_active_[start] = true;
    int min_cost = kMaxInt;
    for (int step = 0; step < max_steps; ++step) {
      std::fill(curr_.begin(), curr_.end(), kMaxInt);
      std::vector<int> new_active;
      for (int u : active_) {
        int current_cost = prev_[u];
        for (Edge& edge : edges_[u]) {
          int new_cost = current_cost + edge.weight;
          if (new_cost < curr_[edge.to]) {
            curr_[edge.to] = new_cost;
            if (!is_active_[edge.to]) {
              new_active.push_back(edge.to);
              is_active_[edge.to] = true;
            }
          }
        }
      }
      if (curr_[finish] < min_cost) {
        min_cost = curr_[finish];
      }
      prev_.swap(curr_);
      for (int u : active_) {
        is_active_[u] = false;
      }
      active_.swap(new_active);
    }
    if (min_cost == kMaxInt) {
      return -1;
    }
    return min_cost;
  }
};

int main() {
  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);
  int n = 0;
  int m = 0;
  int k = 0;
  int s = 0;
  int f = 0;
  std::cin >> n >> m >> k >> s >> f;
  Graph graph(n);
  for (int i = 0; i < m; ++i) {
    int current = 0;
    int v = 0;
    int w = 0;
    std::cin >> current >> v >> w;
    graph.Insert(current - 1, v - 1, w);
  }
  std::cout << graph.ProfessorFord(s - 1, f - 1, k) << '\n';
  return 0;
}
