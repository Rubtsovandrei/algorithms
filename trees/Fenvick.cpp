#include <iostream>
#include <vector>

class FenvickTree {
 private:
  std::vector<int64_t> fenv_tree_;
  int n_;

 public:
  explicit FenvickTree(std::vector<int64_t> numbers, int n) : fenv_tree_(numbers.size()), n_(n) {
    for (int i = 0; i < n_; ++i) {
      fenv_tree_[i] = numbers[i];
    }
    for (int i = 1; i < n_; ++i) {
      fenv_tree_[i] = fenv_tree_[i - 1] + numbers[i];
    }
    for (int i = n_ - 1; i >= 0; --i) {
      if ((i & (i + 1)) != 0) {
        fenv_tree_[i] -= fenv_tree_[(i & (i + 1)) - 1];
      }
    }
  }

  int64_t Prefcount(int idx) {
    int64_t sum = 0;
    int i = idx;
    while (i >= 0) {
      sum += fenv_tree_[i];
      i = (i & (i + 1)) - 1;
    }
    return sum;
  }

  int64_t Sum(int l, int r) {
    if (l == 0) {
      return Prefcount(r);
    }
    return Prefcount(r) - Prefcount(l - 1);
  }

  void Update(int idx, int64_t new_num) {
    int i = idx;
    int64_t delta = new_num - Sum(i, i);
    while (i < n_) {
      fenv_tree_[i] += delta;
      i = (i | (i + 1));
    }
  }

  ~FenvickTree() = default;
};

int main() {
  int n = 0;
  int m = 0;
  char operation = '0';
  int l = 0;
  int r = 0;
  int idx = 0;
  int64_t new_num = 0;
  std::cin >> n;
  std::vector<int64_t> numbers(n);
  for (int i = 0; i < n; ++i) {
    std::cin >> numbers[i];
  }
  FenvickTree fenv(numbers, n);
  std::cin >> m;
  for (int i = 0; i < m; ++i) {
    std::cin >> operation;
    if (operation == 'u') {
      std::cin >> idx >> new_num;
      fenv.Update(idx - 1, new_num);
    } else {
      std::cin >> l >> r;
      std::cout << fenv.Sum(l - 1, r - 1) << '\n';
    }
  }
  return 0;
}
