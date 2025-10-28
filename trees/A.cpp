#include <iostream>
#include <vector>

class SparseTable {
 private:
  std::vector<std::vector<int64_t>> sparse_;
  std::vector<int64_t> level_;

  int64_t BuildGCD(int64_t a, int64_t b) {
    while (b != 0) {
      int64_t temp = b;
      b = a % b;
      a = temp;
    }
    return a;
  }

 public:
  SparseTable(int64_t n, std::vector<int64_t> numbers) : level_(n, 0) {
    int64_t c = 0;
    for (int i = 0; i < n; ++i) {
      if ((1 << c) == i + 1) {
        level_[i] = ++c - 1;
      } else {
        level_[i] = c - 1;
      }
    }
    sparse_.assign(level_[n - 1] + 1, std::vector<int64_t>());
    for (int j = 0; (1 << j) <= n; ++j) {
      sparse_[j].assign(n - (1 << j) + 1, 0);
      for (int i = 0; i + (1 << j) < n + 1; ++i) {
        if (j == 0) {
          sparse_[j][i] = numbers[i];
        } else {
          sparse_[j][i] = BuildGCD(sparse_[j - 1][i], sparse_[j - 1][i + (1 << (j - 1))]);
        }
      }
    }
  }

  int64_t GCD(int l, int r) {
    return BuildGCD(sparse_[level_[r - l]][l], sparse_[level_[r - l]][r - (1 << level_[r - l]) + 1]);
  }

  ~SparseTable() = default;
};

int main() {
  int n = 0;
  int q = 0;
  std::cin >> n;
  std::vector<int64_t> numbers(n);
  for (int i = 0; i < n; ++i) {
    std::cin >> numbers[i];
  }
  SparseTable sparda(n, numbers);
  std::cin >> q;
  int l = 0;
  int r = 0;
  for (int i = 0; i < q; ++i) {
    std::cin >> l >> r;
    std::cout << sparda.GCD(l - 1, r - 1) << '\n';
  }
  return 0;
}
