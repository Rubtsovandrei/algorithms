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
  Line::Line() : koef_a_(0), koef_b_(0), koef_c_(0), first_point_(Point()), second_point_(Point()) {
  }

  Line::Line(const Point& first_point, const Point& second_point) : 
    koef_a_(first_point.GetY() - second_point.GetY()),
    koef_b_(second_point.GetX() - first_point.GetX()),
    koef_c_(first_point.GetX() * second_point.GetY() - second_point.GetX() * first_point.GetY()),
    first_point_(first_point),
    second_point_(second_point) {
  }

  int64_t Line::GetKoefA() const {
    return koef_a_;
  }

  int64_t Line::GetKoefB() const {
    return koef_b_;
  }
  
  int64_t Line::GetKoefC() const {
    return koef_c_;
  }

  Line& Line::Move(const Vector& vec) {
    first_point_ = first_point_.Move(vec);
    second_point_ = second_point_.Move(vec);
    koef_a_ = first_point_.GetY() - second_point_.GetY();
    koef_b_ = second_point_.GetX() - first_point_.GetX();
    koef_c_ = first_point_.GetX() * second_point_.GetY() - second_point_.GetX() * first_point_.GetY();
    return *this;
  }
  
  bool Line::ContainsPoint(const Point& point) const {
    return koef_a_ * point.GetX() + koef_b_ *point.GetY() + koef_c_ == 0;
  }
    
  bool Line::CrossesSegment(const Segment& segment) const {
    int64_t first_sign = koef_a_ * segment.GetA().GetX() + koef_b_ * segment.GetA().GetY() + koef_c_;
    int64_t second_sign = koef_a_ * segment.GetB().GetX() + koef_b_ * segment.GetB().GetY() + koef_c_;    
    return first_sign * second_sign <= 0;
  }

  Line* Line::Clone() const {
    return new Line(first_point_, second_point_);
  }
    
  std::string Line::ToString() const {
    std::string str_a = std::to_string(koef_a_);
    std::string str_b = std::to_string(koef_b_);
    std::string str_c = std::to_string(koef_c_);
    std::string str_line = "Line(" + str_a + ", " + str_b + ", " + str_c + ")";
    return str_line;
  }

  Line::~Line() = default;
}
