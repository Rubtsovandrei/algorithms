#include <iostream>
#include <vector>
#include <queue>

void BFS(std::vector<std::vector<int64_t>>& dist, std::queue<std::pair<int64_t, int64_t>>& queue, int64_t n,
         int64_t m) {
  const int64_t dirs_x[4] = {-1, 1, 0, 0};
  const int64_t dirs_y[4] = {0, 0, -1, 1};
  while (!queue.empty()) {
    int64_t x = queue.front().first;
    int64_t y = queue.front().second;
    queue.pop();
    for (int64_t k = 0; k < 4; ++k) {
      int64_t next_x = x + dirs_x[k];
      int64_t next_y = y + dirs_y[k];
      if (next_x >= 0 && next_x < n && next_y >= 0 && next_y < m && dist[next_x][next_y] == -1) {
        dist[next_x][next_y] = dist[x][y] + 1;
        queue.emplace(next_x, next_y);
      }
    }
  }
}

int main() {
  int64_t n = 0;
  int64_t m = 0;
  std::cin >> n >> m;
  std::vector<std::vector<int64_t>> grid(n, std::vector<int64_t>(m));
  std::vector<std::vector<int64_t>> dist(n, std::vector<int64_t>(m, -1));
  std::queue<std::pair<int64_t, int64_t>> queue;
  for (int64_t i = 0; i < n; ++i) {
    for (int64_t j = 0; j < m; ++j) {
      std::cin >> grid[i][j];
      if (grid[i][j] == 1) {
        dist[i][j] = 0;
        queue.emplace(i, j);
      }
    }
  }
  BFS(dist, queue, n, m);
  for (const auto& row : dist) {
    for (int64_t val : row) {
      std::cout << val << " ";
    }
    std::cout << "\n";
  }
  return 0;
}
