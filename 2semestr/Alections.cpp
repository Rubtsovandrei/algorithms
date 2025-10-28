#include <algorithm>
#include <iostream>
#include <unordered_map>
#include <vector>
#include <limits>

const int kMaxInt = std::numeric_limits<int>::max();

struct EdgeHash {
  std::size_t operator()(const std::pair<int, int>& a) const noexcept {
    return static_cast<std::size_t>(a.first) * 1000003 + a.second;
  }
};

class Graph {
 private:
  int size_;
  std::vector<std::vector<int>> dist_;
  std::vector<std::vector<int>> parent_;
  std::unordered_map<std::pair<int, int>, int, EdgeHash> edge_map_;

 public:
  explicit Graph(int n) : size_(n), dist_(n, std::vector<int>(n, kMaxInt)), parent_(n, std::vector<int>(n, -1)) {
    for (int i = 0; i < n; ++i) {
      dist_[i][i] = 0;
    }
  }

  void Insert(int u, int v, int original_weight, int flight_num) {
    int inverted = -original_weight;
    if (inverted < dist_[u][v]) {
      dist_[u][v] = inverted;
      parent_[u][v] = v;
      edge_map_[{u, v}] = flight_num;
    }
  }

  void Floid() {
    for (int k = 0; k < size_; ++k) {
      for (int i = 0; i < size_; ++i) {
        for (int j = 0; j < size_; ++j) {
          if (dist_[i][k] != kMaxInt && dist_[k][j] != kMaxInt && dist_[i][j] > dist_[i][k] + dist_[k][j]) {
            dist_[i][j] = dist_[i][k] + dist_[k][j];
            parent_[i][j] = parent_[i][k];
          }
        }
      }
    }
  }

  bool InfCycle(const std::vector<int>& path) {
    for (size_t i = 0; i < path.size() - 1; ++i) {
      int u = path[i];
      int v = path[i + 1];
      for (int j = 0; j < size_; ++j) {
        if (dist_[j][j] < 0 && dist_[u][j] != kMaxInt && dist_[j][v] != kMaxInt) {
          return true;
        }
      }
    }
    return false;
  }

  std::vector<int> Path(int u, int v) {
    std::vector<int> result;
    while (u != v) {
      int next = parent_[u][v];
      result.push_back(edge_map_.at({u, next}));
      u = next;
    }
    return result;
  }
};

int main() {
  int n = 0;
  int m = 0;
  int k = 0;
  std::cin >> n >> m >> k;
  Graph graph(n);
  for (int i = 0; i < m; ++i) {
    int from = 0;
    int to = 0;
    int w = 0;
    std::cin >> from >> to >> w;
    graph.Insert(from - 1, to - 1, w, i + 1);
  }
  std::vector<int> lectures(k);
  for (int i = 0; i < k; ++i) {
    std::cin >> lectures[i];
    --lectures[i];
  }
  graph.Floid();
  if (graph.InfCycle(lectures)) {
    std::cout << "infinitely kind" << '\n';
  } else {
    std::vector<int> path;
    for (size_t i = 0; i < lectures.size() - 1; ++i) {
      auto result = graph.Path(lectures[i], lectures[i + 1]);
      path.insert(path.end(), result.begin(), result.end());
    }
    std::cout << path.size() << '\n';
    for (size_t i = 0; i < path.size(); ++i) {
      std::cout << path[i] << " ";
    }
    std::cout << '\n';
  }
  return 0;
}
