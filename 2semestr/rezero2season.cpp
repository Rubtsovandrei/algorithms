#include <iostream>
#include <vector>
#include <queue>
#include <cmath>

struct Edge {
  int64_t vertex;
  int64_t sum;
};

struct BFSResult {
  std::vector<int64_t> a;
  std::vector<int64_t> b;
  bool x_def;
  int64_t x_val;
};

BFSResult BFS(int64_t n, const std::vector<std::vector<Edge>>& graph) {
  std::vector<int64_t> a(n + 1);
  std::vector<int64_t> b(n + 1);
  std::vector<bool> used(n + 1, false);
  std::queue<int64_t> queue;
  queue.push(1);
  used[1] = true;
  a[1] = 1;
  b[1] = 0;
  bool x_def = false;
  int64_t x_val = 0;
  while (!queue.empty()) {
    int64_t u = queue.front();
    queue.pop();
    for (const Edge& edge : graph[u]) {
      int64_t v = edge.vertex;
      int64_t s = edge.sum;
      if (!used[v]) {
        used[v] = true;
        a[v] = -a[u];
        b[v] = s - b[u];
        queue.push(v);
      } else {
        int64_t coef_a = a[u] + a[v];
        int64_t coef_b = b[u] + b[v] - s;
        if (coef_a != 0) {
          x_val = (-coef_b) / coef_a;
          x_def = true;
        }
      }
    }
  }
  return {a, b, x_def, x_val};
}

int64_t CalcX(const std::vector<int64_t>& a, const std::vector<int64_t>& b, int64_t target_sum) {
  int64_t sum_a = 0;
  int64_t sum_b = 0;
  for (size_t i = 1; i < a.size(); ++i) {
    sum_a += a[i];
    sum_b += b[i];
  }
  return (target_sum - sum_b) / sum_a;
}

int main() {
  int64_t n = 0;
  int64_t m = 0;
  std::cin >> n >> m;
  std::vector<std::vector<Edge>> graph(n + 1);
  for (int64_t i = 0; i < m; ++i) {
    int64_t u = 0;
    int64_t v = 0;
    int64_t sum = 0;
    std::cin >> u >> v >> sum;
    graph[u].push_back({v, sum});
    graph[v].push_back({u, sum});
  }
  const int64_t total_sum = n * (n + 1) / 2;
  BFSResult res = BFS(n, graph);
  int64_t x = res.x_val;
  if (!res.x_def) {
    x = CalcX(res.a, res.b, total_sum);
  }
  for (int64_t i = 1; i <= n; ++i) {
    std::cout << res.a[i] * x + res.b[i] << " ";
  }
  std::cout << "\n";
  return 0;
}
