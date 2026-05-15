#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include <doctest/doctest.h>

#include "VolumeLoader.h"

#include <cmath>
#include <cstddef>
#include <string>

TEST_CASE("VolumeLoader reads NRRD metadata and pixels")
{
    const std::string path = std::string(TEST_DATA_DIR) + "/cbct.nrrd";
    auto volume = VolumeLoader::load(path);

    REQUIRE(volume.has_value());
    CHECK(volume->size[0] > 0);
    CHECK(volume->size[1] > 0);
    CHECK(volume->size[2] > 0);
    CHECK(volume->spacing[0] > 0.0);
    CHECK(volume->spacing[1] > 0.0);
    CHECK(volume->spacing[2] > 0.0);

    const auto expectedPixels = static_cast<std::size_t>(volume->size[0])
        * static_cast<std::size_t>(volume->size[1])
        * static_cast<std::size_t>(volume->size[2]);
    REQUIRE(volume->pixels.size() == expectedPixels);
    CHECK(std::isfinite(volume->minVal));
    CHECK(std::isfinite(volume->maxVal));
    CHECK(volume->minVal <= volume->maxVal);
}
