#include <iostream>
#include <vector>
#include <stack>
#include <algorithm>

class Graph {
  int64_t size_;
  std::vector<std::vector<int64_t>> graph_;
  std::vector<int64_t> check_in_;
  std::vector<int64_t> check_out_;

 public:
  explicit Graph(int64_t size) : size_(size), graph_(size), check_in_(size, 0), check_out_(size, 0) {
  }

  void Insert(int64_t u, int64_t v) {
    graph_[u].push_back(v);
    check_out_[u]++;
    check_in_[v]++;
  }

  std::vector<int64_t> Euler() {
    if (!EulerPathing()) {
      return {};
    }
    std::vector<int64_t> cycle = BusRoute();
    if (!ValidCycle(cycle)) {
      return {};
    }
    return cycle;
  }

 private:
  bool EulerPathing() {
    for (int64_t i = 0; i < size_; ++i) {
      if (check_in_[i] != check_out_[i]) {
        return false;
      }
    }
    return true;
  }

  std::vector<int64_t> BusRoute() {
    int64_t start = -1;
    for (int64_t i = 0; i < size_; ++i) {
      if (check_out_[i] > 0) {
        start = i;
        break;
      }
    }
    if (start == -1) {
      return {};
    }
    std::stack<int64_t> stack;
    std::vector<int64_t> cycle;
    std::vector<size_t> check(size_, 0);
    stack.push(start);
    while (!stack.empty()) {
      int64_t current = stack.top();
      if (check[current] < graph_[current].size()) {
        int64_t vert = graph_[current][check[current]++];
        stack.push(vert);
      } else {
        cycle.push_back(current);
        stack.pop();
      }
    }
    std::reverse(cycle.begin(), cycle.end());
    return cycle;
  }

  bool ValidCycle(const std::vector<int64_t>& cycle) {
    int64_t total = 0;
    for (int64_t cnt : check_out_) {
      total += cnt;
    }
    return static_cast<int64_t>(cycle.size()) == total + 1;
  }
};

int main() {
  int64_t n = 0;
  int64_t m = 0;
  std::cin >> n >> m;
  Graph graph(m);
  for (int64_t i = 0; i < n; ++i) {
    int64_t k = 0;
    std::cin >> k;
    std::vector<int64_t> bus_route(k + 1);
    for (int64_t j = 0; j < k + 1; ++j) {
      std::cin >> bus_route[j];
      --bus_route[j];
    }
    for (int64_t j = 0; j < k; ++j) {
      graph.Insert(bus_route[j], bus_route[j + 1]);
    }
  }
  std::vector<int64_t> cycle = graph.Euler();
  std::cout << cycle.size() << " ";
  for (size_t i = 0; i < cycle.size(); ++i) {
    std::cout << cycle[i] + 1 << " ";
  }
  std::cout << '\n';
  return 0;
}
