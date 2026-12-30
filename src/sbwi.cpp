// Copyright © 2026 yahagikimuthi

// sbwi is free software: you can redistribute it and/or modify it under the terms of the GNU
// General Public License as published by the Free Software Foundation, either version 3 of the
// License, or (at your option) any later version.

// sbwi is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even
// the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the GNU General
// Public License for more details.

// You should have received a copy of the GNU General Public License along with sbwi. If not, see
// <https:// www.gnu.org/licenses/>.

#include "sbwi/sbwi.hpp"

#include <cstddef>
#include <filesystem>
#include <optional>

#include <sbwi/stb_image.h>

namespace sbwi {
image::image(
    std::byte*         data,
    const unsigned int width,
    const unsigned int height,
    const unsigned int channels
) noexcept
    : data_{data}, width_{width}, height_{height}, channels_{channels} {}

[[nodiscard]] auto image::data() noexcept -> std::byte* {
    return data_.get();
}

[[nodiscard]] auto image::data() const noexcept -> const std::byte* {
    return data_.get();
}

[[nodiscard]] auto image::width() const noexcept -> unsigned int {
    return width_;
}

[[nodiscard]] auto image::height() const noexcept -> unsigned int {
    return height_;
}

[[nodiscard]] auto image::channels() const noexcept -> unsigned int {
    return channels_;
}

[[nodiscard]] auto create_image(const std::filesystem::path& path, const format fmt) noexcept
    -> std::optional<image> {
    auto width    = 0;
    auto height   = 0;
    auto channels = 0;

    auto* data = stbi_load(path.c_str(), &width, &height, &channels, static_cast<int>(fmt));
    if (data == nullptr) return std::nullopt;

    return image{
        reinterpret_cast<std::byte*>(data),
        static_cast<unsigned int>(width),
        static_cast<unsigned int>(height),
        static_cast<unsigned int>(channels)
    };
}
}  // namespace sbwi