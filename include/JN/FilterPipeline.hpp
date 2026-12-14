#pragma once

#include <memory>
#include <vector>

#include "JN/Filter.hpp"
#include "JN/PointFilters.hpp"

namespace JN {

[[nodiscard]] inline std::vector<std::unique_ptr<Filter>> initialize_filters() {
    std::vector<std::unique_ptr<Filter>> filters;
    filters.push_back(std::make_unique<BrightnessFilter>(10));
    filters.push_back(std::make_unique<GreyScaleFilter>());
    filters.push_back(std::make_unique<InvertFilter>());
    filters.push_back(std::make_unique<ContrastFilter>(10000));
    filters.push_back(std::make_unique<SepiaFilter>());
    filters.push_back(std::make_unique<PosterizeFilter>(7));
    return filters;
}

}  // namespace JN
