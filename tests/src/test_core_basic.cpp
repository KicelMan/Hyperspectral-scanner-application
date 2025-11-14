#include <cassert>

#include "hyperspectral/core/HyperCube.hpp"

int main() {
    hyperspectral::core::HyperCube cube(4, 3, 2);

    assert(!cube.isEmpty());
    assert(cube.width() == 4);
    assert(cube.height() == 3);
    assert(cube.bands() == 2);

    cube.set(1, 1, 1, 5.0f);
    const float value = cube.at(1, 1, 1);
    assert(value == 5.0f);

    return 0;
}
