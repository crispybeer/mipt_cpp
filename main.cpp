#include "cache.hpp"
#include <iostream>
#include <vector>

struct Item {
  int id;
  int value;
  Item() = default;
  Item(int i): id(i), value(i * 10) {
  }
};

auto slow = [](int k) {
  return Item(k);
};

int main() {
  int n = 0;
  int m = 0;
  
  std::cin >> n >> m;
  cache_t<Item, int> c(m);
  std::vector<int> inp_vec;

  int counter = 0;
  for (int i = 0; i < n; ++i) {
    int inp = 0;
    std::cin >> inp;
    inp_vec.push_back(inp);
    counter += static_cast<int>(c.lookup_update(inp, slow));
  }

  std::cout << "ideal cache references: " << ideal_cache_comp<int>(inp_vec, m) << "\n";
  std::cout << "cached references: " << counter << "\n";
}