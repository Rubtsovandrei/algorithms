#include <iostream>
#include <vector>
#include <string>
#include <unordered_set>
#include <queue>

class Graph {
 private:
  int64_t size_;
  std::vector<std::unordered_set<int64_t>> graph_;

 public:
  explicit Graph(int64_t n) : size_(n), graph_(n + 1) {
  }

  void Insert(int64_t u, int64_t v) {
    graph_[u].insert(v);
    graph_[v].insert(u);
  }

  bool Contents(int64_t u, int64_t v) const {
    return graph_[u].count(v) > 0;
  }

  bool Connected() {
    if (size_ == 0) {
      return true;
    }
    std::vector<bool> used(size_ + 1, false);
    std::queue<int64_t> queue;
    queue.push(1);
    used[1] = true;
    int64_t counter = 0;
    while (!queue.empty()) {
      int64_t vertex = queue.front();
      queue.pop();
      ++counter;
      for (int64_t v : graph_[vertex]) {
        if (!used[v]) {
          used[v] = true;
          queue.push(v);
        }
      }
    }
    return counter == size_;
  }
};

bool Right(const std::string& molecule, const std::vector<int64_t>& connections) {
  for (size_t i = 1; i < connections.size(); ++i) {
    char atom = molecule[i - 1];
    if (atom == 'H' && connections[i] != 1) {
      return false;
    }
    if (atom == 'C' && connections[i] != 4) {
      return false;
    }
  }
  return true;
}

int main() {
  int64_t n = 0;
  int64_t m = 0;
  std::cin >> n >> m;
  if (m != n - 1) {
    std::cout << "NO" << '\n';
    return 0;
  }
  std::string molecule;
  std::cin >> molecule;
  std::vector<int64_t> connections(n + 1, 0);
  Graph graph(n);
  bool valid = true;
  for (int64_t i = 0; i < m; ++i) {
    int64_t u = 0;
    int64_t v = 0;
    std::cin >> u >> v;
    if (molecule[u - 1] == 'H' && molecule[v - 1] == 'H') {
      valid = false;
      break;
    }
    graph.Insert(u, v);
    connections[u]++;
    connections[v]++;
  }
  if (!valid || !graph.Connected()) {
    std::cout << "NO" << '\n';
    return 0;
  }
  if (!Right(molecule, connections)) {
    std::cout << "NO" << '\n';
    return 0;
  }
  std::cout << "YES" << '\n';
  return 0;
}
