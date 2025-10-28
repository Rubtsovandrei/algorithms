#include <iostream>
#include <vector>
#include <queue>
#include <limits>

struct Edge {
  int to;
  int capacity;
  int rev;
};

class Graph {
 private:
  int size_;
  std::vector<std::vector<Edge>> graph_;
  std::vector<int> level_;
  std::vector<int> ptr_;

  bool BFS(int start, int t) {
    level_.assign(size_, -1);
    level_[start] = 0;
    std::queue<int> queue;
    queue.push(start);
    while (!queue.empty()) {
      int u = queue.front();
      queue.pop();
      for (const Edge& edge : graph_[u]) {
        if (edge.capacity > 0 && level_[edge.to] == -1) {
          level_[edge.to] = level_[u] + 1;
          queue.push(edge.to);
          if (edge.to == t) {
            return true;
          }
        }
      }
    }
    return level_[t] != -1;
  }

  int DFS(int u, int t, int flow) {
    if (u == t || flow == 0) {
      return flow;
    }
    for (int& i = ptr_[u]; i < static_cast<int>(graph_[u].size()); ++i) {
      Edge& edge = graph_[u][i];
      if (edge.capacity > 0 && level_[edge.to] == level_[u] + 1) {
        int min_flow = std::min(flow, edge.capacity);
        int pushed = DFS(edge.to, t, min_flow);
        if (pushed > 0) {
          edge.capacity -= pushed;
          graph_[edge.to][edge.rev].capacity += pushed;
          return pushed;
        }
      }
    }
    return 0;
  }

 public:
  explicit Graph(int n) : size_(n), graph_(n) {
  }

  void Insert(int u, int v, int capacity) {
    graph_[u].push_back({v, capacity, static_cast<int>(graph_[v].size())});
    graph_[v].push_back({u, 0, static_cast<int>(graph_[u].size())});
  }

  int Dinits(int start, int t) {
    int total_flow = 0;
    while (BFS(start, t)) {
      ptr_.assign(size_, 0);
      int pushed = DFS(start, t, std::numeric_limits<int>::max());
      while (pushed > 0) {
        total_flow += pushed;
        pushed = DFS(start, t, std::numeric_limits<int>::max());
      }
    }
    return total_flow;
  }
};

int main() {
  int n = 0;
  int m = 0;
  std::cin >> n >> m;
  std::vector<std::string> grid(n);
  for (int i = 0; i < n; ++i) {
    std::cin >> grid[i];
  }
  int sum_even = 0;
  int sum_odd = 0;
  int elements = 0;
  for (int i = 0; i < n; ++i) {
    for (int j = 0; j < m; ++j) {
      char c = grid[i][j];
      if (c == '.') {
        continue;
      }
      ++elements;
      int val = 0;
      if (c == 'H') {
        val = 1;
      } else if (c == 'O') {
        val = 2;
      } else if (c == 'N') {
        val = 3;
      } else {
        val = 4;
      }
      if ((i + j) % 2 == 0) {
        sum_even += val;
      } else {
        sum_odd += val;
      }
    }
  }
  if (elements == 0 || sum_even != sum_odd) {
    std::cout << "Invalid" << '\n';
    return 0;
  }
  int total_nodes = n * m + 2;
  int source = 0;
  int sink = n * m + 1;
  Graph graph(total_nodes);
  const int dx[] = {-1, 1, 0, 0};
  const int dy[] = {0, 0, -1, 1};
  for (int i = 0; i < n; ++i) {
    for (int j = 0; j < m; ++j) {
      char c = grid[i][j];
      if (c == '.') {
        continue;
      }
      int node = i * m + j + 1;
      if ((i + j) % 2 == 0) {
        if (c == 'H') {
          graph.Insert(source, node, 1);
        } else if (c == 'O') {
          graph.Insert(source, node, 2);
        } else if (c == 'N') {
          graph.Insert(source, node, 3);
        } else {
          graph.Insert(source, node, 4);
        }
        for (int d = 0; d < 4; ++d) {
          int ni = i + dx[d];
          int nj = j + dy[d];
          if (ni >= 0 && ni < n && nj >= 0 && nj < m && grid[ni][nj] != '.') {
            int neighbor_node = ni * m + nj + 1;
            graph.Insert(node, neighbor_node, 1);
          }
        }
      } else {
        graph.Insert(node, sink, (c == 'H') ? 1 : (c == 'O') ? 2 : (c == 'N') ? 3 : 4);
      }
    }
  }
  int max_flow = graph.Dinits(source, sink);
  if (max_flow == sum_even) {
    std::cout << "Valid" << '\n';
  } else {
    std::cout << "Invalid" << '\n';
  }
  return 0;
}
