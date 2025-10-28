#include "ishape.hpp"

#ifndef CIRCLE
#define CIRCLE
namespace geometry {
  class Circle : public IShape {
  private:
    Point c_;
    int64_t r_;
  public:
    Circle();
    Circle(const Point&, const int64_t&);
    Point GetC() const;
    int64_t GetR() const;
    Circle& Move(const Vector&) override;
    bool ContainsPoint(const Point&) const override;
    bool CrossesSegment(const Segment&) const override;
    Circle* Clone() const override;
    std::string ToString() const override;
    ~Circle() override;
  };
}
#endif