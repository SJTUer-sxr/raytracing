#ifndef RAY_H
#define RAY_H

#include "vec3.h"

// 简单的光线类
class ray{
    public:
        ray() {}
        ray(const point3& origin, const Vec3& direction) : orig(origin), dir(direction), tm(0) {}
        ray(const point3& origin, const Vec3& direction, float time) : orig(origin), dir(direction), tm(time) {}
        const point3& origin() const { return orig;}
        const Vec3& direction() const { return dir;}
        float time() const { return tm; }
        point3 at(float t) const {
            return orig + t * dir; 
        }
    private:
        point3 orig;
        Vec3 dir;
        float tm;
};

#endif