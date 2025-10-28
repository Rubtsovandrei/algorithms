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

const int64_t kMAxInt = 100001;

namespace geometry {
  Polygon::Polygon() = default;

  Polygon::Polygon(const std::vector<Point>& vertexes) {
    n_ = vertexes.size();
    vertexes_.resize(n_);
    edges_.resize(n_);
    for (size_t i = 0; i < n_; ++i) {
      vertexes_[i] = vertexes[i];
      if (i == n_ - 1) {
        edges_[i] = Segment(vertexes[i], vertexes[0]);
      } else {
        edges_[i] = Segment(vertexes[i], vertexes[i + 1]);
      }
    }
  }

  Polygon& Polygon::Move(const Vector& vec) {
    for (size_t i = 0; i < n_; ++i) {
      vertexes_[i].Move(vec);
      edges_[i].Move(vec);
    }
    return *this;
  }
    
  bool Polygon::ContainsPoint(const Point& point) const {
    Segment longy(point, Point(kMAxInt, point.GetY() + 1));
    int64_t counter = 0;
    for (size_t i = 0; i < n_; ++i) {
      if (longy.CrossesSegment(edges_[i])) {
        ++counter;
      }
      if (edges_[i].ContainsPoint(point)) {
        return true;
      }
    }
    return counter % 2 == 1;
  }
    
  bool Polygon::CrossesSegment(const Segment& segment) const {
    for (size_t i = 0; i < n_; ++i) {
      if (segment.CrossesSegment(edges_[i])) {
        return true;
      }
    }
    return false;
  }
  
  Polygon* Polygon::Clone() const {
    return new Polygon(vertexes_);
  }

  std::string Polygon::ToString() const {
    std::string str_poly = "Polygon(";
    for (size_t i = 0; i < n_; ++i) {
      if (i == n_ - 1) {
        str_poly += vertexes_[n_ - 1].ToString() + ")";
      } else {
        str_poly += vertexes_[i].ToString() + ", ";
      }
    }
    return str_poly;
  }

  Polygon::~Polygon() = default;
}