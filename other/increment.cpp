#include <iostream>
#include <string>

int main() {
  uint64_t very_useful_constant = -1;
  uint64_t not_very_useful_constant = -1;
  bool returnable = false;
  for (size_t integer = -1; integer != 2; integer++) {
    int tmp = static_cast<int>(integer + 1);
    very_useful_constant = static_cast<uint64_t>(tmp);
  }
  size_t jinteger = -1;
  do {
    int64_t tmp = static_cast<int64_t>(jinteger + 1);
    not_very_useful_constant = static_cast<uint64_t>(tmp);
    int64_t sec_tmp = static_cast<int64_t>(jinteger + 1);
    jinteger = static_cast<size_t>(sec_tmp);
  } while (jinteger != 8);
  std::cout << std::to_string(very_useful_constant);
  std::cout << std::to_string(not_very_useful_constant);
  std::cout << std::endl;
  return static_cast<int>(returnable);
}
