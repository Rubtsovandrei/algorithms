#include <iostream>
#include <vector>
#include <algorithm>
#include <iomanip>

class Point {
 private:
  int64_t x_;
  int64_t y_;

 public:
  Point() : x_(0), y_(0) {
  }

  Point(const int64_t& x, const int64_t& y) : x_(x), y_(y) {
  }

  int64_t GetX() const {
    return x_;
  }

  int64_t GetY() const {
    return y_;
  }

  bool operator==(const Point& other) const {
    return x_ == other.GetX() && y_ == other.GetY();
  }

  ~Point() = default;
};

bool operator<(Point a, Point b) {
  return a.GetX() < b.GetX() || (a.GetX() == b.GetX() && a.GetY() < b.GetY());
}

class Vector {
 private:
  int64_t x_;
  int64_t y_;

 public:
  Vector() : x_(0), y_(0) {
  }

  Vector(const int64_t& x, const int64_t& y) : x_(x), y_(y) {
  }

  Vector(const Point& first_point, const Point& second_point)
      : x_(second_point.GetX() - first_point.GetX()), y_(second_point.GetY() - first_point.GetY()) {
  }

  int64_t GetX() const {
    return x_;
  }

  int64_t GetY() const {
    return y_;
  }

  int64_t LenSqr() const {
    return x_ * x_ + y_ * y_;
  }

  ~Vector() = default;
};

int64_t Scalar(const Vector& first_vec, const Vector& second_vec) {
  return (first_vec.GetX() * second_vec.GetX()) + (first_vec.GetY() * second_vec.GetY());
}

int64_t Cross(const Vector& first_vec, const Vector& second_vec) {
  return (first_vec.GetX() * second_vec.GetY()) - (first_vec.GetY() * second_vec.GetX());
}

std::vector<Point> GiftWrap(const std::vector<Point>& points) {
  std::vector<Point> shell;
  Point always = *std::min_element(points.begin(), points.end());
  Point current = always;
  while (shell.empty() || !(current == always)) {
    shell.push_back(current);
    Point next = points[0];
    for (size_t i = 0; i < points.size(); ++i) {
      Vector edge(current, next);
      Vector check(current, points[i]);
      if (Cross(edge, check) < 0 || (Cross(edge, check) == 0 && check.LenSqr() > edge.LenSqr())) {
        next = points[i];
      }
    }
    current = next;
  }
  return shell;
}

int main() {
  size_t n = 0;
  std::cin >> n;
  std::vector<Point> points(n);
  for (size_t i = 0; i < n; ++i) {
    int64_t x = 0;
    int64_t y = 0;
    std::cin >> x >> y;
    points[i] = Point(x, y);
  }
  std::vector<Point> shell = GiftWrap(points);
  size_t size = shell.size();
  std::cout << shell.size() << '\n';
  for (size_t i = 0; i < size; ++i) {
    std::cout << shell[(size - i) % size].GetX() << " " << shell[(size - i) % size].GetY() << '\n';
  }
  long double area = 0;
  for (size_t i = 1; i < shell.size() - 1; ++i) {
    Vector vec_a(shell[0], shell[i]);
    Vector vec_b(shell[0], shell[i + 1]);
    area += Cross(vec_a, vec_b);
  }
  area = std::abs(area) / 2;
  std::cout << std::fixed << std::setprecision(1) << area << '\n';
  return 0;
}
