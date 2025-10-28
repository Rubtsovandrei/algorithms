#include <iostream>
#include <vector>
#include <algorithm>

enum Color { W, G, B };

class Graph {
 private:
  std::vector<std::vector<int64_t>> graph_;
  std::vector<Color> used_;
  std::vector<int64_t> time_in_;
  std::vector<int64_t> time_out_;
  std::vector<int64_t> sum_childs_;
  std::vector<int64_t> square_childs_;
  std::vector<bool> artic_;
  int64_t time_;
  int64_t size_;

  int64_t DFS(int64_t vertex, int64_t parent) {
    used_[vertex] = G;
    time_in_[vertex] = time_out_[vertex] = time_++;
    int64_t size = 1;
    sum_childs_[vertex] = 0;
    square_childs_[vertex] = 0;
    int64_t child_count = 0;
    for (int64_t cur : graph_[vertex]) {
      if (cur == parent) {
        continue;
      }
      if (used_[cur] == G) {
        time_out_[vertex] = std::min(time_out_[vertex], time_in_[cur]);
      } else if (used_[cur] == W) {
        int64_t child_size = DFS(cur, vertex);
        time_out_[vertex] = std::min(time_out_[vertex], time_out_[cur]);
        size += child_size;
        ++child_count;
        if (time_out_[cur] >= time_in_[vertex]) {
          sum_childs_[vertex] += child_size;
          square_childs_[vertex] += child_size * child_size;
          if (parent != -1) {
            artic_[vertex] = true;
          }
        }
      }
    }
    if (parent == -1) {
      artic_[vertex] = (child_count > 1);
    }
    used_[vertex] = B;
    return size;
  }

 public:
  explicit Graph(int64_t size)
      : graph_(size)
      , used_(size, W)
      , time_in_(size)
      , time_out_(size)
      , sum_childs_(size, 0)
      , square_childs_(size, 0)
      , artic_(size, false)
      , time_(0)
      , size_(size) {
  }

  void Insert(int64_t from, int64_t to) {
    graph_[from].push_back(to);
    graph_[to].push_back(from);
  }

  std::vector<int64_t> ArticCalc() {
    for (int64_t i = 0; i < size_; ++i) {
      if (used_[i] == W) {
        DFS(i, -1);
      }
    }
    std::vector<int64_t> answer(size_, 0);
    for (int64_t cur = 0; cur < size_; ++cur) {
      if (artic_[cur]) {
        int64_t sum_children = sum_childs_[cur];
        int64_t childs_square = square_childs_[cur];
        int64_t parent_size = (size_ - 1) - sum_children;
        int64_t sum_pairs = sum_children * parent_size;
        sum_pairs += (sum_children * sum_children - childs_square) / 2;
        answer[cur] = sum_pairs + (size_ - 1);
      } else {
        answer[cur] = size_ - 1;
      }
    }
    return answer;
  }
};

int main() {
  int64_t v = 0;
  int64_t e = 0;
  std::cin >> v >> e;
  Graph graph(v);
  for (int64_t i = 0; i < e; ++i) {
    int64_t from = 0;
    int64_t to = 0;
    std::cin >> from >> to;
    graph.Insert(from - 1, to - 1);
  }
  std::vector<int64_t> answer = graph.ArticCalc();
  for (int64_t ans : answer) {
    std::cout << ans << "\n";
  }
  return 0;
}
