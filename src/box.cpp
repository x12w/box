#include "box.hpp"
#include <iostream>
#include <utility>
#include <vector>

namespace BSPACE {
void structure::print_location() const {
  for (const auto &vec : location_vectors) {
    std::cout << "(" << origin_location.first + vec.first << ","
              << origin_location.second + vec.second << ") ";
  }
}

void structure::print_edge() const {
  for (const auto &vec : edge_vectors) {
    std::cout << "(" << origin_location.first + vec.first << ","
              << origin_location.second + vec.second << ") ";
  }
}

void structure::add_block(const std::pair<int, int> &loc) {
  location_vectors.insert(
      {loc.first - origin_location.first, loc.second - origin_location.second});
  update_edge();
}

void structure::update_edge() {
  for (const auto &vec : location_vectors) {
    edge_vectors.insert({vec.first + 1, vec.second});
    edge_vectors.insert({vec.first - 1, vec.second});
    edge_vectors.insert({vec.first, vec.second + 1});
    edge_vectors.insert({vec.first, vec.second - 1});
  }
}

structure::structure() : structure({0, 0}) {}

structure::structure(const std::pair<int, int> &loc)
    : origin_location(loc), location_vectors({{0, 0}}) {
  update_edge();
}
} // namespace BSPACE
