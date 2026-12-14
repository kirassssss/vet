#pragma once
#include <concepts>
#include <cstddef>
#include <map>
#include <utility>
#include <vector>

template <class T>
concept Identifiable = requires(const T & value) {
    { value.id() } -> std::convertible_to<int>;
};

template <Identifiable T>
class Repository {
public:
    void save(T item) {
        const int id = item.id();
        data_.insert_or_assign(id, std::move(item));
    }

    const T* find(int id) const {
        const auto it = data_.find(id);
        return it == data_.end() ? nullptr : &it->second;
    }

    std::vector<T> all() const {
        std::vector<T> result;
        result.reserve(data_.size());
        for (const auto& entry : data_) {
            result.push_back(entry.second);
        }
        return result;
    }

    std::size_t size() const noexcept { return data_.size(); }

private:
    std::map<int, T> data_;
};
