#include <gtest/gtest.h>
#include "cache.hpp"
#include <algorithm>

TEST(IdealCache, EmptyInput) {
  std::vector<int> v{};
  EXPECT_EQ(ideal_cache_comp(v, 3), 0);
}

TEST(IdealCache, ZeroCacheSize) {
  std::vector<int> v{1,2,1,2,3,1};
  EXPECT_EQ(ideal_cache_comp(v, 0), 0);
}

TEST(IdealCache, LargeCacheHoldsAllUnique) {
  std::vector<int> v{1,2,3,1,2,1};
  EXPECT_EQ(ideal_cache_comp(v, 3), 3);
}

TEST(IdealCache, KnownSequenceBelady) {
  std::vector<int> v{1,2,1,3,1,2};
  EXPECT_EQ(ideal_cache_comp(v, 2), 3);
}

TEST(IdealCache, SingleRepeatedElement) {
  std::vector<int> v{7,7,7,7};
  EXPECT_EQ(ideal_cache_comp(v, 1), 3);
}
