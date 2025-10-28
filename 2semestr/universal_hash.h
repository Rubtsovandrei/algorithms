#ifndef UNIHASH
#define UNIHASH

#include <iostream>
#include <optional>
#include <random>

class UniversalHash {
 private:
  uint64_t a_;
  uint64_t b_;

 public:
  static const uint64_t kMaxValue = 1073676286;

  explicit UniversalHash(uint64_t a = 1, uint64_t b = 0) : a_(a), b_(b) {
  }

  uint64_t operator()(uint64_t x) const {
    return (a_ * x + b_) % (kMaxValue + 1);
  }

  static UniversalHash GenerateHash(std::mt19937_64& generator) {
    std::uniform_int_distribution<uint64_t> a(1, kMaxValue);
    std::uniform_int_distribution<uint64_t> b(0, kMaxValue);
    return UniversalHash(a(generator), b(generator));
  }
};

#endif