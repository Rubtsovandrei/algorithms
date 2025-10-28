#include "ishape.hpp"

#ifndef RAY
#define RAY
namespace geometry {
  class Ray : public IShape { 
  private:
    Point point_s_;
    Point point_a_;
  public:
    Ray();
    Ray(const Point&, const Point&);
    Point GetS() const;
    Point GetA() const;
    Ray& Move(const Vector&) override;
    bool ContainsPoint(const Point&) const override;
    bool CrossesSegment(const Segment&) const override;
    Ray* Clone() const override;
    std::string ToString() const override;
    ~Ray() override;
  };
}
#endif