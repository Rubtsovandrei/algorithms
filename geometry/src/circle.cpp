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
    Circle::Circle() : c_(Point()), r_(0) {
    }

    Circle::Circle(const Point& center, const int64_t& radius) : c_(center), r_(radius) {
    }

    Circle::~Circle() = default;

    Point Circle::GetC() const {
      return c_;
    }

    int64_t Circle::GetR() const {
      return r_;
    }

    Circle& Circle::Move(const Vector& vec) {
      c_ = c_.Move(vec);
      return *this;
    }

    bool Circle::ContainsPoint(const Point& point) const {
      Vector vec = point - c_;
      return vec.LenSqr() <= r_ * r_;
    }

    bool Circle::CrossesSegment(const Segment& segment) const {
      Vector vec_ca = segment.GetA() - c_;
      Vector vec_cb = segment.GetB() - c_;
      Vector vec_ab = segment.GetB() - segment.GetA();
      if (r_ * r_ > std::max(vec_ca.LenSqr(), vec_cb.LenSqr())) {
        return false;
      }
      if ((std::min(vec_ca.LenSqr(), vec_cb.LenSqr()) <= r_ * r_) &&
          (std::max(vec_ca.LenSqr(), vec_cb.LenSqr()) >= r_ * r_)) {
        return true;
      }
      int64_t surface = Cross(vec_ca, vec_cb) * Cross(vec_ca, vec_cb);
      return (surface <= r_ * r_ * vec_ab.LenSqr()) && (Scalar(vec_ca, vec_ab) * Scalar(vec_cb, vec_ab) < 0);
    }

    Circle* Circle::Clone() const {
      return new Circle(c_, r_);
    }

    std::string Circle::ToString() const {
      std::string str_r = std::to_string(r_);
      std::string str_circle = "Circle(" + c_.ToString() + ", " + str_r + ")";
      return str_circle;
    }
}