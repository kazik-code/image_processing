#pragma once
#include <cstddef>
#include <cstdint>
#include <stdexcept>
#include <vector>
#include <algorithm>

namespace JN {

void BrightnessFilter(std::vector<uint8_t>& img_buff, int factor) {
    for (auto& channel : img_buff) {
        double val = static_cast<double>(channel) + static_cast<double>(channel) * factor/100;
        channel = static_cast<uint8_t>(std::clamp(static_cast<int>(val), 0, 255));
    }
}


void GreyScaleFilter(std::vector<uint8_t>& img_buff) {
    std::vector<uint8_t> grey_scale_buff;
    if (img_buff.size() % 3 != 0) {
        throw std::runtime_error("Invalid buffer size");
    }
    for (size_t i = 0; i < img_buff.size(); i += 3) {
        double grey = 
            img_buff[i]   * 0.299 + 
            img_buff[i+1] * 0.587 + 
            img_buff[i+2] * 0.114;
        grey_scale_buff.push_back(static_cast<uint8_t>(grey));
    }
    img_buff = std::move(grey_scale_buff);
}


}