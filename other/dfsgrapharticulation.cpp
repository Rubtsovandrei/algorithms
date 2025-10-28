#include <iostream>
#include <vector>
#include <algorithm>
#include <unordered_set>

enum Colors {
  W, G, B
};

class Graph {
 private:
  std::vector<std::vector<int64_t>> graph_;
  std::vector<Colors> used_;
  std::vector<int64_t> time_in_;
  std::vector<int64_t> time_out_;
  int64_t time_;

  void DFS(int64_t point, int64_t parent, std::unordered_set<int64_t>& answer, bool root) {
    used_[point] = G;
    ++time_;
    time_in_[point] = time_;
    time_out_[point] = time_;
    int64_t childs_count = 0;
    for (size_t i = 0; i < graph_[point].size(); ++i) {
      if (graph_[point][i] == parent) {
        continue;
      }
      if (used_[graph_[point][i]] == G) {
        time_out_[point] = std::min(time_out_[point], time_in_[graph_[point][i]]);
      } else {
        DFS(graph_[point][i], point, answer, false);
        time_out_[point] = std::min(time_out_[point], time_out_[graph_[point][i]]);
        ++childs_count;
        if (!root && time_in_[point] <= time_out_[graph_[point][i]]) {
          answer.insert(point);
        }
      }
    }
    if (root && childs_count > 1) {
      answer.insert(point);
    }
    used_[point] = B;
  }

 public:
  Graph(size_t size): graph_(size), used_(size), time_in_(size), time_out_(size), time_(0) {
  }

  void Insert(int64_t first, int64_t second) {
    graph_[first - 1].push_back(second - 1);
    graph_[second - 1].push_back(first - 1);
  }

  std::unordered_set<int64_t> ArticulationSearch() {
    std::unordered_set<int64_t> answer;
    DFS(0, -1, answer, true);
    return answer;
  }
};

int main() {
  size_t n = 0;
  size_t e = 0;
  std::cin >> n >> e;
  Graph graph(n);
  for (size_t i = 0; i < e; ++i) {
    int64_t first = 0;
    int64_t second = 0;
    std::cin >> first >> second;
    graph.Insert(first, second);
  }
  auto answer = graph.ArticulationSearch();
  std::cout << answer.size() << '\n';
  for (const auto& i : answer) {
    std::cout << i + 1 << '\n';
  }
  return 0;
}