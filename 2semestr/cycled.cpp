#include <iostream>
#include <vector>
#include <unordered_map>
#include <algorithm>

const int kMaxInt = 100000;

class Graph {
 private:
  int size_;
  std::vector<std::vector<int>> graph_;

 public:
  explicit Graph(int n) : size_(n), graph_(n, std::vector<int>(n, kMaxInt)) {
    for (int i = 0; i < n; ++i) {
      graph_[i][i] = 0;
    }
  }

  void Insert(int from, int to, int weight) {
    graph_[from][to] = weight;
  }

  void FindCycle(int start, const std::vector<std::vector<int>>& next, std::vector<int>& cycle) {
    if (next[start][start] != -1) {
      if (graph_[start][start] < 0) {
        cycle = {start, start};
        return;
      }
    }
    std::vector<int> path;
    std::unordered_map<int, int> visited;
    int current = start;
    while (true) {
      if (visited.count(current)) {
        int pos = visited[current];
        cycle.assign(path.begin() + pos, path.end());
        cycle.push_back(current);
        return;
      }
      visited[current] = static_cast<int>(path.size());
      path.push_back(current);
      current = next[current][start];
      if (current == -1) {
        cycle.clear();
        return;
      }
    }
  }

  bool FloidCycle(std::vector<int>& cycle) {
    std::vector<std::vector<int>> dist = graph_;
    std::vector<std::vector<int>> next(size_, std::vector<int>(size_, -1));
    for (int i = 0; i < size_; ++i) {
      for (int j = 0; j < size_; ++j) {
        if (graph_[i][j] != kMaxInt) {
          next[i][j] = j;
        }
      }
    }
    for (int k = 0; k < size_; ++k) {
      for (int i = 0; i < size_; ++i) {
        for (int j = 0; j < size_; ++j) {
          if (dist[i][k] != kMaxInt && dist[k][j] != kMaxInt && (dist[i][j] > dist[i][k] + dist[k][j])) {
            dist[i][j] = dist[i][k] + dist[k][j];
            next[i][j] = next[i][k];
          }
        }
      }
      for (int i = 0; i < size_; ++i) {
        if (dist[i][i] < 0) {
          FindCycle(i, next, cycle);
          if (!cycle.empty()) {
            return true;
          }
        }
      }
    }
    return false;
  }
};

int main() {
  int n = 0;
  std::cin >> n;
  Graph graph(n);
  for (int i = 0; i < n; ++i) {
    for (int j = 0; j < n; ++j) {
      int weight = 0;
      std::cin >> weight;
      if (weight != kMaxInt) {
        graph.Insert(i, j, weight);
      }
    }
  }
  std::vector<int> cycle;
  if (graph.FloidCycle(cycle)) {
    std::cout << "YES\n";
    std::cout << cycle.size() << "\n";
    for (size_t i = 0; i < cycle.size(); ++i) {
      std::cout << cycle[i] + 1 << " ";
    }
    std::cout << "\n";
  } else {
    std::cout << "NO\n";
  }
  return 0;
}
