#ifndef QUAD_H
#define QUAD_H

#include "hit_record.h"

// 简化版的四边形类
class quad : public hittable {
    public:
        quad(const point3& _Q, const Vec3& _u, const Vec3& _v, shared_ptr<material> m) : Q(_Q), u(_u), v(_v), mat(m) {
            auto n = cross(u, v);
            normal = unit_vector(n);
            D = dot(normal, Q);
            w = n / dot(n, n);
            set_bounding_box();
        }
        virtual void set_bounding_box() {
            bbox = aabb(Q, Q + u + v).pad();
        }
        aabb bounding_box() const override { return bbox; }
        bool hit(const ray& r, interval ray_t, hit_record& rec) const override {
            auto denom = dot(normal, r.direction());
            if(fabs(denom) < 1e-8)
                return false;
            auto t = (D - dot(normal, r.origin())) / denom;
            if(!ray_t.contains(t))
                return false;
            auto intersection = r.at(t);
            Vec3 planar_hitpt_vector = intersection - Q;
            auto alpha = dot(w, cross(planar_hitpt_vector, v));
            auto beta = dot(w, cross(u, planar_hitpt_vector));
            if(!is_interior(alpha, beta, rec))
                return false;
            rec.t = t;
            rec.p = intersection;
            rec.mat = mat;
            rec.set_face_normal(r, normal);  
            return true;
        }
        virtual bool is_interior(float a, float b, hit_record& rec) const {
            if ((a < 0) || (1 < a) || (b < 0) || (1 < b))
                return false;
            rec.u = a;
            rec.v = b;
            return true; 
        }
    private:
        point3 Q;
        Vec3 u, v;
        Vec3 w;
        Vec3 normal;
        float D;
        shared_ptr<material> mat;
        aabb bbox; 
};
inline shared_ptr<hittable_list> box (const point3& a, const point3& b, shared_ptr<material> mat) {
    auto sides = make_shared<hittable_list> ();
    auto min = point3(fmin(a.x, b.x), fmin(a.y, b.y), fmin(a.z, b.z));
    auto max = point3(fmax(a.x, b.x), fmax(a.y, b.y), fmax(a.z, b.z));
    auto dx = Vec3(max.x - min.x, 0, 0);
    auto dy = Vec3(0, max.y - min.y, 0);
    auto dz = Vec3(0, 0, max.z - min.z);
    sides->add(make_shared<quad>(point3(min.x, min.y, max.z),  dx,  dy, mat)); // 前
    sides->add(make_shared<quad>(point3(max.x, min.y, max.z), -dz,  dy, mat)); // 右
    sides->add(make_shared<quad>(point3(max.x, min.y, min.z), -dx,  dy, mat)); // 后
    sides->add(make_shared<quad>(point3(min.x, min.y, min.z),  dz,  dy, mat)); // 左
    sides->add(make_shared<quad>(point3(min.x, max.y, max.z),  dx, -dz, mat)); // 顶
    sides->add(make_shared<quad>(point3(min.x, min.y, min.z),  dx,  dz, mat)); // 底
    return sides;
}

#endif