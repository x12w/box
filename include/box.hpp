#include <set>
#include <unordered_set>
#include <utility>
#include <vector>

#ifndef _BOX_HPP_
#define _BOX_HPP_

namespace BSPACE {
class structure {
private:
  std::pair<int, int> origin_location;
  // 结构体方块的偏移向量
  std::set<std::pair<int, int>> location_vectors;
  // 边缘方块的偏移向量,在结构体构造或增添/删除方块时更新
  std::set<std::pair<int, int>> edge_vectors;

  void update_edge();

public:
  void print_location() const;
  void print_edge() const;
  void add_block(const std::pair<int, int> &loc);
  void remove_block(const std::pair<int, int> &loc);
  structure();
  structure(const std::pair<int, int> &loc);
};
} // namespace BSPACE

#endif
