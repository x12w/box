#include "box.hpp"
#include <iostream>
using namespace std;

int main() {
  BSPACE::structure s1({0, 0});
  s1.add_block({2, 5});
  s1.add_block({4, 6});
  s1.print_location();
  cout << endl;
  s1.print_edge();
  cout << endl;
}
