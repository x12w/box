#include "box.hpp"
#include <iostream>
#include <ostream>
using namespace std;

int main() {
  BSPACE::structure s1;
  s1.add_block({2, 5});
  s1.add_block({4, 6});
  s1.add_block({1, 0});
  s1.print_location();
  cout << endl;
  s1.print_edge();
  cout << endl;
  s1.remove_block({2, 0});
  s1.print_location();
  cout << endl;
  s1.print_edge();
  cout << endl;
  s1.remove_block({1, 0});
  s1.print_location();
  cout << endl;
  s1.print_edge();
  cout << endl;
  BSPACE::tracker t1;
  s1.bind_to_tracker(t1);

  cout << "test tracker" << endl;

  t1.get_structure({4, 6})->print_location();
  cout << endl;

  s1.add_block({199, 45});
  s1.add_block({344, 415});

  t1.get_structure({4, 6})->print_location();

  cout << endl;

  t1.get_structure({199, 45})->print_edge();

  cout << endl;

  t1.get_structure({199, 45})->print_edge(BSPACE::structure::UP);
}
