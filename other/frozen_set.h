#ifndef FROZEN
#define FROZEN

#include "universal_hash.h"
#include <vector>
#include <optional>
#include <random>

template <typename T = uint64_t, typename HashType = UniversalHash>
class FrozenSet {
 private:
  size_t buckets_m_;
  HashType hash_function_;
  std::vector<std::vector<std::optional<T>>> second_layer_table_;
  std::vector<HashType> second_layer_hash_;

 public:
  FrozenSet() : buckets_m_(0) {
  }

  template <typename Iterator>
  FrozenSet(Iterator begin, Iterator end, std::mt19937_64& generator) {
    std::vector<T> keys(begin, end);
    buckets_m_ = keys.size();
    hash_function_ = HashType::GenerateHash(generator);
    second_layer_table_.resize(buckets_m_);
    second_layer_hash_.resize(buckets_m_);
    std::vector<std::vector<T>> buckets(buckets_m_);
    for (const auto& key : keys) {
      size_t bucket_idx = hash_function_(key) % buckets_m_;
      buckets[bucket_idx].push_back(key);
    }

    for (size_t i = 0; i < buckets_m_; ++i) {
      size_t i_bucket_size = buckets[i].size();
      if (i_bucket_size == 0) {
        continue;
      }
      size_t second_size = i_bucket_size * i_bucket_size;
      second_layer_table_[i].resize(second_size);
      second_layer_hash_[i] = HashType::GenerateHash(generator);
      bool collide = true;
      while (collide) {
        collide = false;
        second_layer_table_[i].clear();
        second_layer_table_[i].resize(second_size);
        for (const auto& key : buckets[i]) {
          size_t hash = second_layer_hash_[i](key) % second_size;
          if (second_layer_table_[i][hash].has_value()) {
            second_layer_hash_[i] = HashType::GenerateHash(generator);
            collide = true;
            break;
          }
          second_layer_table_[i][hash] = key;
        }
      }
    }
  }

  size_t Size() const {
    return buckets_m_;
  }

  bool Empty() const {
    return buckets_m_ == 0;
  }

  void Clear() {
    second_layer_table_.clear();
    second_layer_hash_.clear();
    buckets_m_ = 0;
    hash_function_ = HashType();
  }

  bool Find(const T& key) const {
    if (buckets_m_ == 0) {
      return false;
    }
    if (second_layer_table_[hash_function_(key) % buckets_m_].empty()) {
      return false;
    }
    size_t hash_key = 0;
    hash_key = hash_function_(key) % buckets_m_;
    size_t hash = 0;
    hash = second_layer_hash_[hash_key](key) % second_layer_table_[hash_key].size();
    return second_layer_table_[hash_key][hash].has_value() && second_layer_table_[hash_key][hash].value() == key;
  }
};

#endif