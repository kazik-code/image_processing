#include <exception>
#include <iostream>

#include "JN/FilterPipeline.hpp"
#include "JN/ImageBuffer.hpp"

int main() {
    try {
        JN::ImageBuffer image("../images/sample.ppm");
        std::cout << "Image loaded successfully!\n"
                  << "Width: " << image.get_width()
                  << ", Height: " << image.get_height()
                  << ", Channels: " << image.get_channels() << '\n';

        JN::FilterPipeline pipeline;
        pipeline.run(image, "../images/output_images/pipe_try.ppm");
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << '\n';
        return 1;
    }

    return 0;
}
