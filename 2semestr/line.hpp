#include "ishape.hpp"

#ifndef LINE
#define LINE
namespace geometry {
  class Line : public IShape {
  private:
    int64_t koef_a_;
    int64_t koef_b_;
    int64_t koef_c_;
    Point first_point_;
    Point second_point_;
  public:
    Line();
    Line(const int64_t&, const int64_t&, const int64_t&);
    Line(const Point&, const Point&);
    int64_t GetKoefA() const;
    int64_t GetKoefB() const;
    int64_t GetKoefC() const;
    Line& Move(const Vector&) override;
    bool ContainsPoint(const Point&) const override;
    bool CrossesSegment(const Segment&) const override;
    Line* Clone() const override;
    std::string ToString() const override;
    ~Line() override;
  };
}
#endif