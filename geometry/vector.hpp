#include "ishape.hpp"

#ifndef VECTOR
#define VECTOR
namespace geometry {
  class Vector {
   private:
    int64_t x_;
    int64_t y_;
    friend Vector operator+(const Vector&, const Vector&);
    friend Vector operator+(const Vector&);
    friend Vector operator-(const Vector&, const Vector&);
    friend Vector operator-(const Vector&);
    friend Vector operator*(const int64_t&, const Vector&);
    friend Vector operator*(const Vector&, const int64_t&);
    friend Vector operator/(const Vector&, const int64_t&);
    friend Vector& operator+=(Vector&, const Vector&);
    friend Vector& operator-=(Vector&, const Vector&);
    friend Vector& operator*=(Vector&, const int64_t&);
    friend Vector& operator/=(Vector&, const int64_t&);
    friend bool operator==(const Vector&, const Vector&);
   public:
    Vector();
    Vector(const int64_t&, const int64_t&);
    Vector(const Point&, const Point&);
    int64_t GetX() const;
    int64_t GetY() const;
    std::string ToString() const;
    int64_t LenSqr() const;
    ~Vector();
  };

  int64_t Scalar(const Vector&, const Vector&);
  int64_t Cross(const Vector&, const Vector&);
}
#endif
