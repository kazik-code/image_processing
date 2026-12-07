#pragma once

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <span>
#include <stdexcept>
#include <string>

#include "JN/ImageBuffer.hpp"

namespace JN {

// Level 1: abstract contract shared by every filter.
class Filter {
public:
    virtual ~Filter() = default; 

    [[nodiscard]] virtual ImageBuffer apply(const ImageBuffer& input) const = 0;
    [[nodiscard]] virtual std::string name() const = 0;
};

// Level 2: shared pixel-by-pixel iteration (Template Method).
// Derived classes only define how a single pixel is transformed.
class PointFilter : public Filter {
public:
    [[nodiscard]] ImageBuffer apply(const ImageBuffer& input) const final {
        const unsigned int in_channels = input.get_channels();
        const unsigned int out_channels = outputChannels(in_channels);

        ImageBuffer output(input.get_width(), input.get_height(), out_channels);
        const auto& src_buff = input.buffer();
        auto& dst_buff = output.buffer();

        const std::size_t pixel_count = static_cast<std::size_t>(input.get_width()) * input.get_height();
        for (std::size_t p = 0; p < pixel_count; ++p) {
            std::span<const uint8_t> in_pixel(src_buff.data() + p * in_channels, in_channels);
            std::span<uint8_t> out_pixel(dst_buff.data() + p * out_channels, out_channels);
            transformPixel(in_pixel, out_pixel);
        }
        return output;
    }

protected:
    // Default: filter keeps the channel count (e.g. Brightness, Invert).
    [[nodiscard]] virtual unsigned int outputChannels(unsigned int in_channels) const {
        return in_channels;
    }

    virtual void transformPixel(std::span<const uint8_t> in_pixel, std::span<uint8_t> out_pixel) const = 0;
};

// Level 3: concrete point filters.
class BrightnessFilter final : public PointFilter {
public:
    explicit BrightnessFilter(int delta) : m_delta(delta) {}

    [[nodiscard]] std::string name() const override { return "Brightness"; }

private:
    int m_delta;

    void transformPixel(std::span<const uint8_t> in_pixel, std::span<uint8_t> out_pixel) const override {
        for (std::size_t c = 0; c < in_pixel.size(); ++c) {
            const int val = static_cast<int>(in_pixel[c]) + m_delta;
            out_pixel[c] = static_cast<uint8_t>(std::clamp(val, 0, 255));
        }
    }
};

class GreyScaleFilter final : public PointFilter {
public:
    [[nodiscard]] std::string name() const override { return "GreyScale"; }

private:
    [[nodiscard]] unsigned int outputChannels(unsigned int in_channels) const override {
        if (in_channels != 1 && in_channels != 3) {
            throw std::invalid_argument("GreyScaleFilter requires a 1-channel or 3-channel image");
        }
        return 1;
    }

    void transformPixel(std::span<const uint8_t> in_pixel, std::span<uint8_t> out_pixel) const override {
        if (in_pixel.size() == 1) {
            out_pixel[0] = in_pixel[0];
            return;
        }
        const double grey =
            0.299 * in_pixel[0] +
            0.587 * in_pixel[1] +
            0.114 * in_pixel[2];
        out_pixel[0] = static_cast<uint8_t>(std::clamp(static_cast<int>(grey), 0, 255));
    }
};

class InvertFilter final : public PointFilter {
public:
    [[nodiscard]] std::string name() const override { return "Invert"; }

private:
    void transformPixel(std::span<const uint8_t> in_pixel, std::span<uint8_t> out_pixel) const override {
        for (std::size_t c = 0; c < in_pixel.size(); ++c) {
            out_pixel[c] = static_cast<uint8_t>(255 - in_pixel[c]);
        }
    }
};

}  // namespace JN
