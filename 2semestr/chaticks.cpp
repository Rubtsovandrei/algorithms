#include <iostream>
#include <vector>

class Graph {
 private:
  std::vector<std::vector<int64_t>> graph_;
  std::vector<bool> used_;

  void DFS(int64_t vertex, std::vector<int64_t>& chat) {
    used_[vertex] = true;
    chat.push_back(vertex);
    for (int64_t neighbor : graph_[vertex]) {
      if (!used_[neighbor]) {
        DFS(neighbor, chat);
      }
    }
  }

 public:
  explicit Graph(int64_t size) : graph_(size), used_(size, false) {
  }

  void Insert(int64_t u, int64_t v) {
    graph_[u].push_back(v);
    graph_[v].push_back(u);
  }

  std::vector<std::vector<int64_t>> Chatification() {
    std::vector<std::vector<int64_t>> chaticks;
    for (size_t i = 0; i < graph_.size(); ++i) {
      if (!used_[i]) {
        std::vector<int64_t> chat;
        DFS(static_cast<int64_t>(i), chat);
        chaticks.push_back(chat);
      }
    }
    return chaticks;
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
  std::vector<std::vector<int64_t>> chaticks = graph.Chatification();
  std::cout << chaticks.size() << '\n';
  for (const auto& chat : chaticks) {
    std::cout << chat.size() << '\n';
    for (int64_t student : chat) {
      std::cout << student + 1 << ' ';
    }
    std::cout << '\n';
  }
  return 0;
}
