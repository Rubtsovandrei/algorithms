#include <iostream>

class ImpTreap {
 private:
  struct Node {
    int64_t value;
    int priority;
    int size;
    int64_t min;
    Node* left;
    Node* right;

    explicit Node(int64_t v) : value(v), priority(rand()), size(1), min(v), left(nullptr), right(nullptr) {
    }
  };

  Node* root_;

  void Update(Node* node) {
    if (node) {
      node->size = 1;
      node->min = node->value;
      if (node->left) {
        node->size += node->left->size;
        node->min = std::min(node->min, node->left->min);
      }
      if (node->right) {
        node->size += node->right->size;
        node->min = std::min(node->min, node->right->min);
      }
    }
  }

  void Split(Node* cur, int key, Node*& left, Node*& right) {
    if (!cur) {
      left = nullptr;
      right = nullptr;
      return;
    }
    int cur_index = 0;
    if (cur->left) {
      cur_index = cur->left->size;
    }
    if (key <= cur_index) {
      Split(cur->left, key, left, cur->left);
      right = cur;
    } else {
      Split(cur->right, key - cur_index - 1, cur->right, right);
      left = cur;
    }
    Update(cur);
  }

  Node* Merge(Node* left, Node* right) {
    if (!left) {
      return right;
    }
    if (!right) {
      return left;
    }
    if (left->priority > right->priority) {
      left->right = Merge(left->right, right);
      Update(left);
      return left;
    }
    right->left = Merge(left, right->left);
    Update(right);
    return right;
  }

  void Clear(Node* node) {
    if (node) {
      Clear(node->left);
      Clear(node->right);
      delete node;
    }
  }

 public:
  ImpTreap() : root_(nullptr) {
  }

  void Insert(int pos, int64_t value) {
    Node* new_node = new Node(value);
    Node* left = nullptr;
    Node* right = nullptr;
    Split(root_, pos, left, right);
    root_ = Merge(Merge(left, new_node), right);
  }

  int64_t Min(int l, int r) {
    Node* left = nullptr;
    Node* mid = nullptr;
    Node* right = nullptr;
    Split(root_, l - 1, left, mid);
    Split(mid, r - l + 1, mid, right);
    int64_t result = mid->min;
    root_ = Merge(Merge(left, mid), right);
    return result;
  }

  ~ImpTreap() {
    Clear(root_);
  }
};

int main() {
  int n = 0;
  std::cin >> n;
  ImpTreap treap;
  for (int i = 0; i < n; ++i) {
    char op = '0';
    std::cin >> op;
    if (op == '+') {
      int i = 0;
      int64_t x = 0;
      std::cin >> i >> x;
      treap.Insert(i, x);
    } else {
      int l = 0;
      int r = 0;
      std::cin >> l >> r;
      std::cout << treap.Min(l, r) << '\n';
    }
  }
  return 0;
}
