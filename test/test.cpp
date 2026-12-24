#include "soft_assert.hpp"

void test_simplicial_complex();

int main() {
    test_simplicial_complex();
    return soft_assert::failed ? -1 : 0;
}
