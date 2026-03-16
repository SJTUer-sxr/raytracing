#ifndef CAMERA_H
#define CAMERA_H

#include <iostream>

#include "color.h"
#include "hit_record.h"
#include "material.h"

// 光线追踪主函数
class camera {
    public:
        float aspect_ratio = 1.0;  // 图像宽度与高度的比例
        int image_width = 100;  // 渲染图像的像素宽度
        int samples_per_pixel = 10;  // 每个像素的随机采样
        int max_depth = 10;  // 场景中光线反弹的最大次数
        color background;  // 背景颜色

        float vfov = 90;  // 垂直视角
        point3 lookfrom = point3(0, 0, -1);  // 相机查看的位置
        point3 lookat = point3(0, 0, 0);  // 相机正在查看的点
        Vec3 vup = Vec3(0, 1, 0);  // 相机相对的向上方向

        float defocus_angle = 0;  // 通过每个像素的光线的变化角度
        float focus_dist = 10;  // 从相机观察点到完美对焦平面的距离
        void render (const hittable& world){
            initialize();
            std::cout << "P3\n" << image_width << ' ' << image_height << "\n255\n";

            for (int j = 0; j < image_height; j++) {
                std::clog << "\rScanlines remaining: " << (image_height - j) << ' ' << std::flush;            
                for (int i = 0; i < image_width; i++) {
                    color pixel_color(0, 0, 0);
                    for(int sample = 0;sample < samples_per_pixel; sample++){
                        ray r = get_ray(i, j);
                        pixel_color += ray_color(r, max_depth, world);
                    }
                    write_color(std::cout, pixel_color, samples_per_pixel);
                }   
            }
        std::clog << " \rDone.            \n"; 
        }
    private:
        int image_height;  // 渲染图像的高度
        point3 center;  // 相机中心
        point3 pixel00_loc;  // 像素的位置
        Vec3 pixel_delta_u;  // 向右的像素偏移
        Vec3 pixel_delta_v;  // 下方的像素偏移
        Vec3 u, v, w;  // 相机坐标系的基向量
        Vec3 defocus_disk_u;  // 失焦盘的水平半径
        Vec3 defocus_disk_v;  // 失焦盘的垂直半径
        void initialize() {
            // Image
            image_height = int(image_width / aspect_ratio);
            image_height = (image_height < 1) ? 1 : image_height;
            center = lookfrom;

            // Camera
            auto focal_length = (lookfrom - lookat).length();
            auto theta = degrees_to_radians(vfov);
            auto h = tan(theta / 2);
            auto viewport_height = 2 * h * focus_dist;
            auto viewport_width = viewport_height * (float(image_width) / image_height);

            // 相机坐标系的基向量
            w = unit_vector(lookfrom - lookat);
            u = unit_vector(cross(vup, w));
            v = cross(w, u);

            // 向量和像素计算
            auto viewport_u = viewport_width * u;
            auto viewport_v = viewport_height * -v; 
            pixel_delta_u = viewport_u / image_width;
            pixel_delta_v = viewport_v / image_height;

            auto viewport_upper_left = center - (focus_dist * w) - viewport_u / 2 - viewport_v / 2;
            pixel00_loc = viewport_upper_left + 0.5 * (pixel_delta_u + pixel_delta_v);
            auto defocus_radius = focus_dist * tan(degrees_to_radians(defocus_angle / 2));
            defocus_disk_u = u * defocus_radius;
            defocus_disk_v = v * defocus_radius;
        }
        ray get_ray(int i, int j) const{
            auto pixel_center = pixel00_loc + (i * pixel_delta_u) + (j * pixel_delta_v);
            auto pixel_sample = pixel_center + pixel_sample_square();

            auto ray_origin = (defocus_angle <= 0) ? center : defocus_disk_sample();

            auto ray_direction = pixel_sample - ray_origin;
            auto ray_time = random_float();

            return ray(ray_origin, ray_direction, ray_time);
        }
        Vec3 pixel_sample_square() const {
            auto px = -0.5 + random_float();
            auto py = -0.5 + random_float();
            return (px * pixel_delta_u) + (py * pixel_delta_v);
        }
        point3 defocus_disk_sample() const {
            auto p = random_in_unit_disk();
            return center + (p.x * defocus_disk_u) + (p.y * defocus_disk_v);
        }
        color ray_color(const ray& r,int depth, const hittable& world) const {
            hit_record rec;
            if (depth <= 0)
                return color(0,0,0);
            if (!world.hit(r, interval(0.001, infinity), rec)) 
                return background;
            ray scattered;
            color attenuation;
            color color_from_emission = rec.mat->emitted(rec.u, rec.v, rec.p);
            if (!rec.mat->scatter(r, rec, attenuation, scattered))
                return color_from_emission;
            color color_from_scatter = attenuation * ray_color(scattered, depth-1, world);
            return color_from_emission + color_from_scatter;
        }
};


#endif