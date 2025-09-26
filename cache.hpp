#pragma once

#include <list>
#include <unordered_map>
#include <cmath>
#include <unordered_set>
#include <queue>
#include <utility>
#include <vector>
#include <cassert>

template<class T, class KeyT = int>
struct cache_t {
  size_t maxSize_;
  size_t coldSize_;
  size_t bufferSize_;
  size_t hotSize_;
  std::list<T> coldList_;
  std::list<KeyT> buffer_;
  std::list<T> hotList_;
  
  using ListIt = typename std::list<T>::iterator;
  using ListBufIt = typename std::list<KeyT>::iterator;
  std::unordered_map<KeyT, ListBufIt> bufferHash_;
  std::unordered_map<KeyT, ListIt> coldHash_;
  std::unordered_map<KeyT, ListIt> hotHash_;

  template<class F>
  bool lookup_update(KeyT key, F slow_endpoint);

  cache_t(size_t size);
};

template<class T, class KeyT>
cache_t<T, KeyT>::cache_t(size_t size) : maxSize_(size) {
  // small size might be a problem
  coldSize_ = static_cast<size_t>(std::floor(maxSize_ * 0.6));
  assert(coldSize_ > 0);
  hotSize_ = maxSize_ - coldSize_;
  assert(coldSize_ > 0);
  bufferSize_ = std::min(coldSize_ * 2, maxSize_ * 10);
};

template<class T, class KeyT>
template<class F>
bool cache_t<T, KeyT>::lookup_update(KeyT key, F slow_endpoint) {
  auto coldHit = coldHash_.find(key);
  auto hotHit = hotHash_.find(key);
  auto bufferHit = bufferHash_.find(key);

  if (coldHit != coldHash_.end()) {
    auto eltit = coldHit->second;
    if (eltit != coldList_.begin()) {
      coldList_.splice(coldList_.begin(), coldList_, eltit, std::next(eltit));
    }
    return true;
  }

  if (bufferHit != bufferHash_.end()) {
    auto eltit = bufferHit->second;
    
    bufferHash_.erase(key);
    buffer_.erase(eltit);

    if (hotList_.size() == hotSize_) {
      hotHash_.erase(hotList_.back().id);
      hotList_.pop_back();
    }
    hotList_.push_front(slow_endpoint(key));
    hotHash_[key] = hotList_.begin();

    return false;
  }


  if (hotHit != hotHash_.end()) {
    auto eltit = hotHit->second;
    if (eltit != hotList_.begin()) {
      hotList_.splice(hotList_.begin(), hotList_, eltit, std::next(eltit));
    }
    return true;
  }

  if (coldList_.size() == coldSize_) {
    coldHash_.erase(coldList_.back().id);
    if (buffer_.size() == bufferSize_) {
      bufferHash_.erase(buffer_.back());
      buffer_.pop_back();
    }
    buffer_.push_front(coldList_.back().id);
    bufferHash_[coldList_.back().id] = buffer_.begin();
    coldList_.pop_back();
  }
  coldList_.push_front(slow_endpoint(key));
  coldHash_[key] = coldList_.begin();
  return false;

}

template<class KeyT>
int ideal_cache_comp(std::vector<KeyT> input, size_t cache_size) {
  std::unordered_map<KeyT, std::list<size_t>> occur_map{};
  std::unordered_set<KeyT> cache{};
  std::priority_queue<std::pair<size_t, KeyT>> pq{};

  for (size_t i = 0; i < input.size(); ++i) {
    if (occur_map.find(input[i]) == occur_map.end()) {
      occur_map[input[i]] = {};
    }
    else {
      occur_map[input[i]].push_front(i);
    }
  }
  int counter = 0;
  for (auto &el : input) {
    if (cache.find(el) != cache.end()) {
      counter++;
      if (occur_map[el].size() != 0) {
        occur_map[el].pop_back();
      }
      continue;
    }

    if (cache_size == 0) {
      continue;
    }

    if (occur_map[el].size() != 0) {
      if (cache.size() == cache_size) {
        if (pq.top().first > occur_map[el].back()) {
          cache.erase(pq.top().second);
          pq.pop();
          pq.push({occur_map[el].back(), el});
          cache.insert(el);
        }
      } else {
        pq.push({occur_map[el].back(), el});
        cache.insert(el);
      }

      occur_map[el].pop_back();
    }
  }

  return counter;
}
