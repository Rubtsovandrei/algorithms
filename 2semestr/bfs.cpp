#include <iostream>
#include <vector>
#include <algorithm>
#include <unordered_set>

enum Colors {
  W, G, B
};

class Graph {
 private:
  std::vector<std::vector<int64_t>> graph_;
  std::vector<Colors> used_;


  }

 public:
  Graph(size_t size): graph_(size), used_(size), time_in_(size), time_out_(size), time_(0) {
  }

  void Insert(int64_t first, int64_t second) {
    graph_[first - 1].push_back(second - 1);
    graph_[second - 1].push_back(first - 1);
  }
};