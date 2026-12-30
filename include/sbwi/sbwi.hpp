// Copyright © 2026 yahagikimuthi

// sbwi is free software: you can redistribute it and/or modify it under the terms of the GNU
// General Public License as published by the Free Software Foundation, either version 3 of the
// License, or (at your option) any later version.

// sbwi is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even
// the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the GNU General
// Public License for more details.

// You should have received a copy of the GNU General Public License along with sbwi. If not, see
// <https:// www.gnu.org/licenses/>.

#pragma once

#include <cstddef>
#include <cstdint>
#include <filesystem>
#include <memory>
#include <optional>

#include <sbwi/stb_image.h>

namespace sbwi {
/**
 * @brief format of image
 *
 */
enum class format : std::uint8_t {
    none       = STBI_default,
    gray       = STBI_grey,
    gray_alpha = STBI_grey_alpha,
    rgb        = STBI_rgb,
    rgb_alpha  = STBI_rgb_alpha
};

/**
 * @brief image class
 *
 */
class image final {
  public:
    /**
     * @brief Construct a new image object
     *
     * @param data head pointer of image
     * @param width width of image
     * @param height height of image
     * @param channels channels of image
     */
    image(
        std::byte*         data,
        const unsigned int width,
        const unsigned int height,
        const unsigned int channels
    ) noexcept;

    /**
     * @brief get head pointer of image
     *
     * @return std::byte*
     */
    [[nodiscard]] auto data() noexcept -> std::byte*;

    /**
     * @brief get const head pointer of image
     *
     * @return const std::byte*
     */
    [[nodiscard]] auto data() const noexcept -> const std::byte*;

    /**
     * @brief get width of image
     *
     * @return unsigned int
     */
    [[nodiscard]] auto width() const noexcept -> unsigned int;

    /**
     * @brief get height of image
     *
     * @return unsigned int
     */
    [[nodiscard]] auto height() const noexcept -> unsigned int;

    /**
     * @brief get channels of image
     *
     * @return unsigned int
     */
    [[nodiscard]] auto channels() const noexcept -> unsigned int;

  private:
    using deleter = decltype([](std::byte* ptr) noexcept -> void { stbi_image_free(ptr); });

    std::unique_ptr<std::byte, deleter> data_;
    unsigned int                        width_;
    unsigned int                        height_;
    unsigned int                        channels_;
};

/**
 * @brief Create a image object
 *
 * @param path file path of image
 * @param fmt format of image
 * @return std::optional<image> if file is not found or failed to malloc, it return std::nullopt
 */
[[nodiscard]] auto create_image(const std::filesystem::path& path, const format fmt) noexcept
    -> std::optional<image>;
}  // namespace sbwi