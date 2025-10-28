#include <iostream>
#include <vector>
#include <string>
#include <queue>
#include <unordered_map>
#include <algorithm>

struct State {
  std::string state;
  int moves;
  int dist;
  std::string path;

  State(const std::string& s, int m, int d, const std::string& p) : state(s), moves(m), dist(d), path(p) {
  }
};

struct CompareState {
  bool operator()(const State& a, const State& b) {
    return (a.moves + a.dist) > (b.moves + b.dist);
  }
};

int CountDist(const std::string& state) {
  int sum = 0;
  for (int i = 0; i < 9; ++i) {
    if (state[i] == '0') {
      int target_row = 2;
      int target_col = 2;
      int current_row = i / 3;
      int current_col = i % 3;
      sum += std::abs(target_row - current_row) + std::abs(target_col - current_col);
      continue;
    }
    int num = static_cast<int>(state[i] - '0');
    int target_row = (num - 1) / 3;
    int target_col = (num - 1) % 3;
    int current_row = i / 3;
    int current_col = i % 3;
    sum += std::abs(target_row - current_row) + std::abs(target_col - current_col);
  }
  return sum;
}

std::vector<std::pair<std::string, char>> NextState(const std::string& state) {
  std::vector<std::pair<std::string, char>> next;
  int pos = static_cast<int>(state.find('0'));
  int row = pos / 3;
  int col = pos % 3;
  if (row > 0) {
    std::string new_state = state;
    std::swap(new_state[pos], new_state[pos - 3]);
    next.emplace_back(new_state, 'U');
  }
  if (row < 2) {
    std::string new_state = state;
    std::swap(new_state[pos], new_state[pos + 3]);
    next.emplace_back(new_state, 'D');
  }
  if (col > 0) {
    std::string new_state = state;
    std::swap(new_state[pos], new_state[pos - 1]);
    next.emplace_back(new_state, 'L');
  }
  if (col < 2) {
    std::string new_state = state;
    std::swap(new_state[pos], new_state[pos + 1]);
    next.emplace_back(new_state, 'R');
  }
  return next;
}

bool Solvable(const std::string& state) {
  std::vector<int> arr;
  for (char c : state) {
    if (c != '0') {
      arr.push_back(c - '0');
    }
  }
  int inv_count = 0;
  for (size_t i = 0; i < arr.size(); ++i) {
    for (size_t j = i + 1; j < arr.size(); ++j) {
      if (arr[i] > arr[j]) {
        ++inv_count;
      }
    }
  }
  return (inv_count % 2) == 0;
}

std::string ASuperStar(const std::string& initial) {
  std::string goal = "123456780";
  if (initial == goal) {
    return "";
  }
  std::priority_queue<State, std::vector<State>, CompareState> queue;
  std::unordered_map<std::string, int> visited;
  int dist = CountDist(initial);
  queue.emplace(initial, 0, dist, "");
  visited[initial] = 0;
  while (!queue.empty()) {
    State current = queue.top();
    queue.pop();
    if (current.moves > visited[current.state]) {
      continue;
    }
    if (current.state == goal) {
      return current.path;
    }
    auto next_states = NextState(current.state);
    for (const auto& next : next_states) {
      std::string new_state = next.first;
      char move = next.second;
      int new_moves = current.moves + 1;
      auto it = visited.find(new_state);
      if (it == visited.end() || new_moves < it->second) {
        int new_dist = CountDist(new_state);
        std::string new_path = current.path + move;
        queue.emplace(new_state, new_moves, new_dist, new_path);
        visited[new_state] = new_moves;
      }
    }
  }
  return "";
}

int main() {
  std::string initial;
  for (int i = 0; i < 3; ++i) {
    for (int j = 0; j < 3; ++j) {
      std::string num;
      std::cin >> num;
      initial += num;
    }
  }
  if (!Solvable(initial)) {
    std::cout << -1 << '\n';
    return 0;
  }
  std::string path = ASuperStar(initial);
  std::cout << path.length() << '\n';
  std::cout << path << '\n';
  return 0;
}
