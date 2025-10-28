#include <iostream>
#include <string>
#include <vector>
#include <cmath>
#include "../ishape.hpp"
#include "../vector.hpp"
#include "../point.hpp"
#include "../line.hpp"
#include "../ray.hpp"
#include "../segment.hpp"
#include "../polygon.hpp"
#include "../circle.hpp"

namespace geometry {
  Point::Point() : x_(0), y_(0) {
  }

  Point::Point(const int64_t& x, const int64_t& y) : x_(x), y_(y) {
  }

  int64_t Point::GetX() const {
    return x_;
  }

  int64_t Point::GetY() const {
    return y_;
  }

  Point& Point::Move(const Vector& vec) {
    x_ += vec.GetX();
    y_ += vec.GetY();
    return *this;
  }

  bool Point::ContainsPoint(const Point& point) const {
    return (x_ == point.GetX()) && (y_ == point.GetY());
  }

  bool Point::CrossesSegment(const Segment& segment) const {
    Point point(x_, y_);
    Vector first_vec = segment.GetA() - point;
    Vector second_vec = segment.GetB() - point;
    return (Cross(first_vec, second_vec) == 0) &&
           (Scalar(first_vec, second_vec) <= 0);
  }

  Point* Point::Clone() const {
    auto point = new Point(x_, y_);
    return point;
  }

  std::string Point::ToString() const {
    std::string str_x = std::to_string(x_);
    std::string str_y = std::to_string(y_);
    std::string str_point = "Point(" + str_x + ", " + str_y + ")";
    return str_point;
  }
  Point::~Point() = default;

  Vector operator-(const Point& first_point, const Point& second_point) {
    Vector vec(first_point.GetX() - second_point.GetX(),
               first_point.GetY() - second_point.GetY());
    return vec;
  }

  bool operator==(const Point& first_point, const Point& second_point) {
    return (first_point.GetX() == second_point.GetX()) &&
           (first_point.GetY() == second_point.GetY());
  }
}
