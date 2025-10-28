#include <iostream>
#include <string>

class DekarTree {
 private:
  struct Node {
    int64_t key;
    int priority;
    int size;
    Node *left, *right;

    explicit Node(int64_t k) : key(k), priority(rand()), size(1), left(nullptr), right(nullptr) {
    }
  };

  Node* root_;

  void UpdateSize(Node* node) {
    if (node) {
      node->size = 1;
      if (node->left) {
        node->size += node->left->size;
      }
      if (node->right) {
        node->size += node->right->size;
      }
    }
  }

  void Split(Node* cur, int64_t key, Node*& left, Node*& right) {
    if (!cur) {
      left = right = nullptr;
      return;
    }
    if (key < cur->key) {
      Split(cur->left, key, left, cur->left);
      right = cur;
    } else {
      Split(cur->right, key, cur->right, right);
      left = cur;
    }
    UpdateSize(cur);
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
      UpdateSize(left);
      return left;
    }
    right->left = Merge(left, right->left);
    UpdateSize(right);
    return right;
  }

  Node* Insert(Node* cur, Node* new_node) {
    if (!cur) {
      return new_node;
    }
    if (new_node->priority > cur->priority) {
      Split(cur, new_node->key, new_node->left, new_node->right);
      UpdateSize(new_node);
      return new_node;
    }
    if (new_node->key < cur->key) {
      cur->left = Insert(cur->left, new_node);
    } else {
      cur->right = Insert(cur->right, new_node);
    }
    UpdateSize(cur);
    return cur;
  }

  Node* Delete(Node* cur, int64_t key) {
    if (!cur) {
      return nullptr;
    }
    if (cur->key == key) {
      Node* temp = Merge(cur->left, cur->right);
      delete cur;
      return temp;
    }
    if (key < cur->key) {
      cur->left = Delete(cur->left, key);
    } else {
      cur->right = Delete(cur->right, key);
    }
    UpdateSize(cur);
    return cur;
  }

  void Clear(Node* cur) {
    if (cur) {
      Clear(cur->left);
      Clear(cur->right);
      delete cur;
    }
  }

  Node* FindKth(Node* cur, int64_t k) {
    if (!cur) {
      return nullptr;
    }
    int left_size = 0;
    if (cur->left) {
      left_size = cur->left->size;
    }
    if (k < left_size) {
      return FindKth(cur->left, k);
    }
    if (k == left_size) {
      return cur;
    }
    return FindKth(cur->right, k - left_size - 1);
  }

 public:
  DekarTree() : root_(nullptr) {
  }

  void Insert(int64_t key) {
    if (Find(key)) {
      return;
    }
    Node* new_node = new Node(key);
    root_ = Insert(root_, new_node);
  }

  void Delete(int64_t key) {
    root_ = Delete(root_, key);
  }

  bool Find(int64_t key) {
    Node* current = root_;
    while (current) {
      if (key == current->key) {
        return true;
      }
      if (key < current->key) {
        current = current->left;
      } else {
        current = current->right;
      }
    }
    return false;
  }

  void Next(int64_t key) {
    Node* current = root_;
    Node* candidate = nullptr;
    while (current) {
      if (current->key > key) {
        candidate = current;
        current = current->left;
      } else {
        current = current->right;
      }
    }
    if (candidate) {
      std::cout << candidate->key << '\n';
    } else {
      std::cout << "none" << '\n';
    }
  }

  void Prev(int64_t key) {
    Node* current = root_;
    Node* candidate = nullptr;
    while (current) {
      if (current->key < key) {
        candidate = current;
        current = current->right;
      } else {
        current = current->left;
      }
    }
    if (candidate) {
      std::cout << candidate->key << '\n';
    } else {
      std::cout << "none" << '\n';
    }
  }

  void Kth(int64_t k) {
    if (k < 0 || !root_ || k >= root_->size) {
      std::cout << "none" << '\n';
      return;
    }
    Node* result = FindKth(root_, k);
    if (result) {
      std::cout << result->key << '\n';
    } else {
      std::cout << "none" << '\n';
    }
  }

  ~DekarTree() {
    Clear(root_);
  }
};

int main() {
  std::string operation;
  int64_t key = 0;
  DekarTree treap;
  while (std::cin >> operation) {
    std::cin >> key;
    if (operation == "insert") {
      treap.Insert(key);
    } else if (operation == "exists") {
      if (treap.Find(key)) {
        std::cout << "true" << '\n';
      } else {
        std::cout << "false" << '\n';
      }
    } else if (operation == "next") {
      treap.Next(key);
    } else if (operation == "prev") {
      treap.Prev(key);
    } else if (operation == "delete") {
      treap.Delete(key);
    } else {
      treap.Kth(key);
    }
  }
}
