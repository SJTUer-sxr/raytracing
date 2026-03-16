#ifndef RTW_STB_IMAGE_H
#define RTW_STB_IMAGE_H

// 禁用 Microsoft Visual C++ 编译器对该头文件的严格警告。
#ifdef _MSC_VER
    #pragma warning (push, 0)
#endif

#define STB_IMAGE_IMPLEMENTATION
#define STBI_FAILURE_USERMSG
#include "stb_image.h"

#include <cstdlib>
#include <iostream>

class rtw_image {
  public:
    rtw_image() : data(nullptr) {}

    rtw_image(const char* image_filename) {
        // 从指定的文件加载图像数据。如果定义了 RTW_IMAGES 环境变量，则仅在该目录中查找图像文件。
        // 如果未找到图像，则首先从当前目录，然后在 images/ 子目录中，然后在父级的 images/ 子目录中，
        // 依此类推，最多向上搜索六级。如果图像加载失败，width() 和 height() 将返回 0。

        auto filename = std::string(image_filename);
        auto imagedir = getenv("RTW_IMAGES");

        // 在一些可能的位置寻找图像文件。
        if (imagedir && load(std::string(imagedir) + "/" + image_filename)) return;
        if (load(filename)) return;
        if (load("images/" + filename)) return;
        if (load("../images/" + filename)) return;
        if (load("../../images/" + filename)) return;
        if (load("../../../images/" + filename)) return;
        if (load("../../../../images/" + filename)) return;
        if (load("../../../../../images/" + filename)) return;
        if (load("../../../../../../images/" + filename)) return;

        std::cerr << "ERROR: Could not load image file '" << image_filename << "'.\n";
    }

    ~rtw_image() { STBI_FREE(data); }

    bool load(const std::string& filename) {
        // 从给定的文件名加载图像数据。如果加载成功，返回 true。
        auto n = bytes_per_pixel; // 原始每像素组件数的虚拟输出参数
        data = stbi_load(filename.c_str(), &image_width, &image_height, &n, bytes_per_pixel);
        bytes_per_scanline = image_width * bytes_per_pixel;
        return data != nullptr;
    }

    int width()  const { return (data == nullptr) ? 0 : image_width; }
    int height() const { return (data == nullptr) ? 0 : image_height; }

    const unsigned char* pixel_data(int x, int y) const {
        // 返回坐标为 x,y 的像素的三个字节的地址（如果没有数据，则返回品红色）。
        static unsigned char magenta[] = { 255, 0, 255 };
        if (data == nullptr) return magenta;

        x = clamp(x, 0, image_width);
        y = clamp(y, 0, image_height);

        return data + y*bytes_per_scanline + x*bytes_per_pixel;
    }

  private:
    const int bytes_per_pixel = 3;
    unsigned char *data;
    int image_width, image_height;
    int bytes_per_scanline;

    static int clamp(int x, int low, int high) {
        // 将值限制在范围 [low, high) 内。
        if (x < low) return low;
        if (x < high) return x;
        return high - 1;
    }
};

// 恢复 MSVC 编译器的警告
#ifdef _MSC_VER
    #pragma warning (pop)
#endif

#endif