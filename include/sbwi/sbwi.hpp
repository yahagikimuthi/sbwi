// Copyright © 2026 yahagikimuthi

// sbwi is free software: you can redistribute it and/or modify it under the terms of the GNU
// General Public License as published by the Free Software Foundation, either version 3 of the
// License, or (at your option) any later version.

// sbwi is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even
// the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the GNU General
// Public License for more details.

// You should have received a copy of the GNU General Public License along with sbwi; see the file
// COPYING. If not, see <https://www.gnu.org/licenses/>.

#pragma once

#include <cstddef>
#include <cstdint>
#include <filesystem>
#include <memory>
#include <optional>

#include <sbwi/stb_image.h>

namespace sbwi {
enum class format : std::uint8_t {
    none       = STBI_default,
    gray       = STBI_grey,
    gray_alpha = STBI_grey_alpha,
    rgb        = STBI_rgb,
    rgb_alpha  = STBI_rgb_alpha
};

class image final {
  public:
    image(
        std::byte*          data,
        const std::uint32_t width,
        const std::uint32_t height,
        const std::uint32_t channels
    ) noexcept
        : data_{data}, width_{width}, height_{height}, channels_{channels} {}

    [[nodiscard]] auto data() noexcept -> std::byte* { return data_.get(); }

    [[nodiscard]] auto width() const noexcept -> std::uint32_t { return width_; }

    [[nodiscard]] auto height() const noexcept -> std::uint32_t { return height_; }

    [[nodiscard]] auto channels() const noexcept -> std::uint32_t { return channels_; }

  private:
    using deleter_t = decltype([](std::byte* ptr) noexcept -> void { stbi_image_free(ptr); });

    std::unique_ptr<std::byte, deleter_t> data_;
    std::uint32_t                         width_;
    std::uint32_t                         height_;
    std::uint32_t                         channels_;
};

[[nodiscard]] inline auto create_image(const std::filesystem::path& path, const format fmt) noexcept
    -> std::optional<image> {
    auto  width    = 0;
    auto  height   = 0;
    auto  channels = 0;
    auto* data     = stbi_load(path.c_str(), &width, &height, &channels, static_cast<int>(fmt));

    if (data == nullptr) return std::nullopt;

    return image{
        reinterpret_cast<std::byte*>(data),
        static_cast<std::uint32_t>(width),
        static_cast<std::uint32_t>(height),
        static_cast<std::uint32_t>(channels)
    };
}
}  // namespace sbwi