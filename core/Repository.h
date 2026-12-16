#pragma once
#include <vector>

template <typename T>
class Repository {
    std::vector<T> items_;
public:
    void add(const T& item) { items_.push_back(item); }
    const std::vector<T>& all() const { return items_; }
    bool empty() const { return items_.empty(); }
};