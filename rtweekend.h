#ifndef RTWEEKEND_H
#define RTWEEKEND_H

#include <cmath>
#include <cstdlib>
#include <limits>
#include <memory>

using std::shared_ptr;
using std::make_shared;
using std::sqrt;

const float infinity = std::numeric_limits<float>::infinity();
const float pi = 3.1415926535897932385;

inline float degrees_to_radians(float degrees){
    return degrees * pi / 180.0;
}
inline float random_float(){
    return rand() / (RAND_MAX + 1.0);
}
inline float random_float(float min, float max){
    return min + (max - min) * random_float();
}
inline int random_int(int min, int max){
    return int(random_float(min, max+1));
}

#endif