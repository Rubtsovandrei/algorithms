#include <iostream>
#include <vector>

struct Node {
  int max;
  int count;
};

class SegmentTree {
 private:
  int n_;
  std::vector<Node> tree_;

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

  Node Combine(const Node& left, const Node& right) {
    if (left.max > right.max) {
      return left;
    }
    if (left.max < right.max) {
      return right;
    }
    Node new_node;
    new_node.max = left.max;
    new_node.count = left.count + right.count;
    return new_node;
  }

 public:
  SegmentTree(int n, std::vector<int> numbers) : n_(Power(n)), tree_(2 * Power(n) - 1, Node{0, 0}) {
    for (int i = n_ - 1; i < 2 * n_ - 1; ++i) {
      if (i - n_ + 1 < n) {
        Node new_node;
        new_node.count = 1;
        new_node.max = numbers[i - n_ + 1];
        tree_[i] = new_node;
      } else {
        Node new_node;
        new_node.count = 0;
        new_node.max = 0;
        tree_[i] = new_node;
      }
    }
    for (int i = n_ - 2; i >= 0; --i) {
      tree_[i] = Combine(tree_[Left(i)], tree_[Right(i)]);
    }
  }

  Node Query(int cur, int l, int r, int cur_l, int cur_r) {
    if ((cur_r < l) || (cur_l > r)) {
      Node new_node;
      new_node.count = 0;
      new_node.max = 0;
      return new_node;
    }
    if ((cur_l >= l) && (cur_r <= r)) {
      return tree_[cur];
    }
    int mid = (cur_l + cur_r) / 2;
    Node left_node = Query(Left(cur), l, r, cur_l, mid);
    Node right_node = Query(Right(cur), l, r, mid + 1, cur_r);
    return Combine(left_node, right_node);
  }

  Node QueryStart(int l, int r) {
    return Query(0, l, r, 0, n_ - 1);
  }

  ~SegmentTree() = default;
};

int main() {
  int n = 0;
  std::cin >> n;
  std::vector<int> subscribers(n);
  for (int i = 0; i < n; ++i) {
    std::cin >> subscribers[i];
  }
  SegmentTree tree(n, subscribers);
  int k = 0;
  std::cin >> k;
  for (int i = 0; i < k; ++i) {
    int left = 0;
    int right = 0;
    std::cin >> left >> right;
    Node result = tree.QueryStart(left - 1, right - 1);
    std::cout << result.max << " " << result.count << '\n';
  }
  return 0;
}
