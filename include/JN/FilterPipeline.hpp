#pragma once

#include <cstddef>
#include <memory>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

#include "JN/Filter.hpp"
#include "JN/ImageBuffer.hpp"

namespace JN {

class FilterPipeline final : public Filter {
public:
    explicit FilterPipeline(std::string name = "Pipeline") : m_name(std::move(name)) {}

    FilterPipeline& add(std::unique_ptr<Filter> filter) {
        if (!filter) {
            throw std::invalid_argument("FilterPipeline: filter cannot be null");
        }
        m_filters.push_back(std::move(filter));
        return *this;
    }

    [[nodiscard]] ImageBuffer apply(const ImageBuffer& input) const override {
        ImageBuffer result = input;
        for (const auto& filter : m_filters) {
            result = filter->apply(result);
        }
        return result;
    }

    [[nodiscard]] std::string name() const override { return m_name; }
    [[nodiscard]] bool empty() const noexcept { return m_filters.empty(); }
    [[nodiscard]] std::size_t size() const noexcept { return m_filters.size(); }

private:
    std::string m_name;
    std::vector<std::unique_ptr<Filter>> m_filters;
};

}  // namespace JN
