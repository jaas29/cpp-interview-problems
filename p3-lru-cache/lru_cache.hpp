#pragma once
#include <list>
#include <unordered_map>
#include <utility>

class LRUCache
{
public:
    explicit LRUCache(int capacity) : capacity_(capacity) {}
    int get(int key)
    {
        auto it = map_.find(key);
        if (it == map_.end())
            return -1;
        items_.splice(items_.begin(), items_, it->second);
        return it->second->second;
    }

    void put(int key, int value)
    {
        auto it = map_.find(key);
        if (it != map_.end())
        {
            it->second->second = value;
            items_.splice(items_.begin(), items_, it->second);
            return;
        }

        items_.push_front({key, value});
        map_[key] = items_.begin();

        if ((int)map_.size() > capacity_)
        {
            map_.erase(items_.back().first);
            items_.pop_back();
        }
    }

private:
    using Item = std::pair<int, int>;
    using List = std::list<Item>;

    int capacity_;
    List items_;
    std::unordered_map<int, List::iterator> map_;
};
