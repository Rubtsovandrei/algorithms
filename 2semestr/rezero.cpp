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

int64_t CalcXSquare(const std::vector<int64_t>& a, const std::vector<int64_t>& b, int64_t target_sq) {
  int64_t coef_a = 0;
  int64_t coef_b = 0;
  int64_t coef_c = 0;
  for (size_t i = 1; i < a.size(); ++i) {
    coef_a += a[i] * a[i];
    coef_b += 2 * a[i] * b[i];
    coef_c += b[i] * b[i];
  }
  coef_c -= target_sq;
  int64_t discriminant = coef_b * coef_b - 4 * coef_a * coef_c;
  auto sqrt_disc = static_cast<int64_t>(std::sqrt(discriminant));
  int64_t x1 = (-coef_b + sqrt_disc) / (2 * coef_a);
  int64_t x2 = (-coef_b - sqrt_disc) / (2 * coef_a);
  for (int64_t x : {x1, x2}) {
    bool valid = true;
    for (size_t i = 1; i < a.size(); ++i) {
      int64_t val = a[i] * x + b[i];
      if (val < 1 || val >= static_cast<int64_t>(a.size())) {
        valid = false;
        break;
      }
    }
    if (valid) {
      return x;
    }
  }
  return x1;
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
  const int64_t total_sq_sum = n * (n + 1) * (2 * n + 1) / 6;
  BFSResult res = BFS(n, graph);
  int64_t x = res.x_val;
  if (!res.x_def) {
    int64_t sum_a = 0;
    for (int64_t i = 1; i <= n; ++i) {
      sum_a += res.a[i];
    }
    if (sum_a != 0) {
      x = CalcX(res.a, res.b, total_sum);
    } else {
      x = CalcXSquare(res.a, res.b, total_sq_sum);
    }
  }
  for (int64_t i = 1; i <= n; ++i) {
    std::cout << res.a[i] * x + res.b[i] << " ";
  }
  std::cout << "\n";
  return 0;
}
