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
  Vector::Vector() : x_(0), y_(0) {
  }

  Vector::Vector(const int64_t& x, const int64_t& y) : x_(x), y_(y) {
  }

  Vector::Vector(const Point& first_point, const Point& second_point) : 
    x_(second_point.GetX() - first_point.GetX()),
    y_(second_point.GetY() - first_point.GetY()) {
  }

  int64_t Vector::GetX() const {
    return x_;
  }

  int64_t Vector::GetY() const {
    return y_;
  }

  std::string Vector::ToString() const {
    std::string str_x = std::to_string(x_);
    std::string str_y = std::to_string(y_);
    std::string str_vec = "Vector(" + str_x + ", " + str_y + ")";
    return str_vec;
  }

  int64_t Vector::LenSqr() const {
    return x_ * x_ + y_ * y_;
  }

  Vector::~Vector() = default;

  Vector operator+(const Vector& first_vec, const Vector& second_vec) {
    Vector vec(first_vec.GetX() + second_vec.GetX(),
              first_vec.GetY() + second_vec.GetY());
    return vec;
  }

  Vector operator-(const Vector& first_vec, const Vector& second_vec) {
    Vector vec(first_vec.GetX() - second_vec.GetX(),
               first_vec.GetY() - second_vec.GetY());
    return vec;
  }

  Vector operator*(const Vector& vec, const int64_t& scalar) {
    Vector ans(vec.GetX() * scalar, vec.GetY() * scalar);
    return ans;
  }

  Vector operator/(const Vector& vec, const int64_t& scalar) {
    Vector ans(vec.GetX() / scalar, vec.GetY() / scalar);
    return ans;
  }

  Vector& operator+=(Vector& vec, const Vector& vec_operate) {
    vec.x_ += vec_operate.GetX();
    vec.y_ += vec_operate.GetY();
    return vec;
  }

  Vector& operator-=(Vector& vec, const Vector& vec_operate) {
    vec.x_ -= vec_operate.GetX();
    vec.y_ -= vec_operate.GetY();
    return vec;
  }

  Vector& operator*=(Vector& vec, const int64_t& scalar) {
    vec.x_ *= scalar;
    vec.y_ *= scalar;
    return vec;
  }

  Vector& operator/=(Vector& vec, const int64_t& scalar) {
    vec.x_ /= scalar;
    vec.y_ /= scalar;
    return vec;
  }

  bool operator==(const Vector& first_vec, const Vector& second_vec) {
    return (first_vec.GetX() == second_vec.GetX()) && 
           (first_vec.GetY() == second_vec.GetY());
  }

  int64_t Scalar(const Vector& first_vec, const Vector& second_vec) {
    return (first_vec.GetX() * second_vec.GetX()) +
           (first_vec.GetY() * second_vec.GetY());
  }

  int64_t Cross(const Vector& first_vec, const Vector& second_vec) {
    return (first_vec.GetX() * second_vec.GetY()) -
           (first_vec.GetY() * second_vec.GetX());
  }
}
