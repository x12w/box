#include "box.hpp"
#include <algorithm>
#include <iostream>
#include <utility>
#include <vector>

namespace BSPACE {

// class structure

void structure::update_edge() {
  for (auto &dir : edge_vectors) {
    dir.clear();
  }

  for (const auto &vec : location_vectors) {
    edge_vectors[structure::RIGHT].insert({vec.first + 1, vec.second});
    edge_vectors[structure::LEFT].insert({vec.first - 1, vec.second});
    edge_vectors[structure::UP].insert({vec.first, vec.second + 1});
    edge_vectors[structure::DOWN].insert({vec.first, vec.second - 1});
  }
}

void structure::unconditionally_move(structure::direction dir) {
  switch (dir) {
  case RIGHT:
    origin_location.first++;
    break;
  case LEFT:
    origin_location.first--;
    break;
  case UP:
    origin_location.second++;
    break;
  case DOWN:
    origin_location.second--;
    break;
  default:
    std::cerr << "ERROR:option not exist, move failed" << std::endl;
  }
}

void structure::print_location() const {
  for (const auto &vec : location_vectors) {
    std::cout << "(" << origin_location.first + vec.first << ","
              << origin_location.second + vec.second << ") ";
  }
}

void structure::print_edge() const {
  for (const auto &dir : edge_vectors) {
    for (const auto &vec : dir) {
      std::cout << "(" << origin_location.first + vec.first << ","
                << origin_location.second + vec.second << ") ";
    }
  }
}

void structure::print_edge(structure::direction dir) const {
  for (const auto &vec : edge_vectors[dir]) {
    std::cout << "(" << origin_location.first + vec.first << ","
              << origin_location.second + vec.second << ") ";
  }
}

void structure::add_block(const std::pair<int, int> &loc) {
  if (belong != nullptr) {
    if (belong->get_structure({origin_location.first + loc.first,
                               origin_location.second + loc.second}) !=
        nullptr) {
      std::cerr << "ERROR:block already exist in the tracker,can't add it to "
                   "the structure"
                << std::endl;
      return;
    }
  }

  if (belong != nullptr) {
    belong->add_block({origin_location.first + loc.first,
                       origin_location.second + loc.second},
                      this);
  }

  location_vectors.insert(
      {loc.first - origin_location.first, loc.second - origin_location.second});
  update_edge();
}

void structure::remove_block(const std::pair<int, int> &loc) {
  if (location_vectors.count(loc) == 0) {
    std::cerr << "ERROR:block does't exist, remove failed" << std::endl;
    return;
  }

  if (belong != nullptr) {
    belong->remove_block({origin_location.first + loc.first,
                          origin_location.second + loc.second});
  }

  location_vectors.erase(loc);
  update_edge();
}

void structure::bind_to_tracker(tracker &track) {
  for (const auto &vec : location_vectors) {
    if (track.get_structure({origin_location.first + vec.first,
                             origin_location.second + vec.second}) != nullptr) {
      std::cerr << "ERROR:block already exist in this tracker, bind failed"
                << std::endl;
      return;
    }
  }

  for (const auto &vec : location_vectors) {
    track.add_block({origin_location.first + vec.first,
                     origin_location.second + vec.second},
                    this);
  }
  belong = &track;
}

structure::structure(const std::pair<int, int> &loc)
    : origin_location(loc), location_vectors({{0, 0}}), edge_vectors(4) {
  update_edge();
}

structure::structure() : structure({0, 0}) {}

// class tracker

void tracker::add_block(const std::pair<int, int> &loc,
                        structure *const struc) {
  if (loc2struct.count(loc) != 0) {
    std::cerr << "ERROR:block already exist, add failed" << std::endl;
    return;
  }
  loc2struct[loc] = struc;
}

void tracker::remove_block(const std::pair<int, int> &loc) {
  if (loc2struct.count(loc) == 0) {
    std::cerr << "ERROR:block not exist, remove failed" << std::endl;
    return;
  }
  loc2struct.erase(loc);
}
} // namespace BSPACE
