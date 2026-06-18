#include "vec3.h"
#include <cassert>
#include <cmath>
#include <iostream>

int main() {
    std::cout << "Testing Vec3...\n";

    Vec3 a(1, 2, 3);
    Vec3 b(4, 5, 6);
    
    assert(a.x() == 1);
    assert(a.y() == 2);
    assert(a.z() == 3);
    
    Vec3 c = a + b;
    assert(c.x() == 5 && c.y() == 7 && c.z() == 9);
    
    Vec3 d = b - a;
    assert(d.x() == 3 && d.y() == 3 && d.z() == 3);
    
    float dp = dot(a, b);
    assert(dp == 32);  // 1*4 + 2*5 + 3*6
    
    Vec3 cp = cross(a, b);
    assert(cp.x() == -3);  // 2*6 - 3*5
    assert(cp.y() == 6);   // 3*4 - 1*6
    assert(cp.z() == -3);  // 1*5 - 2*4
    
    Vec3 e = 2.0f * a;
    assert(e.x() == 2 && e.y() == 4 && e.z() == 6);
    
    float len = a.length();
    assert(std::abs(len - std::sqrt(14)) < 1e-6);
    
    Vec3 u = unit_vector(a);
    assert(std::abs(u.length() - 1.0f) < 1e-6);
    
    std::cout << "All Vec3 tests passed!\n";
    return 0;
}
