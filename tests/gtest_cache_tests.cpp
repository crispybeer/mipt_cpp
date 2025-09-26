#include <gtest/gtest.h>
#include "cache.hpp"
#include <algorithm>

struct Item {
  int id;
  int value;
  Item() = default;
  Item(int i): id(i), value(i * 10) {
  }
};

TEST(CacheBasic, MissAndColdInsert) {
  cache_t<Item,int> c(5);
  auto slow = [](int k) {
    return Item(k);
  };

  bool hit = c.lookup_update(1, slow);
  EXPECT_FALSE(hit);
  EXPECT_EQ(c.coldList_.size(), 1u);
  EXPECT_EQ(c.coldHash_.count(1), 1u);
  EXPECT_EQ(c.coldList_.front().id, 1);
}

TEST(CacheCold, HitMovesToFront) {
  cache_t<Item,int> c(5);
  auto slow = [](int k) {
    return Item(k);
  };

  c.lookup_update(1, slow);
  c.lookup_update(2, slow);
  c.lookup_update(3, slow);
  EXPECT_EQ(c.coldList_.size(), c.coldSize_);
  EXPECT_EQ(c.coldList_.front().id, 3);

  bool hit = c.lookup_update(2, slow);
  EXPECT_TRUE(hit);
  EXPECT_EQ(c.coldList_.front().id, 2);
}

TEST(CacheBuffer, ColdToBufferThenPromoteToHot) {
  cache_t<Item,int> c(5);
  auto slow = [](int k){ return Item(k); };

  c.lookup_update(1, slow);
  c.lookup_update(2, slow);
  c.lookup_update(3, slow);
  c.lookup_update(4, slow); // pushes old cold.back() (id==1) to buffer

  EXPECT_EQ(c.coldList_.size(), c.coldSize_);
  EXPECT_EQ(c.buffer_.size(), 1u);
  EXPECT_EQ(c.bufferHash_.count(1), 1u);
  EXPECT_EQ(c.coldList_.front().id, 4);

  bool hit_buf = c.lookup_update(1, slow); // promotes to hot
  EXPECT_FALSE(hit_buf);
  EXPECT_EQ(c.bufferHash_.count(1), 0u);
  EXPECT_EQ(std::find(c.buffer_.begin(), c.buffer_.end(), 1), c.buffer_.end());
  EXPECT_EQ(c.hotList_.size(), 1u);
  EXPECT_EQ(c.hotHash_.count(1), 1u);
}

TEST(CacheHot, HitAndEviction) {
  cache_t<Item,int> c(5);
  auto slow = [](int k){
    return Item(k);
  };

  c.lookup_update(1, slow);
  c.lookup_update(2, slow);
  c.lookup_update(3, slow);
  c.lookup_update(4, slow);
  c.lookup_update(1, slow); // promote 1 to hot

  c.lookup_update(5, slow); // push another into buffer
  c.lookup_update(2, slow); // promote 2 -> hot

  EXPECT_EQ(c.hotList_.size(), c.hotSize_);
  EXPECT_EQ(c.hotList_.front().id, 2);
  EXPECT_EQ(c.hotList_.back().id, 1);

  c.lookup_update(6, slow);
  c.lookup_update(3, slow); // promote 3 -> should evict older hot if hot was full

  EXPECT_EQ(c.hotList_.size(), c.hotSize_);
  EXPECT_EQ(c.hotHash_.count(1), 0u); // 1 should be evicted
}
