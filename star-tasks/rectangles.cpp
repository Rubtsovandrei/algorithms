#include <iostream>
#include <vector>
#include <algorithm>

struct Interval {
  int64_t first;
  int64_t second;

  explicit Interval(int64_t first, int64_t second) : first(first), second(second) {
  }

  Interval() = default;

  bool operator<(const Interval& other) const {
    return first < other.first || (first == other.first && second < other.second);
  }

  bool operator==(const Interval& other) const {
    return first == other.first && second == other.second;
  }
};

struct RectY {
  int64_t x;
  bool is_left;
  int64_t y1;
  int64_t y2;

  explicit RectY(int64_t x, int64_t is_left, int64_t y1, int64_t y2) : x(x), is_left(is_left), y1(y1), y2(y2) {
  }

  RectY() = default;

  bool operator<(const RectY& other) const {
    return x < other.x;
  }
};

struct Rectangle {
  int64_t x1;
  int64_t y1;
  int64_t x2;
  int64_t y2;

  explicit Rectangle(int64_t x1, int64_t y1, int64_t x2, int64_t y2) : x1(x1), y1(y1), x2(x2), y2(y2) {
  }

  Rectangle() = default;
};

int64_t UniteRects(const std::vector<Rectangle>& rectangles) {
  std::vector<RectY> y_edges;
  for (const Rectangle& rect : rectangles) {
    y_edges.emplace_back(rect.x1, true, rect.y1, rect.y2);
    y_edges.emplace_back(rect.x2, false, rect.y1, rect.y2);
  }
  std::sort(y_edges.begin(), y_edges.end());
  std::vector<Interval> intervals;
  int64_t area = 0;
  int64_t previous = 0;
  for (const RectY& y_edge : y_edges) {
    if (!intervals.empty()) {
      std::sort(intervals.begin(), intervals.end());
      int64_t len = 0;
      int64_t cur_left = -1;
      int64_t cur_right = -1;
      for (const Interval& interval : intervals) {
        if (interval.first > cur_right) {
          len += cur_right - cur_left;
          cur_left = interval.first;
          cur_right = interval.second;
        } else {
          cur_right = std::max(cur_right, interval.second);
        }
      }
      len += cur_right - cur_left;
      area += len * (y_edge.x - previous);
    }
    if (y_edge.is_left) {
      intervals.emplace_back(y_edge.y1, y_edge.y2);
    } else {
      auto finded = std::find(intervals.begin(), intervals.end(), Interval(y_edge.y1, y_edge.y2));
      if (finded != intervals.end()) {
        intervals.erase(finded);
      }
    }
    previous = y_edge.x;
  }
  return area;
}

int main() {
  size_t n = 0;
  std::cin >> n;
  std::vector<Rectangle> rectangles(n);
  for (size_t i = 0; i < n; ++i) {
    int64_t x1 = 0;
    int64_t y1 = 0;
    int64_t x2 = 0;
    int64_t y2 = 0;
    std::cin >> x1 >> y1 >> x2 >> y2;
    rectangles[i] = Rectangle(x1, y1, x2, y2);
  }
  int64_t area = UniteRects(rectangles);
  std::cout << area << '\n';
  return 0;
}