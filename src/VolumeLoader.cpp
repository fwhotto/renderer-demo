#include "VolumeLoader.h"

#include <itkImage.h>
#include <itkImageFileReader.h>
#include <itkNrrdImageIOFactory.h>

#include <algorithm>

namespace VolumeLoader {

std::optional<VolumeData> load(const std::string &path)
{
    itk::NrrdImageIOFactory::RegisterOneFactory();

    using ImageType  = itk::Image<float, 3>;
    using ReaderType = itk::ImageFileReader<ImageType>;

    auto reader = ReaderType::New();
    reader->SetFileName(path);

    try {
        reader->Update();
    } catch (const itk::ExceptionObject &) {
        return std::nullopt;
    }

    auto *img    = reader->GetOutput();
    auto  region = img->GetLargestPossibleRegion();
    auto  sz     = region.GetSize();
    auto  sp     = img->GetSpacing();

    VolumeData vol;
    vol.size    = {static_cast<int>(sz[0]), static_cast<int>(sz[1]), static_cast<int>(sz[2])};
    vol.spacing = {sp[0], sp[1], sp[2]};

    const std::size_t n = static_cast<std::size_t>(sz[0]) * sz[1] * sz[2];
    const float *buf = img->GetBufferPointer();
    vol.pixels.assign(buf, buf + n);

    vol.minVal = *std::min_element(vol.pixels.begin(), vol.pixels.end());
    vol.maxVal = *std::max_element(vol.pixels.begin(), vol.pixels.end());

    return vol;
}

} // namespace VolumeLoader
