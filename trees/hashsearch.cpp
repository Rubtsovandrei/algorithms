#include <iostream>
#include <string>
#include <vector>
#include <cmath>

const int64_t kMaxInt = 4398042316799;

int main() {
  std::string pattern;
  std::string origin;
  std::cin >> pattern >> origin;
  std::vector<int64_t> prefhash(origin.size() + 1);
  prefhash[0] = 0;
  for (size_t i = 1; i < origin.size() + 1; ++i) {
    prefhash[i] = (prefhash[i - 1] + (origin[i - 1] - 'a' + 1) * static_cast<int64_t>(std::pow(37, i - 1))) % kMaxInt;
  }
  int64_t hash_pattern = 0;
  for (size_t i = 0; i < pattern.size(); ++i) {
    hash_pattern += ((pattern[i] - 'a' + 1) * static_cast<int64_t>(std::pow(37, i))) % kMaxInt;
  }
  size_t m = pattern.size();
  for (size_t i = m; i < origin.size() + 1; ++i) {
    if (prefhash[i] - prefhash[i - m] == (hash_pattern * static_cast<int64_t>(std::pow(37, i - m))) % kMaxInt) {
      std::cout << i << " " << i - m << '\n';
    }
  }
  return 0;
}
