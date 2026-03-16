#ifndef VEC3_H
#define VEC3_H

#include <algorithm>
#include <math.h>

#include "rtweekend.h"

// 简单的3D向量类
class Vec3 {
    public:
        float x, y, z;
        Vec3(float x=0, float y=0, float z=0) : x(x), y(y), z(z) {}
    
        float find(int n) const {
            if(n == 0)
                return x;
            else if(n == 1)
                return y;
            else 
                return z;
        }
    
        Vec3 operator - () const { return Vec3(-x, -y, -z); }
        Vec3& operator += (const Vec3& v) {
            x += v.x;
            y += v.y;
            z += v.z;
            return *this;
        }
        Vec3& operator *= (double t){
            x *= t;
            y *= t;
            z *= t;
            return *this;
        }
        Vec3& operator /= (double t){
            return *this *= 1/t;
        }
        float length_squared() const {
            return x*x + y*y + z*z; 
        }
        float length() const {
            return sqrt(length_squared());
        }
        bool near_zero() const {
            auto s = 1e-8;
            return (fabs(x) < s) && (fabs(y) < s) && (fabs(z) < s);
        }
        static Vec3 random() {
            return Vec3(random_float(), random_float(), random_float());
        }
        static Vec3 random(float min, float max) {
            return Vec3(random_float(min, max), random_float(min, max), random_float(min, max));
        }
    };
    
    using point3 = Vec3;
    
    inline std::ostream& operator << (std::ostream& out, const Vec3& v){
        return out << v.x << ' ' << v.y << ' ' << v.z;
    }
    inline Vec3 operator + (const Vec3& u, const Vec3& v){
        return Vec3(u.x + v.x, u.y + v.y, u.z + v.z);
    }
    inline Vec3 operator - (const Vec3& u, const Vec3& v){
        return Vec3(u.x - v.x, u.y - v.y, u.z - v.z);
    }
    inline Vec3 operator * (const Vec3& u, const Vec3& v){
        return Vec3(u.x * v.x, u.y * v.y, u.z * v.z);
    }
    inline Vec3 operator * (float t, const Vec3& v){
        return Vec3(t * v.x, t * v.y, t * v.z);
    }
    inline Vec3 operator * (const Vec3& v, float t){
        return t * v;
    }
    inline Vec3 operator / (const Vec3& v, float t){
        return v * (1 / t);
    }
    inline float dot (const Vec3& u, const Vec3& v){
        return (u.x * v.x + u.y * v.y + u.z * v.z);
    }
    inline Vec3 cross (const Vec3& u, const Vec3& v){
        return Vec3(u.y * v.z - u.z * v.y, 
                    u.z * v.x - u.x * v.z,
                    u.x * v.y - u.y * v.x);
    }
    inline Vec3 unit_vector(const Vec3& v){
        return v / v.length();
    }
    inline Vec3 random_in_unit_disk() {
        while(true) {
            auto p = Vec3(random_float(-1, 1), random_float(-1, 1), 0);
            if (p.length_squared() < 1)
                return p;
        }
    }
    inline Vec3 random_in_unit_sphere() {
        while (true) {
            auto p = Vec3::random(-1, 1);
            if (p.length_squared() < 1)
                return p;
        }
    }
    inline Vec3 random_unit_vector() {
        return unit_vector(random_in_unit_sphere());
    }
    inline Vec3 random_on_hemisphere(const Vec3& normal) {
        Vec3 on_unit_sphere = random_unit_vector();
        if (dot(on_unit_sphere, normal) > 0.0)
            return on_unit_sphere;
        else
            return -on_unit_sphere;
    }
    inline Vec3 reflect(const Vec3& v, const Vec3& n) {
        return v - 2 * dot(v, n) * n;
    }
    inline Vec3 refract(const Vec3& uv, const Vec3& n, float etai_over_etat) {
        auto cos_theta = fmin(dot(-uv, n), 1.0);
        Vec3 r_out_perp = etai_over_etat * (uv + cos_theta * n);
        Vec3 r_out_parallel = -sqrt(fabs(1.0 - r_out_perp.length_squared())) * n;
        return r_out_perp + r_out_parallel;
    }

#endif