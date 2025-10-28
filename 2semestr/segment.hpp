#include "ishape.hpp"

#ifndef SEGMENT
#define SEGMENT
namespace geometry {
  class Segment : public IShape {
  private:
    Point a_;
    Point b_;
  public:
    Segment();
    Segment(const Point&, const Point&);
    Point GetA() const;
    Point GetB() const;
    Segment& Move(const Vector&) override;
    bool ContainsPoint(const Point&) const override;
    bool CrossesSegment(const Segment&) const override;
    Segment* Clone() const override;
    std::string ToString() const override;
    ~Segment() override;
  };
}
#endif