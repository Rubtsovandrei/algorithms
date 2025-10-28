#include <iostream>
#include <vector>
#include <algorithm>
#include <cstdint>

struct Edge {
  int64_t weight;
  int64_t u;
  int64_t v;

  bool operator<(const Edge& other) const {
    return weight < other.weight;
  }
};

class Graph {
 private:
  std::vector<int64_t> parent_;
  std::vector<int64_t> rank_;
  std::vector<int64_t> min_cost_;
  int64_t sum_edges_ = 0;
  int64_t sum_min_ = 0;

 public:
  explicit Graph(int64_t n, const std::vector<int64_t>& costs) : parent_(n), rank_(n, 1), min_cost_(n) {
    for (int64_t i = 0; i < n; ++i) {
      parent_[i] = i;
      min_cost_[i] = costs[i];
      sum_min_ += costs[i];
    }
  }

  int64_t Root(int64_t x) {
    if (parent_[x] != x) {
      parent_[x] = Root(parent_[x]);
    }
    return parent_[x];
  }

  void DSU(int64_t x, int64_t y, int64_t edge_cost) {
    int64_t root_x = Root(x);
    int64_t root_y = Root(y);
    if (root_x == root_y) {
      return;
    }
    int64_t cur_sum = min_cost_[root_x] + min_cost_[root_y];
    int64_t unit_min = std::min(min_cost_[root_x], min_cost_[root_y]);
    if (cur_sum <= edge_cost + unit_min) {
      return;
    }
    sum_edges_ += edge_cost;
    sum_min_ = sum_min_ - cur_sum + unit_min;
    if (rank_[root_x] < rank_[root_y]) {
      std::swap(root_x, root_y);
    }
    parent_[root_y] = root_x;
    min_cost_[root_x] = unit_min;
    if (rank_[root_x] == rank_[root_y]) {
      ++rank_[root_x];
    }
  }

  int64_t GetTotalCost() {
    return sum_edges_ + sum_min_;
  }
};

int main() {
  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);
  int64_t n = 0;
  std::cin >> n;
  std::vector<std::vector<int64_t>> matrix(n, std::vector<int64_t>(n));
  for (int64_t i = 0; i < n; ++i) {
    for (int64_t j = 0; j < n; ++j) {
      std::cin >> matrix[i][j];
    }
  }
  std::vector<int64_t> costs(n);
  for (int64_t i = 0; i < n; ++i) {
    std::cin >> costs[i];
  }
  std::vector<Edge> edges;
  for (int64_t i = 0; i < n; ++i) {
    for (int64_t j = i + 1; j < n; ++j) {
      edges.emplace_back(Edge{matrix[i][j], i, j});
    }
  }
  std::sort(edges.begin(), edges.end());
  Graph graph(n, costs);
  for (const auto& edge : edges) {
    graph.DSU(edge.u, edge.v, edge.weight);
  }
  std::cout << graph.GetTotalCost() << '\n';
  return 0;
}