#include <iostream>
#include <unordered_set>
#include <string>
#include <cstdint>

uint64_t MurmurHash64A(const void* key, size_t len, uint64_t seed) {
  const uint64_t m = 0xc6a4a7935bd1e995;
  uint64_t hash = seed ^ (len * m);
  const auto* data = static_cast<const uint64_t*>(key);
  const uint64_t* end = data + (len / 8);
  while (data != end) {
    uint64_t k = *data++;
    k *= m;
    k ^= k >> 47;
    k *= m;
    hash ^= k;
    hash *= m;
  }
  const auto* data2 = reinterpret_cast<const unsigned char*>(data);
  switch (len & 7) {
    case 7:
      hash ^= static_cast<uint64_t>(data2[6]) << 48;
    case 6:
      hash ^= static_cast<uint64_t>(data2[5]) << 40;
    case 5:
      hash ^= static_cast<uint64_t>(data2[4]) << 32;
    case 4:
      hash ^= static_cast<uint64_t>(data2[3]) << 24;
    case 3:
      hash ^= static_cast<uint64_t>(data2[2]) << 16;
    case 2:
      hash ^= static_cast<uint64_t>(data2[1]) << 8;
    case 1:
      hash ^= static_cast<uint64_t>(data2[0]);
      hash *= m;
  };
  hash ^= hash >> 47;
  hash *= m;
  hash ^= hash >> 47;
  return hash;
}

struct Murmurmeow {
  uint64_t seed;

  explicit Murmurmeow(uint64_t seed = 0) : seed(seed) {
  }

  uint64_t operator()(const std::string& key) const {
    return MurmurHash64A(key.data(), key.size(), seed);
  }
};

struct StringMurmur {
  std::unordered_set<std::string, Murmurmeow> murmur_set;

  StringMurmur() = default;

  void Add(std::string element) {
    murmur_set.insert(element);
  }

  void Del(std::string element) {
    murmur_set.erase(element);
  }

  bool Find(std::string element) {
    if (murmur_set.find(element) != murmur_set.end()) {
      return true;
    }
    return false;
  }

  ~StringMurmur() = default;
};

int main() {
  char operation = ' ';
  std::cin >> operation;
  std::string element = " ";
  StringMurmur meow;
  while (operation != '#') {
    if (operation == '+') {
      std::cin >> element;
      meow.Add(element);
    } else if (operation == '-') {
      std::cin >> element;
      meow.Del(element);
    } else if (operation == '?') {
      std::cin >> element;
      if (meow.Find(element)) {
        std::cout << "YES" << '\n';
      } else {
        std::cout << "NO" << '\n';
      }
    }
    std::cin >> operation;
  }
  return 0;
}