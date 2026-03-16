#ifndef SPHERE_H
#define SPHERE_H

#include "hit_record.h"

// 简化版的球体
class sphere : public hittable {
    public:
        sphere(const point3& _center, float _radius, shared_ptr<material> _material) 
        : center1(_center), radius(_radius), mat(_material), is_moving(false) {
            auto rvec = Vec3(radius, radius, radius);
            bbox = aabb(center1 - rvec, center1 + rvec);
        }
        sphere(const point3& _center1,const point3& _center2, float _radius, shared_ptr<material> _material) 
        : center1(_center1), radius(_radius), mat(_material), is_moving(true) {
            auto rvec = Vec3(radius, radius, radius);
            aabb box1(_center1 - rvec, _center1 + rvec);
            aabb box2(_center2 - rvec, _center2 + rvec);
            bbox = aabb(box1, box2);
            center_vec = _center2 - _center1;
        }
        bool hit(const ray& r, interval ray_t, hit_record& rec) const override {
            point3 center = is_moving ? sphere_center(r.time()) : center1;
            Vec3 oc = center - r.origin();

            auto a = r.direction().length_squared();
            auto h = dot(r.direction(), oc);
            auto c = oc.length_squared() - radius*radius;
            auto discriminant = h * h - a * c;
            if (discriminant < 0)
                return false;
            auto sqrtd = sqrt(discriminant);

            auto root = (h - sqrtd) / a;
            if (!ray_t.surrounds(root)){
                root = (h + sqrtd) / a;
                if (!ray_t.surrounds(root))
                    return false;
            }
            rec.t = root;
            rec.p = r.at(rec.t);
            rec.mat = mat;
            Vec3 outward_normal = (rec.p - center) / radius;
            rec.set_face_normal(r, outward_normal);
            get_sphere_uv(outward_normal, rec.u, rec.v);
            return true;
        }
        aabb bounding_box() const override { return bbox; }
    private:
        point3 center1;
        float radius;
        shared_ptr <material> mat;
        bool is_moving;
        Vec3 center_vec;
        aabb bbox;
        point3 sphere_center(float time) const {
            return center1 + time * center_vec;
        }
        static void get_sphere_uv(const point3& p, float& u, float& v){
            auto theta = acos(-p.y);
            auto phi = atan2(-p.z, p.x) + pi;
            u = phi / (2 * pi);
            v = theta / pi;
        }
};

#endif