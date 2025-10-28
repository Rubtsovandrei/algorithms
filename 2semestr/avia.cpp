#include <iostream>
#include <vector>
#include <algorithm>

const int64_t kMaxInt = 1e18;

struct Edge {
  int from;
  int to;
  int64_t price;
};

class Graph {
 private:
  int n_cities_;
  int max_st_;
  int start_;
  int end_;
  std::vector<std::vector<int64_t>> min_edges_;

 public:
  explicit Graph(int n, int k, int s, int f)
      : n_cities_(n), max_st_(k), start_(s), end_(f), min_edges_(n + 1, std::vector<int64_t>(n + 1, kMaxInt)) {
  }

  void Insert(int from, int to, int64_t pr) {
    if (pr < min_edges_[from][to]) {
      min_edges_[from][to] = pr;
    }
  }

  int64_t ProfessorFord() {
    std::vector<Edge> edges;
    for (int from = 1; from <= n_cities_; ++from) {
      for (int to = 1; to <= n_cities_; ++to) {
        if (min_edges_[from][to] != kMaxInt) {
          edges.push_back({from, to, min_edges_[from][to]});
        }
      }
    }
    std::vector<int64_t> prev(n_cities_ + 1, kMaxInt);
    prev[start_] = 0;
    int64_t answer = kMaxInt;
    if (start_ == end_) {
      answer = 0;
    }
    for (int step = 1; step <= max_st_; ++step) {
      std::vector<int64_t> curr = prev;
      for (const Edge& edge : edges) {
        if (prev[edge.from] != kMaxInt && curr[edge.to] > prev[edge.from] + edge.price) {
          curr[edge.to] = prev[edge.from] + edge.price;
        }
      }
      if (curr[end_] < answer) {
        answer = curr[end_];
      }
      prev.swap(curr);
    }
    if (answer == kMaxInt) {
      return -1;
    }
    return answer;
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
  Graph graph(n, k, s, f);
  for (int i = 0; i < m; ++i) {
    int u = 0;
    int v = 0;
    int64_t weight = 0;
    std::cin >> u >> v >> weight;
    graph.Insert(u, v, weight);
  }
  std::cout << graph.ProfessorFord() << '\n';
  return 0;
}
