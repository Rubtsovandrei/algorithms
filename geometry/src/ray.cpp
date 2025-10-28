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
  Ray::Ray() : point_s_(Point()), point_a_(Point()) {
  }

  Ray::Ray(const Point& s, const Point& a) : point_s_(s), point_a_(a) {
  }

  Point Ray::GetS() const {
    return point_s_;
  }

  Point Ray::GetA() const {
    return point_a_;
  }

  Ray& Ray::Move(const Vector& vec) {
    point_s_ = point_s_.Move(vec);
    point_a_ = point_a_.Move(vec);
    return *this;
  }
  
  bool Ray::ContainsPoint(const Point& point) const {
    return (Cross(point - point_s_, point_a_ - point_s_) == 0) &&
           (Scalar(point - point_s_, point_a_ - point_s_) >= 0); 
  }
    
  bool Ray::CrossesSegment(const Segment& segment) const {
    return (Cross(point_a_ - point_s_, segment.GetA() - point_s_) * 
            Cross(point_a_ - point_s_, segment.GetB() - point_s_) <= 0) &&
           (Cross(point_s_ - segment.GetA(), segment.GetB() - segment.GetA()) *
            Cross(point_a_ - point_s_, segment.GetB() - segment.GetA()) <= 0);
  }
    
  Ray* Ray::Clone() const {
    return new Ray(point_s_, point_a_);
  }
  
  std::string Ray::ToString() const {
    Vector vec = point_a_ - point_s_;
    std::string str_ray = "Ray(" + point_s_.ToString() + ", " + vec.ToString() + ")";
    return str_ray;
  }

  Ray::~Ray() = default;
}