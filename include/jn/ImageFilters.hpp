#pragma once

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <stdexcept>

#include "JN/ImageBuffer.hpp"

namespace JN {

inline ImageBuffer BrightnessFilter(const ImageBuffer& input, int delta) {
    ImageBuffer output(input.get_width(), input.get_height(), input.get_channels());
    const auto& src_buff = input.buffer();
    auto& dst_buff = output.buffer();

    for (std::size_t i = 0; i < src_buff.size(); ++i) {
        int val = static_cast<int>(src_buff[i]) + delta;
        dst_buff[i] = static_cast<uint8_t>(std::clamp(val, 0, 255));
    }
    return output;
}

inline ImageBuffer GreyScaleFilter(const ImageBuffer& input) {
    if (input.get_channels() == 1) {
        return input;
    }
    if (input.get_channels() != 3) {
        throw std::invalid_argument("GreyScaleFilter requires a 1-channel or 3-channel image");
    }

    ImageBuffer output(input.get_width(), input.get_height(), 1);
    const auto& src_buff = input.buffer();
    auto& dst_buff = output.buffer();

    for (std::size_t i = 0, dst_idx = 0; i < src_buff.size(); i += 3, ++dst_idx) {
        double grey =
            0.299 * src_buff[i] +
            0.587 * src_buff[i + 1] +
            0.114 * src_buff[i + 2];
        dst_buff[dst_idx] = static_cast<uint8_t>(std::clamp(static_cast<int>(grey), 0, 255));
    }
    return output;
}

}  // namespace JN
