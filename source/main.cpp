#include <exception>
#include <iostream>
#include <string>

#include "JN/FilterPipeline.hpp"
#include "JN/ImageBuffer.hpp"

int main() {
    try {
        JN::ImageBuffer image("../images/sample.ppm");
        std::cout << "Image loaded successfully!\n"
                  << "Width: " << image.get_width()
                  << ", Height: " << image.get_height()
                  << ", Channels: " << image.get_channels() << '\n';

        const auto filters = JN::initialize_filters();

        for (const auto& filter : filters) {
            auto output_image = filter->apply(image);
            std::string output_extension = (output_image.get_channels() == 1) ? ".pgm" : ".ppm";
            output_image.saveToFile("../images/output_images/" + filter->name() + output_extension);
            std::cout << filter->name() << " applied\n";
        }
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << '\n';
        return 1;
    }

    return 0;
}
