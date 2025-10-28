#include <iostream>
#include <vector>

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

  ~Point() = default;
};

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

bool Polygonize(const std::vector<Point>& vertexes) {
  size_t n = vertexes.size();
  int64_t sign = 0;
  for (size_t i = 2; i <= n; ++i) {
    Vector previous = Vector(vertexes[(i - 1) % n], vertexes[i % n]);
    Vector current = Vector(vertexes[i % n], vertexes[(i + 1) % n]);
    int64_t cross = Cross(previous, current);
    if (cross == 0) {
      continue;
    }
    if (sign == 0) {
      if (cross > 0) {
        sign = 1;
      } else {
        sign = -1;
      }
    } else if (cross * sign < 0) {
      return false;
    }
  }
  return true;
}

int main() {
  size_t n = 0;
  int64_t x = 0;
  int64_t y = 0;
  std::cin >> n;
  std::vector<Point> points(n);
  for (size_t i = 0; i < n; ++i) {
    std::cin >> x >> y;
    points[i] = Point(x, y);
  }
  if (Polygonize(points)) {
    std::cout << "YES" << '\n';
  } else {
    std::cout << "NO" << '\n';
  }
}