#pragma once
#include <cstdint>
#include <vector>
#include <filesystem>
namespace medframe {
struct Frame {
    unsigned width, height;
    std::vector<std::uint8_t> pixels;
    Frame(unsigned w, unsigned h);
    void validate() const;
};
Frame synthetic(unsigned w, unsigned h, unsigned sequence);
Frame adjust(const Frame& input, int brightness, double contrast);
Frame box_blur(const Frame& input);
double mean(const Frame& input);
void write_pgm(const Frame& input, const std::filesystem::path& path);
}
