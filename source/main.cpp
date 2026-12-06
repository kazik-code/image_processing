#include <exception>
#include <iostream>

#include "JN/ImageBuffer.hpp"
#include "JN/ImageFilters.hpp"

int main() {
    try {
        JN::ImageBuffer image("../images/sample.ppm");
        std::cout << "Image loaded successfully!\n"
                  << "Width: " << image.get_width()
                  << ", Height: " << image.get_height()
                  << ", Channels: " << image.get_channels() << '\n';

        JN::ImageBuffer brightened = JN::BrightnessFilter(image, 50);
        brightened.saveToFile("../images/sample_modified.ppm");
        std::cout << "Modified image saved successfully!\n";

        JN::ImageBuffer grey = JN::GreyScaleFilter(image);
        grey.saveToFile("../images/sample_grey.pgm");
        std::cout << "Greyscale image saved successfully!\n";

        JN::ImageBuffer grey_bright = JN::BrightnessFilter(grey, 40);
        grey_bright.saveToFile("../images/sample_grey_bright.pgm");
        std::cout << "Greyscale + brightness image saved successfully!\n";
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << '\n';
        return 1;
    }

    return 0;
}
