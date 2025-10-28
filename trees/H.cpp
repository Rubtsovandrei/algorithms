#include <iostream>
#include <vector>

class SegmentTree {
 private:
  int n_;
  std::vector<int64_t> set_;
  std::vector<int64_t> promise_;

  int Power(int n) {
    int c = 0;
    while (n > (1 << c)) {
      ++c;
    }
    return (1 << c);
  }

  int Left(int i) {
    return 2 * i + 1;
  }

  int Right(int i) {
    return 2 * i + 2;
  }

  int Parent(int i) {
    return (i - 1) / 2;
  }

 public:
  SegmentTree(int n, std::vector<int64_t> numbers)
      : n_(Power(n)), set_(2 * Power(n) - 1, 0), promise_(2 * Power(n) - 1, 0) {
    for (int i = n_ - 1; i < 2 * n_ - 1; ++i) {
      if (i - n_ + 1 < n) {
        set_[i] = numbers[i - n_ + 1];
      } else {
        set_[i] = 0;
      }
    }
    for (int i = n_ - 2; i > -1; --i) {
      set_[i] = std::max(set_[Left(i)], set_[Right(i)]);
    }
  }

  void Push(int cur, int cur_l, int cur_r) {
    int64_t delta = promise_[cur];
    if (cur_l != cur_r) {
      promise_[Left(cur)] += delta;
      promise_[Right(cur)] += delta;
    }
    set_[cur] += delta;
    promise_[cur] = 0;
  }

  void Update(int cur, int l, int r, int cur_l, int cur_r, int64_t delta) {
    Push(cur, cur_l, cur_r);
    if ((cur_r < l) || (cur_l > r)) {
      return;
    }
    if ((cur_l >= l) && (cur_r <= r)) {
      promise_[cur] += delta;
      Push(cur, cur_l, cur_r);
      return;
    }
    int mid = (cur_l + cur_r) / 2;
    Update(Left(cur), l, r, cur_l, mid, delta);
    Update(Right(cur), l, r, mid + 1, cur_r, delta);
    set_[cur] = std::max(set_[Left(cur)], set_[Right(cur)]);
  }

  int64_t Max(int cur, int l, int r, int cur_l, int cur_r) {
    Push(cur, cur_l, cur_r);
    if ((cur_r < l) || (cur_l > r)) {
      return 0;
    }
    if ((cur_l >= l) && (cur_r <= r)) {
      return set_[cur];
    }
    int mid = (cur_l + cur_r) / 2;
    int64_t left_max = Max(Left(cur), l, r, cur_l, mid);
    int64_t right_max = Max(Right(cur), l, r, mid + 1, cur_r);
    return std::max(left_max, right_max);
  }

  int64_t MaxStart(int l, int r) {
    return Max(0, l, r, 0, n_ - 1);
  }

  void UpdateStart(int l, int r, int64_t delta) {
    Update(0, l, r, 0, n_ - 1, delta);
  }

  ~SegmentTree() = default;
};

int main() {
  int n = 0;
  int m = 0;
  std::cin >> n;
  std::vector<int64_t> numbers(n);
  for (int i = 0; i < n; ++i) {
    std::cin >> numbers[i];
  }
  SegmentTree segtree(n, numbers);
  std::cin >> m;
  char operation = '0';
  int l = 0;
  int r = 0;
  int64_t delta = 0;
  for (int i = 0; i < m; ++i) {
    std::cin >> operation;
    if (operation == 'm') {
      std::cin >> l >> r;
      std::cout << segtree.MaxStart(l - 1, r - 1) << "\n";
    } else {
      std::cin >> l >> r >> delta;
      segtree.UpdateStart(l - 1, r - 1, delta);
    }
  }
  std::cout << '\n';
  return 0;
}
