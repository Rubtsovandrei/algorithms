#include "ishape.hpp"

#ifndef POINT
#define POINT
namespace geometry {
  class Point : public IShape {
   private:
    int64_t x_;
    int64_t y_;
    friend Vector operator-(const Point&, const Point&);
    friend bool operator==(const Point&, const Point&);
   public:
    Point();
    Point(const int64_t&, const int64_t&);
    int64_t GetX() const;
    int64_t GetY() const;
    Point& Move(const Vector&) override;
    bool ContainsPoint(const Point&) const override;
    bool CrossesSegment(const Segment&) const override;
    Point* Clone() const override;
    std::string ToString() const override;
    ~Point() override;
  };
}
#endif