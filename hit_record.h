#ifndef HIT_RECORD_H
#define HIT_RECORD_H

#include <vector>
#include <memory>

#include "vec3.h"
#include "aabb.h"
#include "ray.h"

class material;

class hit_record {
    public:
        point3 p;
        Vec3 normal;
        shared_ptr<material> mat;
        float t;
        float u;
        float v;
        bool front_face;

        void set_face_normal(const ray& r, const Vec3& outward_normal){
            front_face = dot(r.direction(), outward_normal) < 0;
            normal = front_face ? outward_normal : -outward_normal;
        }
};

class hittable {
    public:
        virtual ~hittable() = default;

        virtual bool hit (const ray& r, interval ray_t, hit_record& rec) const = 0;

        virtual aabb bounding_box() const = 0;
};
class hittable_list : public hittable {
    public:
        std::vector<shared_ptr<hittable>> objects;

        hittable_list() {}
        hittable_list(shared_ptr<hittable> object) { add(object); }

        void clear() { objects.clear(); }
        void add(shared_ptr<hittable> object){
            objects.push_back(object);
            bbox = aabb(bbox, object->bounding_box());
        }
        bool hit(const ray& r, interval ray_t, hit_record& rec) const override {
            hit_record temp_rec;
            bool hit_anything = false;

            auto closest_so_far = ray_t.max;

            for(const auto& object : objects) {
                if (object->hit(r, interval(ray_t.min, closest_so_far), temp_rec)) {
                    hit_anything = true;
                    closest_so_far = temp_rec.t;
                    rec = temp_rec;
                }
            }
            return hit_anything;
        }
        aabb bounding_box() const override { return bbox; }
    private:
        aabb bbox;
};
class translate : public hittable {
    public:
        translate(shared_ptr<hittable> p, const Vec3& displacement) : object(p), offset(displacement) {
            bbox = object->bounding_box() + offset;
        }
        bool hit(const ray& r, interval ray_t, hit_record& rec) const override {
            ray offset_r(r.origin() - offset, r.direction(), r.time());
            if(!object->hit(offset_r, ray_t, rec))
                return false;
            rec.p += offset;
            return true;
        }
        aabb bounding_box() const override { return bbox; }
    private:
        shared_ptr<hittable> object;
        Vec3 offset;
        aabb bbox;
};
class rotate_y : public hittable {
    public:
        rotate_y(shared_ptr<hittable> p, float angle) : object(p) {
            auto radians = degrees_to_radians(angle);
            sin_theta = sin(radians);
            cos_theta = cos(radians);
            bbox = object->bounding_box();

            point3 min(+INFINITY, +INFINITY, +INFINITY);
            point3 max(-INFINITY, -INFINITY, -INFINITY);
            for(int i = 0; i < 2; i++) {
                for(int j = 0; j < 2; j++) {
                    for(int k = 0; k < 2; k++) {
                        auto x = i * bbox.x.max + (1-i) * bbox.x.min;
                        auto y = j * bbox.y.max + (1-j) * bbox.y.min;
                        auto z = k * bbox.z.max + (1-k) * bbox.z.min;
                        auto newx = cos_theta * x + sin_theta * z;
                        auto newz = -sin_theta * x + cos_theta * z;
                        Vec3 tester(newx, y, newz);
                        auto xmin = fmin(min.x, tester.x);
                        auto xmax = fmax(max.x, tester.x);
                        auto ymin = fmin(min.y, tester.y);
                        auto ymax = fmax(max.y, tester.y);
                        auto zmin = fmin(min.z, tester.z);
                        auto zmax = fmax(max.z, tester.z);
                        point3 newmin(xmin, ymin, zmin);
                        point3 newmax(xmax, ymax, zmax);
                        min = newmin;
                        max = newmax;
                    }
                }
            }
            bbox = aabb(min, max);
        }
        bool hit(const ray& r, interval ray_t, hit_record& rec) const override {
            auto origin = point3(
                (cos_theta * r.origin().x) - (sin_theta * r.origin().z),
                r.origin().y,
                (sin_theta * r.origin().x) + (cos_theta * r.origin().z)
            );
            auto direction = Vec3(
                (cos_theta * r.direction().x) - (sin_theta * r.direction().z),
                r.direction().y,
                (sin_theta * r.direction().x) + (cos_theta * r.direction().z)
            );

            ray rotated_r(origin, direction, r.time());
            if(!object->hit(rotated_r, ray_t, rec));
                return false;
            rec.p = point3(
                (cos_theta * rec.p.x) + (sin_theta * rec.p.z),
                rec.p.y,
                (-sin_theta * rec.p.x) + (cos_theta * rec.p.z)
            );

            rec.normal = Vec3(
                (cos_theta * rec.normal.x) + (sin_theta * rec.normal.z),
                rec.normal.y,
                (-sin_theta * rec.normal.x) + (cos_theta * rec.normal.z)
            );

        }
        aabb bounding_box() const override { return bbox; }
    private:
        shared_ptr<hittable> object;
        float sin_theta;
        float cos_theta;
        aabb bbox;
};

#endif