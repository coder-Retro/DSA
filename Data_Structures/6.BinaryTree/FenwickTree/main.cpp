#include <iostream>
#include "tree.h"
using namespace std;

int main() {
    Fenwick fw({1, 2, 3, 4, 5});
    // query: prefix sums
    cout << "query(2) = " << fw.query(2) << "\n";       // expect 3
    cout << "query(5) = " << fw.query(5) << "\n";       // expect 15
    // range: sum of a segment
    cout << "range(2,4) = " << fw.range(2, 4) << "\n";  // expect 9
    // add: array becomes {1,2,10,4,5}
    fw.add(3, 7);
    cout << "query(4) after add(3,7) = " << fw.query(4) << "\n";       // expect 17
    cout << "range(2,4) after add(3,7) = " << fw.range(2, 4) << "\n";  // expect 16
    return 0;
}