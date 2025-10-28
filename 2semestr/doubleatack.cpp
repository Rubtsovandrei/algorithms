#include <iostream>
#include <vector>
#include <algorithm>
#include <set>
#include <queue>

class Graph {
  int64_t size_;
  std::vector<std::vector<int64_t>> graph_;
  std::vector<std::pair<int64_t, int64_t>> bridges_;
  std::vector<int64_t> component_;
  std::vector<std::vector<int64_t>> bridge_tree_;
  std::vector<int64_t> time_in_;
  std::vector<int64_t> time_min_;
  std::vector<bool> used_;

  void DFS(int64_t vertex, int64_t parent, int64_t& time) {
    used_[vertex] = true;
    time_in_[vertex] = time_min_[vertex] = ++time;
    for (int64_t cur : graph_[vertex]) {
      if (cur == parent) {
        continue;
      }
      if (!used_[cur]) {
        DFS(cur, vertex, time);
        time_min_[vertex] = std::min(time_min_[vertex], time_min_[cur]);
        if (time_min_[cur] > time_in_[vertex]) {
          bridges_.emplace_back(vertex, cur);
        }
      } else {
        time_min_[vertex] = std::min(time_min_[vertex], time_in_[cur]);
      }
    }
  }

  void FindBridges() {
    int64_t time = 0;
    for (int64_t i = 0; i < size_; ++i) {
      if (!used_[i]) {
        DFS(i, -1, time);
      }
    }
  }

  void Components() {
    std::set<std::pair<int64_t, int64_t>> bridge_set;
    for (const auto& bridge : bridges_) {
      bridge_set.insert({bridge.first, bridge.second});
      bridge_set.insert({bridge.second, bridge.first});
    }
    int64_t comp_idx = 0;
    for (int64_t i = 0; i < size_; ++i) {
      if (component_[i] == -1) {
        std::queue<int64_t> queue;
        queue.push(i);
        component_[i] = comp_idx;
        while (!queue.empty()) {
          int64_t vertex = queue.front();
          queue.pop();
          for (int64_t cur : graph_[vertex]) {
            if (component_[cur] == -1 && !bridge_set.count({vertex, cur})) {
              component_[cur] = comp_idx;
              queue.push(cur);
            }
          }
        }
        ++comp_idx;
      }
    }
  }

  void BridgeTree() {
    std::set<std::pair<int64_t, int64_t>> added_edges;
    int64_t component_count = *std::max_element(component_.begin(), component_.end()) + 1;
    bridge_tree_.resize(component_count);
    for (const auto& bridge : bridges_) {
      int64_t u = bridge.first;
      int64_t v = bridge.second;
      int64_t comp_u = component_[u];
      int64_t comp_v = component_[v];
      if (comp_u != comp_v && !added_edges.count({comp_u, comp_v})) {
        bridge_tree_[comp_u].push_back(comp_v);
        bridge_tree_[comp_v].push_back(comp_u);
        added_edges.insert({comp_u, comp_v});
        added_edges.insert({comp_v, comp_u});
      }
    }
  }

 public:
  explicit Graph(int64_t size)
      : size_(size), graph_(size), component_(size, -1), time_in_(size, 0), time_min_(size, 0), used_(size, false) {
  }

  void Insert(int64_t u, int64_t v) {
    graph_[u].push_back(v);
    graph_[v].push_back(u);
  }

  int64_t DoubleAtack() {
    FindBridges();
    Components();
    int64_t component_count = *std::max_element(component_.begin(), component_.end()) + 1;
    if (component_count == 1) {
      return 0;
    }
    BridgeTree();
    int64_t leaves = 0;
    for (const auto& bridge_vec : bridge_tree_) {
      if (bridge_vec.size() == 1) {
        leaves++;
      }
    }
    return (leaves + 1) / 2;
  }
};

int main() {
  int64_t n = 0;
  int64_t m = 0;
  std::cin >> n >> m;
  Graph graph(n);
  for (int64_t i = 0; i < m; ++i) {
    int64_t u = 0;
    int64_t v = 0;
    std::cin >> u >> v;
    graph.Insert(u - 1, v - 1);
  }
  std::cout << graph.DoubleAtack() << '\n';
  return 0;
}
