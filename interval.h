#ifndef INTERVAL_H
#define INTERVAL_H

#include <cmath>

// 简化的范围类
class interval{
    public:

        float min, max;
        interval() : min(+INFINITY), max(-INFINITY) {}
        interval(float _min, float _max) : min(_min), max(_max) {}
        interval(const interval& a, const interval& b) : min(fmin(a.min, b.min)), max(fmax(a.max, b.max)) {}

        float size() const{
            return max - min;
        }
        interval expand(float delta) const {
            auto padding = delta / 2;
            return interval(min - padding, max + padding);
        }
        bool contains(float x) const{
            return min <= x && x <= max; 
        }
        bool surrounds(float x) const{
            return min < x && x < max;
        }
        float clamp(float x) const{
            if(x < min)
                return min;
            if(x > max)
                return max;
            return x;
        }
        static const interval empty, universe;
};

const interval interval::empty = interval(+INFINITY, -INFINITY);
const interval interval::universe = interval(-INFINITY, +INFINITY);
interval operator+(const interval& ival, float displacement) {
    return interval(ival.min + displacement, ival.max + displacement);
}
interval operator+(float displacement, const interval& ival) {
    return ival + displacement;
}

#endif