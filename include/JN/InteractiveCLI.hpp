#pragma once

#include <cmath>
#include <cstddef>
#include <iostream>
#include <memory>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

#include "JN/ConvolutionFilters.hpp"
#include "JN/Filter.hpp"
#include "JN/ImageBuffer.hpp"
#include "JN/PointFilters.hpp"

namespace JN {

class InteractiveCLI {
public:
    InteractiveCLI() : m_filters(initialize_filters()) {}

    void add_filter(std::unique_ptr<Filter> filter) {
        if (!filter) {
            throw std::invalid_argument("InteractiveCLI: filter cannot be null");
        }
        m_filters.push_back(std::move(filter));
    }

    ImageBuffer run(const ImageBuffer& input_image, const std::string& output_path) {
        ImageBuffer pipe_image = input_image;
        pipe_image.saveToFile(output_path);
        if (m_filters.empty()) {
            return pipe_image;
        }

        std::vector<ImageBuffer> history;
        while (true) {
            std::cout << "\nAvailable filters:\n";
            for (std::size_t i = 0; i < m_filters.size(); ++i) {
                std::cout << "  [" << i << "] " << m_filters[i]->name() << '\n';
            }
            std::cout << "Pick a filter [0-" << (m_filters.size() - 1)
                      << "] ('r' to revert, 'q' to quit): ";

            std::string line;
            if (!std::getline(std::cin, line)) {
                break;
            }

            const std::string trimmed = trim(line);
            if (trimmed == "q" || trimmed == "Q") {
                break;
            }

            if (trimmed == "r" || trimmed == "R") {
                if (history.empty()) {
                    std::cout << "  Nothing to revert.\n";
                } else {
                    pipe_image = std::move(history.back());
                    history.pop_back();
                    pipe_image.saveToFile(output_path);
                    std::cout << "  Last change has been reverted.\n";
                }
                continue;
            }

            std::size_t filter_num = 0;
            try {
                std::size_t parsed_len = 0;
                const long long parsed = std::stoll(trimmed, &parsed_len);
                if (parsed_len != trimmed.size() || parsed < 0 ||
                    static_cast<std::size_t>(parsed) >= m_filters.size()) {
                    std::cout << "  Invalid filter index. Choose between 0 and "
                              << (m_filters.size() - 1) << ".\n";
                    continue;
                }
                filter_num = static_cast<std::size_t>(parsed);
            } catch (const std::exception&) {
                std::cout << "  Invalid input. Enter a number between 0 and "
                          << (m_filters.size() - 1) << ", 'r' or 'q'.\n";
                continue;
            }

            prompt_filter_parameter(*m_filters[filter_num]);
            try {
                auto next_image = m_filters[filter_num]->apply(pipe_image);
                history.push_back(std::move(pipe_image));
                pipe_image = std::move(next_image);
                pipe_image.saveToFile(output_path);
                std::cout << m_filters[filter_num]->name() << " applied\n";
            } catch (const std::invalid_argument& e) {
                std::cout << "  Cannot apply filter: " << e.what() << '\n';
            }
        }

        return pipe_image;
    }

private:
    std::vector<std::unique_ptr<Filter>> m_filters;

    [[nodiscard]] static std::vector<std::unique_ptr<Filter>> initialize_filters() {
        std::vector<std::unique_ptr<Filter>> filters;
        filters.push_back(std::make_unique<BrightnessFilter>());
        filters.push_back(std::make_unique<GreyScaleFilter>());
        filters.push_back(std::make_unique<InvertFilter>());
        filters.push_back(std::make_unique<ThresholdFilter>());
        filters.push_back(std::make_unique<ContrastFilter>());
        filters.push_back(std::make_unique<SepiaFilter>());
        filters.push_back(std::make_unique<PosterizeFilter>());
        filters.push_back(std::make_unique<GaussianBlurFilter>());
        filters.push_back(std::make_unique<SobelFilter>());
        return filters;
    }

    [[nodiscard]] static std::string trim(const std::string& s) {
        const std::size_t first = s.find_first_not_of(" \t\r\n");
        if (first == std::string::npos) {
            return {};
        }
        const std::size_t last = s.find_last_not_of(" \t\r\n");
        return s.substr(first, last - first + 1);
    }

    static void prompt_filter_parameter(Filter& filter) {
        const auto info = filter.parameter_info();
        if (!info.has_value()) {
            return;
        }

        while (true) {
            std::cout << filter.name() << " — enter " << info->name
                      << " [" << info->min << ", " << info->max
                      << "] (Enter to keep " << info->current_value << "): ";

            std::string line;
            if (!std::getline(std::cin, line)) {
                std::cout << "\n  Keeping default " << info->current_value << ".\n";
                return;
            }

            const std::string trimmed = trim(line);
            if (trimmed.empty()) {
                std::cout << "  Using default " << info->current_value << ".\n";
                return;
            }

            try {
                std::size_t parsed_len = 0;
                const double input_value = std::stod(trimmed, &parsed_len);
                if (parsed_len != trimmed.size() || !std::isfinite(input_value)) {
                    std::cout << "  Invalid number, please try again.\n";
                    continue;
                }

                const auto result = filter.specify_parameter(input_value);
                if (result.clamped) {
                    const bool exceeded_max = (input_value > info->max);
                    std::cout << "  Value exceeds " << (exceeded_max ? "maximum (" : "minimum (")
                              << (exceeded_max ? info->max : info->min)
                              << ") — using " << result.applied_value << ".\n";
                } else if (result.applied_value != input_value) {
                    std::cout << "  Rounded to " << result.applied_value << ".\n";
                }
                return;
            } catch (const std::invalid_argument&) {
                std::cout << "  Invalid number, please try again.\n";
            } catch (const std::out_of_range&) {
                std::cout << "  Number out of range, please try again.\n";
            }
        }
    }
};

}  // namespace JN
