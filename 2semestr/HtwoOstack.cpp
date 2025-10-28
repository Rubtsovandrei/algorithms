#include <iostream>
#include <vector>
#include <queue>

void BFS(int64_t start_x, int64_t start_y, const std::vector<std::vector<int64_t>>& grid,
         std::vector<std::vector<bool>>& used, int64_t height, bool& lower) {
  std::queue<std::pair<int64_t, int64_t>> queue;
  queue.emplace(start_x, start_y);
  used[start_x][start_y] = true;
  const std::vector<std::pair<int64_t, int64_t>> directions = {{-1, 0}, {1, 0}, {0, -1}, {0, 1}};
  while (!queue.empty()) {
    int64_t x = queue.front().first;
    int64_t y = queue.front().second;
    queue.pop();
    for (const auto& dir : directions) {
      int64_t new_x = x + dir.first;
      int64_t new_y = y + dir.second;
      if (new_x >= 0 && new_x < static_cast<int64_t>(grid.size()) && new_y >= 0 &&
          new_y < static_cast<int64_t>(grid[0].size())) {
        if (grid[new_x][new_y] < height) {
          lower = true;
        }
        if (!used[new_x][new_y] && grid[new_x][new_y] == height) {
          used[new_x][new_y] = true;
          queue.emplace(new_x, new_y);
        }
      }
    }
  }
}

int main() {
  int64_t n = 0;
  int64_t m = 0;
  std::cin >> n >> m;
  std::vector<std::vector<int64_t>> grid(n, std::vector<int64_t>(m));
  for (int64_t i = 0; i < n; ++i) {
    for (int64_t j = 0; j < m; ++j) {
      std::cin >> grid[i][j];
    }
  }
  std::vector<std::vector<bool>> used(n, std::vector<bool>(m, false));
  int64_t counter = 0;
  for (int64_t i = 0; i < n; ++i) {
    for (int64_t j = 0; j < m; ++j) {
      if (!used[i][j]) {
        bool lower = false;
        BFS(i, j, grid, used, grid[i][j], lower);
        if (!lower) {
          counter++;
        }
      }
    }
  }
  std::cout << counter << "\n";
  return 0;
}
