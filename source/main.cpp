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

        const JN::BrightnessFilter brightness(50);
        const JN::GreyScaleFilter greyscale;
        const JN::InvertFilter invert;

        brightness.apply(image).saveToFile("../images/sample_bright.ppm");
        std::cout << brightness.name() << " applied\n";

        const JN::ImageBuffer grey = greyscale.apply(image);
        grey.saveToFile("../images/sample_grey.pgm");
        std::cout << greyscale.name() << " applied\n";

        invert.apply(image).saveToFile("../images/sample_invert.ppm");
        std::cout << invert.name() << " applied\n";

        // Polymorphism through a base-class reference:
        const JN::Filter& generic = invert;
        generic.apply(grey).saveToFile("../images/sample_grey_invert.pgm");
        std::cout << generic.name() << " applied via Filter&\n";
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << '\n';
        return 1;
    }

    return 0;
}
