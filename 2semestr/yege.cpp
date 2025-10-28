#include <iostream>
#include <queue>
#include <unordered_map>
#include <vector>
#include <algorithm>
#include <string>

std::vector<std::string> Neighbours(const std::string& current) {
  std::vector<std::string> answer;
  if (current[0] < '9') {
    std::string next = static_cast<char>(current[0] + 1) + current.substr(1, 3);
    answer.push_back(next);
  }
  if (current[3] > '1') {
    std::string next = current.substr(0, 3) + static_cast<char>(current[3] - 1);
    answer.push_back(next);
  }
  std::string shift_right;
  shift_right += current[3];
  shift_right += current[0];
  shift_right += current[1];
  shift_right += current[2];
  answer.push_back(shift_right);
  std::string shift_left;
  shift_left += current[1];
  shift_left += current[2];
  shift_left += current[3];
  shift_left += current[0];
  answer.push_back(shift_left);
  return answer;
}

std::vector<std::string> BFS(const std::string& start, const std::string& end) {
  std::unordered_map<std::string, std::string> parent;
  std::queue<std::string> queue;
  std::vector<std::string> path;
  parent[start] = "";
  queue.push(start);
  while (!queue.empty()) {
    std::string current = queue.front();
    queue.pop();
    if (current == end) {
      std::string cur = end;
      while (cur != start) {
        path.push_back(cur);
        cur = parent[cur];
      }
      path.push_back(start);
      reverse(path.begin(), path.end());
      break;
    }
    std::vector<std::string> neighbours = Neighbours(current);
    for (const std::string& number : neighbours) {
      if (parent.find(number) == parent.end()) {
        parent[number] = current;
        queue.push(number);
      }
    }
  }
  return path;
}

int main() {
  std::string begin_num;
  std::string end_num;
  std::cin >> begin_num >> end_num;
  if (begin_num == end_num) {
    std::cout << 0 << '\n';
    std::cout << begin_num << '\n';
  } else {
    std::vector<std::string> path = BFS(begin_num, end_num);
    std::cout << path.size() << '\n';
    for (const std::string& number : path) {
      std::cout << number << '\n';
    }
  }
  return 0;
}
