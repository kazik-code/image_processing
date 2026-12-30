#pragma once

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <optional>
#include <stdexcept>
#include <string>
#include <vector>

#include "JN/Filter.hpp"

namespace JN {

// Level 3: concrete convolution filters.
class GaussianBlurFilter final : public ConvolutionFilter {
public:
    static constexpr double kMinSigma = 0.5;
    static constexpr double kMaxSigma = 3.0;

    explicit GaussianBlurFilter(double sigma = 1.0) { set_sigma(sigma); }

    void set_sigma(double sigma) {
        if (std::isnan(sigma) || sigma < kMinSigma || sigma > kMaxSigma) {
            throw std::invalid_argument(name() + ": Sigma must be in range [0.5, 3.0]");
        }
        m_sigma = sigma;
        build_kernel();
    }

    [[nodiscard]] std::string name() const override { return "Gaussian Blur"; }

    [[nodiscard]] std::optional<ParameterInfo> parameter_info() const override {
        return ParameterInfo{"sigma", kMinSigma, kMaxSigma, m_sigma};
    }

private:
    double m_sigma{1.0};
    int m_radius{0};
    std::vector<double> m_kernel;

    double set_parameter_value(double value) override {
        set_sigma(value);
        return m_sigma;
    }

    void build_kernel() {
        m_radius = static_cast<int>(std::ceil(3.0 * m_sigma));
        m_kernel.clear();

        double sum = 0.0;
        for (int dy = -m_radius; dy <= m_radius; ++dy) {
            for (int dx = -m_radius; dx <= m_radius; ++dx) {
                const double weight = std::exp(-(dx * dx + dy * dy) / (2.0 * m_sigma * m_sigma));
                m_kernel.push_back(weight);
                sum += weight;
            }
        }

        for (double& weight : m_kernel) {
            weight /= sum;
        }
    }

    [[nodiscard]] uint8_t computeValue(const ImageBuffer& input, unsigned int x, unsigned int y,
                                       unsigned int channel) const override {
        const double val = convolve(input, x, y, channel, m_kernel, m_radius);
        return static_cast<uint8_t>(std::clamp(static_cast<int>(std::lround(val)), 0, 255));
    }
};

class SobelFilter final : public ConvolutionFilter {
public:
    [[nodiscard]] std::string name() const override { return "Sobel"; }

private:
    std::vector<double> m_kernel_x{
        -1, 0, 1,
        -2, 0, 2,
        -1, 0, 1
    };

    std::vector<double> m_kernel_y{
        -1, -2, -1,
         0,  0,  0,
         1,  2,  1
    };

    [[nodiscard]] uint8_t computeValue(const ImageBuffer& input, unsigned int x, unsigned int y,
                                       unsigned int channel) const override {
        const double gx = convolve(input, x, y, channel, m_kernel_x, 1);
        const double gy = convolve(input, x, y, channel, m_kernel_y, 1);
        const double magnitude = std::sqrt(gx * gx + gy * gy);
        return static_cast<uint8_t>(std::clamp(static_cast<int>(std::lround(magnitude)), 0, 255));
    }
};

}  // namespace JN
