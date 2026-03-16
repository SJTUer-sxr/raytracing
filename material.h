#ifndef MATERIAL_H
#define MATERIAL_H

#include <memory>

#include "hit_record.h"
#include "vec3.h"
#include "color.h"
#include "texture.h"
#include "hit_record.h"

// 材质类
class material {
    public:
        virtual ~material() = default;

        virtual color emitted(float u, float v, const point3& p) const {
            return color(0, 0, 0);
        }

        virtual bool scatter(
            const ray& r_in, const hit_record& rec, color& attenuation, ray& scattered) const = 0;
};
class lambertian : public material {
    public:
        lambertian(const color& a) : albedo(make_shared<solid_color>(a)) {}
        lambertian(shared_ptr<texture> a) : albedo(a) {}
        bool scatter (const ray& r_in, const hit_record& rec, color& attenuation, ray& scattered) const override{
            auto scatter_direction = rec.normal + random_unit_vector();
            if(scatter_direction.near_zero())
                scatter_direction = rec.normal;
            scattered = ray(rec.p, scatter_direction, r_in.time());
            attenuation = albedo->value(rec.u, rec.v, rec.p);
            return true;
        }
    private:
        shared_ptr<texture> albedo;
};
class metal : public material {
    public:
        metal(const color& a, float f) : albedo(a), fuzz(f < 1 ? f : 1) {}
        bool scatter(const ray& r_in, const hit_record& rec, color& attenuation, ray& scattered) const override {
            Vec3 reflected = reflect(unit_vector(r_in.direction()), rec.normal);
            scattered = ray(rec.p, reflected + fuzz * random_in_unit_sphere(), r_in.time());
            attenuation = albedo;
            return (dot(scattered.direction(), rec.normal) > 0);
        }
    private:
        color albedo;
        float fuzz;
};
class dielectric : public material {
    public:
        dielectric(float index_of_refraction) : ir(index_of_refraction) {}
        bool scatter(const ray& r_in, const hit_record& rec, color& attenuation, ray& scattered) const override {
            attenuation = color(1.0, 1.0, 1.0);
            double refraction_ratio = rec.front_face ? (1.0 / ir) : ir;
            Vec3 unit_direction = unit_vector(r_in.direction());
            float cos_theta = fmin(dot(-unit_direction, rec.normal), 1.0);
            float sin_theta = sqrt(1.0 - cos_theta * cos_theta);
            bool cannot_refract = refraction_ratio * sin_theta > 1.0;
            Vec3 direction;
            
            if (cannot_refract || reflectance(cos_theta, refraction_ratio) > random_float())
                direction = reflect(unit_direction, rec.normal);
            else
                direction = refract(unit_direction, rec.normal, refraction_ratio);
            scattered = ray(rec.p, direction, r_in.time());
            return true;
        }
    private:
        float ir;
        static float reflectance(float cosine, float ref_idx) {
            auto r0 = (1 - ref_idx) / (1 + ref_idx);
            r0 = r0 * r0;
            return r0 + (1 - r0) * pow((1 - cosine), 5);
        }
};
class diffuse_light : public material {
    public:
        diffuse_light(shared_ptr<texture> a) : emit(a) {}
        diffuse_light(const color& c) : emit(make_shared<solid_color>(c)) {}
        bool scatter(const ray& r_in, const hit_record& rec, color& attenuation, ray& scatterrd) const override {
            return false;
        }
        color emitted(float u, float v, const point3& p) const override {
            return emit->value(u, v, p);
        }
    private:
        shared_ptr<texture> emit;
};
class isotropic : public material {
    public:
        isotropic(const color& c) : albedo(make_shared<solid_color>(c)) {}
        isotropic(shared_ptr<texture> a) : albedo(a) {}

        bool scatter(const ray& r_in, const hit_record& rec, color& attenuation, ray& scattered)
        const override {
            scattered = ray(rec.p, random_unit_vector(), r_in.time());
            attenuation = albedo->value(rec.u, rec.v, rec.p);
            return true;
        }
    private:
        shared_ptr<texture> albedo;
};

#endif