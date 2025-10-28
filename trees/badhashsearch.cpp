#include <iostream>
#include <string>
#include <vector>
#include <cmath>

int main() {
  std::string pattern;
  std::string stroka;
  std::cin >> pattern >> stroka;
  std::vector<int64_t> prefix(stroka.size() + 1);
  int64_t prostoye = 274876858367;
  prefix[0] = 0;
  for (size_t i = 1; i < stroka.size() + 1; ++i) {
    prefix[i] = (prefix[i - 1] + (stroka[i - 1] - 'a' + 3) * static_cast<int64_t>(std::pow(41, i - 1))) % prostoye;
  }
  int64_t pattern_number = 0;
  for (size_t i = 0; i < pattern.size(); ++i) {
    pattern_number += ((pattern[i] - 'a' + 3) * static_cast<int64_t>(std::pow(41, i))) % prostoye;
  }
  size_t m = pattern.size();
  for (size_t i = m; i < stroka.size() + 1; ++i) {
    if (prefix[i] - prefix[i - m] == (pattern_number * static_cast<int64_t>(std::pow(41, i - m))) % prostoye) {
      std::cout << i << " " << i - m << '\n';
    }
  }
  return 0;
}
