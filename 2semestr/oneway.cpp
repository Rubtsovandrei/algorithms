#include <iostream>
#include <vector>
#include <algorithm>
#include <unordered_set>

enum Colors { W, G, B };

class Graph {
 private:
  std::vector<std::vector<std::pair<int64_t, int64_t>>> graph_;
  std::vector<Colors> used_;
  std::vector<int64_t> time_in_;
  std::vector<int64_t> time_out_;
  int64_t time_;

 public:
  explicit Graph(size_t size) : graph_(size), used_(size, W), time_in_(size), time_out_(size), time_(0) {
  }

  void Insert(int64_t first, int64_t second, int64_t num) {
    graph_[first - 1].emplace_back(second - 1, num);
    graph_[second - 1].emplace_back(first - 1, num);
  }

  void DFS(int64_t first, int64_t parent, std::unordered_set<int64_t>& bridges) {
    used_[first] = G;
    time_in_[first] = time_;
    time_out_[first] = time_;
    ++time_;
    for (const auto& current : graph_[first]) {
      if (current.first == parent) {
        continue;
      }
      if (used_[current.first] == W) {
        DFS(current.first, first, bridges);
        time_out_[first] = std::min(time_out_[first], time_out_[current.first]);
        if (time_out_[current.first] > time_in_[first]) {
          bridges.insert(current.second);
        }
      } else {
        time_out_[first] = std::min(time_out_[first], time_in_[current.first]);
      }
    }
    used_[first] = B;
  }

  Colors GetColor(int64_t first) const {
    return used_[first];
  }
};

int main() {
  int64_t n = 0;
  int64_t m = 0;
  std::cin >> n >> m;
  Graph graph(n);
  for (int64_t i = 1; i <= m; ++i) {
    int64_t first = 0;
    int64_t second = 0;
    std::cin >> first >> second;
    graph.Insert(first, second, i);
  }
  std::unordered_set<int64_t> bridges;
  for (int64_t i = 0; i < n; ++i) {
    if (graph.GetColor(i) == W) {
      graph.DFS(i, -1, bridges);
    }
  }
  std::vector<int64_t> bridges_vec(bridges.begin(), bridges.end());
  std::sort(bridges_vec.begin(), bridges_vec.end());
  std::cout << bridges_vec.size() << '\n';
  for (size_t i = 0; i < bridges_vec.size(); ++i) {
    std::cout << bridges_vec[i] << ' ';
  }
  std::cout << '\n';
  return 0;
}