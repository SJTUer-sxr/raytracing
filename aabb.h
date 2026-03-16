#ifndef AABB_H
#define AABB_H

#include "interval.h"
#include "vec3.h"
#include "ray.h"

// 简化版的包围盒
class aabb{
    public:
        interval x, y, z;
        aabb() {}
        aabb(const interval& ix, const interval& iy, const interval& iz) : x(ix), y(iy), z(iz) {
            pad_to_minimums();
        }
        aabb(const aabb& box0, const aabb& box1) {
            x = interval(box0.x, box1.x);
            y = interval(box0.y, box1.y);
            z = interval(box0.z, box1.z);
        }
        aabb pad() {
            float delta = 0.0001;
            interval new_x = (x.size() >= delta) ? x : x.expand(delta);
            interval new_y = (y.size() >= delta) ? y : y.expand(delta);
            interval new_z = (z.size() >= delta) ? z : z.expand(delta);
            return aabb(new_x, new_y, new_y);
        }
        aabb(const point3& a, const point3& b) {
            x = interval(fmin(a.x, b.x), fmax(a.x, b.x));
            y = interval(fmin(a.y, b.y), fmax(a.y, b.y));
            z = interval(fmin(a.z, b.z), fmax(a.z, b.z));
            pad_to_minimums();
        }
        const interval& axis(int n) const {
            if (n == 1)
                return y;
            if (n == 2)
                return z;
            return x; 
        }
        bool hit(const ray& r, interval ray_t) const {
            for(int a = 0; a < 3; a++){
                auto invD = 1 / r.direction().find(a);
                auto orig = r.origin().find(a);
                auto t0 = (axis(a).min - orig) * invD;
                auto t1 = (axis(a).max - orig) * invD;
                if(invD < 0)
                    std::swap(t0, t1);
                if(t0 > ray_t.min)
                    ray_t.min = t0;
                if(t1 < ray_t.max)
                    ray_t.max = t1;
                if(ray_t.max <= ray_t.min)
                    return false;
            }
            return true;
        }
        int longest_axis() const {
            if(x.size() > y.size())
                return x.size() > z.size() ? 0 : 2;
            else
                return y.size() > z.size() ? 1 : 2;
        }
        static const aabb empty, universe;
    private:
        void pad_to_minimums() {
            float delta = 0.0001;
            if(x.size() < delta) x = x.expand(delta);
            if(y.size() < delta) y = y.expand(delta);
            if(z.size() < delta) z = z.expand(delta);
        }
};
const aabb aabb::empty = aabb(interval::empty, interval::empty, interval::empty);
const aabb aabb::universe = aabb(interval::universe, interval::universe, interval::universe);
aabb operator+(const aabb& bbox, const Vec3& offset) {
    return aabb(bbox.x + offset.x, bbox.y + offset.y, bbox.z + offset.z);
}
aabb operator+(const Vec3& offset, const aabb& bbox) {
    return bbox + offset;
}

#endif