#include <exception>
#include <iostream>
#include <memory>
#include <utility>

#include "JN/ConvolutionFilters.hpp"
#include "JN/FilterPipeline.hpp"
#include "JN/ImageBuffer.hpp"
#include "JN/InteractiveCLI.hpp"
#include "JN/PointFilters.hpp"

int main() {
    try {
        JN::ImageBuffer image_landscape("../images/rysy-view.ppm");
        std::cout << "Landscape image loaded successfully!\n"
                  << "Width: " << image_landscape.get_width()
                  << ", Height: " << image_landscape.get_height()
                  << ", Channels: " << image_landscape.get_channels() << '\n';

        JN::ImageBuffer image_text("../images/orwell-text.ppm");
        std::cout << "Text image loaded successfully!\n"
                  << "Width: " << image_text.get_width()
                  << ", Height: " << image_text.get_height()
                  << ", Channels: " << image_text.get_channels() << '\n';

        auto ocr_preset = std::make_unique<JN::FilterPipeline>("OCR Preprocessing");
        ocr_preset->add(std::make_unique<JN::GreyScaleFilter>())
                  .add(std::make_unique<JN::ThresholdFilter>(90));

        ocr_preset->apply(image_text).saveToFile("../images/output_images/ocr_preset_output.ppm");
        std::cout << "OCR preset output saved to ../images/output_images/ocr_preset_output.ppm\n";

        JN::ImageBuffer solid(64, 64);
        for (auto& value : solid.buffer()) {
            value = 200;
        }
        const JN::ImageBuffer black(64, 64);
        const bool blur_ok = JN::GaussianBlurFilter(2.0).apply(solid).buffer() == solid.buffer();
        const bool sobel_ok = JN::SobelFilter().apply(solid).buffer() == black.buffer();
        std::cout << "Solid image after Gaussian Blur is unchanged: " << (blur_ok ? "OK" : "FAILED") << '\n'
                  << "Solid image after Sobel is black: " << (sobel_ok ? "OK" : "FAILED") << '\n';

        JN::InteractiveCLI cli;
        cli.add_filter(std::move(ocr_preset));
        cli.run(image_landscape, "../images/output_images/pipeline_output.ppm");
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << '\n';
        return 1;
    }

    return 0;
}
