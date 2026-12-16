#include "7.4-minivec.hpp"
#include <iostream>

int main() {
  my::vector<int> my_vec;

  for (auto i = 0; i < 10; ++i)
    my_vec.push_back(i);

  for (const auto& val : my_vec)
    std::cout << val << ' ';
  std::cout << '\n';
}
