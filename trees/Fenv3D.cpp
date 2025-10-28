#include <iostream>
#include <vector>

class Fenv3D {
 private:
  int n_;
  std::vector<std::vector<std::vector<int64_t>>> tree_;

 public:
  explicit Fenv3D(int n)
      : n_(n), tree_(n + 1, std::vector<std::vector<int64_t>>(n + 1, std::vector<int64_t>(n + 1, 0))) {
  }

  void Update(int x, int y, int z, int64_t delta) {
    for (int i = x + 1; i <= n_; i += i & -i) {
      for (int j = y + 1; j <= n_; j += j & -j) {
        for (int k = z + 1; k <= n_; k += k & -k) {
          tree_[i][j][k] += delta;
        }
      }
    }
  }

  int64_t Query(int x, int y, int z) {
    int64_t sum = 0;
    for (int i = x + 1; i > 0; i -= i & -i) {
      for (int j = y + 1; j > 0; j -= j & -j) {
        for (int k = z + 1; k > 0; k -= k & -k) {
          sum += tree_[i][j][k];
        }
      }
    }
    return sum;
  }

  int64_t Sum(int x1, int y1, int z1, int x2, int y2, int z2) {
    int64_t result = Query(x2, y2, z2);
    result -= Query(x1 - 1, y2, z2);
    result -= Query(x2, y1 - 1, z2);
    result -= Query(x2, y2, z1 - 1);
    result += Query(x1 - 1, y1 - 1, z2);
    result += Query(x1 - 1, y2, z1 - 1);
    result += Query(x2, y1 - 1, z1 - 1);
    result -= Query(x1 - 1, y1 - 1, z1 - 1);
    return result;
  }
};

int main() {
  int n = 0;
  std::cin >> n;
  Fenv3D fenv(n);
  int m = 0;
  int x = 0;
  int y = 0;
  int z = 0;
  int k = 0;
  int x2 = 0;
  int y2 = 0;
  int z2 = 0;
  while (std::cin >> m) {
    if (m == 1) {
      std::cin >> x >> y >> z >> k;
      fenv.Update(x, y, z, k);
    } else if (m == 2) {
      std::cin >> x >> y >> z >> x2 >> y2 >> z2;
      std::cout << fenv.Sum(x, y, z, x2, y2, z2) << '\n';
    } else if (m == 3) {
      break;
    }
  }
  return 0;
}
