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
  Segment::Segment() : a_(Point()), b_(Point()) {
  }

  Segment::Segment(const Point& a, const Point& b) : a_(a), b_(b) {
  }

  Point Segment::GetA() const {
    return a_;
  }
  
  Point Segment::GetB() const {
    return b_;
  }
  
  Segment& Segment::Move(const Vector& vec) {
    a_ = a_.Move(vec);
    b_ = b_.Move(vec);
    return *this;
  }

  bool Segment::ContainsPoint(const Point& point) const {
    Segment segment(a_, b_);
    return point.CrossesSegment(segment);
  }

  bool Segment::CrossesSegment(const Segment& segment) const {
    int64_t surface_first = Cross(b_ - a_, segment.GetA() - a_);
    int64_t surface_second = Cross(b_ - a_, segment.GetB() - a_);
    int64_t surface_third = Cross(segment.GetB() - segment.GetA(), a_ - segment.GetA());
    int64_t surface_fourth = Cross(segment.GetB() - segment.GetA(), b_ - segment.GetA());
    Segment segment_origin(a_, b_);
    if (segment_origin.ContainsPoint(segment.GetA()) ||
        segment_origin.ContainsPoint(segment.GetB()) ||
        segment.ContainsPoint(a_) || segment.ContainsPoint(b_)) {
          return true;
    }
    if (surface_first == 0 && surface_second == 0 &&
        surface_fourth == 0 && surface_third == 0) {
      return Scalar(segment.GetA() - a_, segment.GetB() - a_) <= 0 ||
             Scalar(a_ - segment.GetA(), b_ - segment.GetB()) <= 0 ||
             Scalar(segment.GetA() - b_, segment.GetB() - b_) <= 0 ||
             Scalar(a_ - segment.GetB(), b_ - segment.GetB()) <= 0;
    }
    return (surface_first * surface_second <= 0 && surface_third * surface_fourth <= 0);
  }
  
  Segment* Segment::Clone() const {
    return new Segment(a_, b_);
  }

  std::string Segment::ToString() const {
    std::string str_segment = "Segment(" + a_.ToString() + ", " + b_.ToString() + ")";
    return str_segment;
  }

  Segment::~Segment() = default;
}