#pragma once

#include <array>
#include <cstddef>
#include <cstdint>
#include <fstream>
#include <ios>
#include <istream>
#include <stdexcept>
#include <string>
#include <vector>

namespace JN {

class ImageBuffer {
private:
    static void skipComments(std::istream& in) {
        in >> std::ws;
        while (in.peek() == '#') {
            std::string comment;
            std::getline(in, comment);
            in >> std::ws;
        }
    }

    static void validateDimensions(unsigned int width, unsigned int height, unsigned int channels) {
        static constexpr std::size_t kMaxPixels = 3840ULL * 2160ULL;  // ~8.3 MP (4K)
        if (width == 0 || height == 0) {
            throw std::invalid_argument("ImageBuffer: Image dimensions must be greater than zero");
        }
        if (static_cast<std::size_t>(width) * height > kMaxPixels) {
            throw std::invalid_argument("ImageBuffer: Image exceeds maximum allowed size (3840x2160 pixels)");
        }
        if (channels < 1 || channels > 4) {
            throw std::invalid_argument("ImageBuffer: Channel count must be between 1 and 4");
        }
    }

    void loadPixelData(std::ifstream& loaded_image) {
        m_buffer.resize(static_cast<std::size_t>(m_width) * m_height * m_channels);
        loaded_image.read(
            reinterpret_cast<char*>(m_buffer.data()),
            static_cast<std::streamsize>(m_buffer.size())
        );
        if (!loaded_image) {
            throw std::runtime_error("ImageBuffer: Invalid Netpbm pixel data");
        }
    }

    std::size_t index(unsigned int x, unsigned int y, unsigned int channel) const {
        if (x >= m_width || y >= m_height || channel >= m_channels) {
            throw std::out_of_range("ImageBuffer: Pixel coordinates or channel out of range");
        }
        return (static_cast<std::size_t>(y) * m_width + x) * m_channels + channel;
    }

protected:
    std::vector<uint8_t> m_buffer;
    unsigned int m_width {0};
    unsigned int m_height {0};
    unsigned int m_channels {0};

public:
    ImageBuffer(unsigned int width, unsigned int height, unsigned int channels = 3)
        : m_width(width), m_height(height), m_channels(channels) {
        validateDimensions(width, height, channels);
        m_buffer.resize(static_cast<std::size_t>(m_width) * m_height * m_channels, 0);
    }

    explicit ImageBuffer(const std::string& filepath) {
        std::ifstream loaded_image(filepath, std::ios::binary);
        if (!loaded_image.is_open()) {
            throw std::runtime_error("ImageBuffer: Failed to open input file");
        }

        std::string type;
        skipComments(loaded_image);
        if (!(loaded_image >> type)) {
            throw std::runtime_error("ImageBuffer: Failed to read Netpbm format header");
        }

        if (type == "P6") {
            m_channels = 3;
        } else if (type == "P5") {
            m_channels = 1;
        } else {
            throw std::runtime_error("ImageBuffer: Unsupported Netpbm format (expected P5 or P6)");
        }

        std::array<unsigned int, 3> parameters {};
        for (auto& param : parameters) {
            skipComments(loaded_image);
            if (!(loaded_image >> param)) {
                throw std::runtime_error("ImageBuffer: Error reading Netpbm header parameters");
            }
        }
        loaded_image.get();

        auto [width, height, maxval] = parameters;
        if (maxval != 255) {
            throw std::runtime_error("ImageBuffer: Unsupported maxval (only 255 is supported)");
        }

        validateDimensions(width, height, m_channels);
        m_width = width;
        m_height = height;
        loadPixelData(loaded_image);
    }

    unsigned int get_width() const noexcept { return m_width; }
    unsigned int get_height() const noexcept { return m_height; }
    unsigned int get_channels() const noexcept { return m_channels; }

    const std::vector<uint8_t>& buffer() const noexcept { return m_buffer; }
    std::vector<uint8_t>& buffer() noexcept { return m_buffer; }

    uint8_t& at(unsigned int x, unsigned int y, unsigned int channel) {
        return m_buffer[index(x, y, channel)];
    }

    const uint8_t& at(unsigned int x, unsigned int y, unsigned int channel) const {
        return m_buffer[index(x, y, channel)];
    }

    void saveToFile(const std::string& filepath) const {
        if (m_channels != 1 && m_channels != 3) {
            throw std::runtime_error("ImageBuffer: Only 1-channel (P5) and 3-channel (P6) images can be saved as Netpbm");
        }

        std::ofstream output_file(filepath, std::ios::binary);
        if (!output_file.is_open()) {
            throw std::runtime_error("ImageBuffer: Failed to open output file for writing");
        }

        output_file << (m_channels == 3 ? "P6\n" : "P5\n");
        output_file << m_width << " " << m_height << "\n255\n";

        output_file.write(
            reinterpret_cast<const char*>(m_buffer.data()),
            static_cast<std::streamsize>(m_buffer.size())
        );
        if (!output_file) {
            throw std::runtime_error("ImageBuffer: Failed to write Netpbm pixel data");
        }
    }
};

}  // namespace JN
