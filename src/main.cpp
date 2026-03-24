#include "box.hpp"
#include <iostream>
#include <ostream>
using namespace std;

int main() {
  BSPACE::structure s1{{0, 0}}, s2{{1, 0}}, s3{{5, 0}};
  BSPACE::tracker t1;
  s3.bind_to_tracker(t1);
  s3.set_movable(false);
  s1.bind_to_tracker(t1);
  s1.add_block({0, 1});
  s1.add_block({1, 1});
  s1.add_block({2, 1});
  s1.add_block({2, 0});

  s2.add_block({1, -1});
  s2.add_block({2, -1});
  s2.add_block({3, -1});
  s2.add_block({3, 0});
  s2.bind_to_tracker(t1);

  s1.print_location();
  cout << endl;
  s2.print_location();
  cout << endl;

  s1.move_once(BSPACE::structure::RIGHT);
  s1.print_location();
  cout << endl;
  s2.print_location();
  cout << endl;
  s1.move_once(BSPACE::structure::RIGHT);
  s1.print_location();
  cout << endl;
  s2.print_location();
  cout << endl;
}
