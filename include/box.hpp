#include <algorithm>
#include <map>
#include <set>
#include <string>
#include <unordered_set>
#include <utility>
#include <vector>

#ifndef _BOX_HPP_
#define _BOX_HPP_

namespace BSPACE {

class tracker;

class structure {
public:
  enum direction { RIGHT, LEFT, UP, DOWN };

private:
  bool movable = true;
  std::pair<int, int> origin_location;
  // 结构体方块的偏移向量
  std::set<std::pair<int, int>> location_vectors;
  // 边缘方块的偏移向量,在结构体构造或增添/删除方块时更新
  std::vector<std::set<std::pair<int, int>>> edge_vectors;

  tracker *belong = nullptr;

  void update_edge();
  void unconditionally_move(direction dir);

public:
  void print_location() const;
  void print_edge() const;
  void print_edge(direction dir) const;
  void add_block(const std::pair<int, int> &loc);
  void remove_block(const std::pair<int, int> &loc);
  void bind_to_tracker(tracker &track);
  void set_movable(bool val);
  tracker *unbind();
  structure *move_once(direction dir);
  structure();
  structure(const std::pair<int, int> &loc);
  void test_move(direction dir);
};

class tracker {
private:
  std::map<std::pair<int, int>, structure *> loc2struct;

public:
  void add_block(const std::pair<int, int> &loc, structure *const sturc);
  void remove_block(const std::pair<int, int> &loc);
  structure *get_structure(const std::pair<int, int> &loc) {
    if (loc2struct.count(loc) == 0) {
      return nullptr;
    }
    return loc2struct[loc];
  }
};
} // namespace BSPACE

#endif
