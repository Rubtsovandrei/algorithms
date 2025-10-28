#include <iostream>
#include <vector>
#include <limits>
#include <algorithm>

const int64_t kMaxInt = std::numeric_limits<int64_t>::max();

struct Teleport {
  int64_t from;
  int64_t s;
  int64_t to;
  int64_t t;
};

class Graph {
 private:
  int64_t size_;
  std::vector<std::vector<Teleport>> graph_;

 public:
  explicit Graph(int64_t n) : size_(n), graph_(n) {
  }

  void Insert(int64_t from, int64_t s, int64_t to, int64_t t) {
    graph_[from].push_back({from, s, to, t});
  }

  int64_t BellmanFord(int64_t start, int64_t finish) {
    std::vector<int64_t> time(size_, kMaxInt);
    time[start] = 0;
    std::vector<Teleport> edges;
    for (int64_t from = 0; from < size_; ++from) {
      for (const auto& tp : graph_[from]) {
        edges.push_back(tp);
      }
    }
    std::sort(edges.begin(), edges.end(), [](const Teleport& a, const Teleport& b) { return a.s > b.s; });
    bool updated = false;
    for (int64_t i = 0; i < size_; ++i) {
      updated = false;
      for (const Teleport& tp : edges) {
        if (time[tp.from] != kMaxInt && time[tp.from] <= tp.s && time[tp.to] > tp.t) {
          time[tp.to] = tp.t;
          updated = true;
        }
      }
      if (!updated) {
        break;
      }
    }
    return time[finish];
  }
};

int main() {
  int64_t n = 0;
  int64_t a = 0;
  int64_t b = 0;
  int64_t k = 0;
  std::cin >> n >> a >> b >> k;
  Graph graph(n);
  for (int64_t i = 0; i < k; ++i) {
    int64_t from = 0;
    int64_t s = 0;
    int64_t to = 0;
    int64_t t = 0;
    std::cin >> from >> s >> to >> t;
    graph.Insert(from - 1, s, to - 1, t);
  }
  std::cout << graph.BellmanFord(a - 1, b - 1) << '\n';
  return 0;
}
