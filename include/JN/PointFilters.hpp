#pragma once

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <span>
#include <stdexcept>
#include <string>

#include "JN/Filter.hpp"

namespace JN {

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

class ThresholdFilter final : public PointFilter {
public:
    explicit ThresholdFilter(uint8_t threshold) : m_threshold(threshold) {}

    [[nodiscard]] std::string name() const override { return "Threshold"; }

private:
    uint8_t m_threshold;

    void transformPixel(std::span<const uint8_t> in_pixel, std::span<uint8_t> out_pixel) const override {
        for (std::size_t c = 0; c < in_pixel.size(); ++c) {
            out_pixel[c] = (in_pixel[c] > m_threshold) ? uint8_t{255} : uint8_t{0};
        }
    }
};

}  // namespace JN
