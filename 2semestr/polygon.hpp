#include "ishape.hpp"

#ifndef POLYGON
#define POLYGON
namespace geometry {
  class Polygon : public IShape { 
  private:
    size_t n_;
    std::vector<Point> vertexes_;
    std::vector<Segment> edges_;
  public:
    Polygon();
    explicit Polygon(const std::vector<Point>&);
    Polygon& Move(const Vector&) override;
    bool ContainsPoint(const Point&) const override;
    bool CrossesSegment(const Segment&) const override;
    Polygon* Clone() const override;
    std::string ToString() const override;
    ~Polygon() override;
  };
}
#endif