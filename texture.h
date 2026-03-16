#ifndef TEXTURE_H
#define TEXTURE_H

#include "color.h"
#include "rtw_stb_image.h"
#include "perlin.h"

// 纹理类
class texture {
    public:
        virtual ~texture() = default;
        virtual color value(float u, float v, const point3& p) const = 0;
};
class solid_color : public texture {
    public:
        solid_color(const color& c) : color_value(c) {}
        solid_color(float red, float green, float blue) : solid_color(color(red, green, blue)) {}
        color value(float u, float v, const point3& p) const override {
            return color_value;
        }
    private:
        color color_value;
};
class checker_texture : public texture {
    public:
        checker_texture(float _scale, shared_ptr<texture> _even, shared_ptr<texture> _odd) : inv_scale(1.0 / _scale), even(_even), odd(_odd) {}
        checker_texture(float _scale, const color& c1, const color& c2) : inv_scale(1.0 / _scale), even(make_shared<solid_color>(c1)), odd(make_shared<solid_color>(c2)) {}
        color value(float u, float v, const point3& p) const override {
            auto xInteger = int(std::floor(inv_scale * p.x));
            auto yInteger = int(std::floor(inv_scale * p.y));
            auto zInteger = int(std::floor(inv_scale * p.z));
            bool isEven = (xInteger + yInteger + zInteger) % 2 == 0;
            return isEven ? even->value(u, v, p) : odd->value(u, v, p);
        }
    private:
        float inv_scale;
        shared_ptr<texture> even;
        shared_ptr<texture> odd;
};
class image_texture : public texture {
    public:
        image_texture(const char* filename) : image(filename) {}
        color value(float u, float v, const point3& p) const override {
            if(image.height() <= 0)
                return color(0, 1, 1);
            u = interval(0, 1).clamp(u);
            v = 1.0 - interval(0, 1).clamp(v);
            auto i = int(u * image.width());
            auto j = int(v * image.height());
            auto pixel = image.pixel_data(i, j);
            auto color_scale = 1.0 / 255.0;
            return color(color_scale * pixel[0], color_scale * pixel[1], color_scale * pixel[2]);
        }
    private:
        rtw_image image;
};
class noise_texture : public texture {
    public:
        noise_texture() {}
        noise_texture(float sc) : scale(sc) {}
        color value(float u, float v, const point3& p) const override {
            auto s = scale * p;
            return color(1, 1, 1) * 0.5 * (1 + sin(s.z + 10 * noise.turb(s, 7)));
        }
    private:
        perlin noise;
        float scale;
};

#endif