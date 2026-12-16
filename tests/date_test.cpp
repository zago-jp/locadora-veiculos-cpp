#include "date.hpp"
#include <cassert>

int main() {
    assert(!isValidDate({31, 2, 2025}, 2026));
    assert(!isValidDate({29, 2, 1900}, 2026));
    assert(isValidDate({29, 2, 2000}, 2026));
    assert(days_between({28, 2, 2025}, {1, 3, 2025}) == 1);
    assert(days_between({28, 2, 2024}, {1, 3, 2024}) == 2);
    assert(days_between({31, 12, 2025}, {1, 1, 2026}) == 1);
    assert(days_between({1, 3, 2025}, {1, 3, 2025}) == 1);
    assert(days_between({1, 3, 2025}, {28, 2, 2025}) < 0);
}
