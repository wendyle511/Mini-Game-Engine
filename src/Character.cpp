#include "Character.hpp"

#include <climits>

namespace {
unsigned int normalizeValue(unsigned int value) {
    if (value > static_cast<unsigned int>(INT_MAX)) {
        return 0;
    }
    return value
}
}