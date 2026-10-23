#include "ImageInput.h"
#include <cmath>
#include <RigelCore/RgFilePath.h>
#include <RigelCore/RgImageIO.h>
#include <RigelImageProcessing/RigelImageProcessing.h>
#include <RigelImageProcessing/RgImageLinearRemap.h>

namespace xray
{
RgImage2fPtr loadXray(const rg::String& path, const Config& config)
{
    rg::BufferedImage2Ptr loaded;
    const auto extension = rg::makeLower(rg::FilePath::getFileExt(path));
    if (extension == L"dcm" || extension == L".dcm")
        loaded = rgLoadDicom(path, RgMemHost);
    else
        loaded = rgLoadImage(path, RgMemHost);
    if (!loaded || loaded->Size[0] != config.width || loaded->Size[1] != config.height)
        throw rg::Exception(
            L"Input image size does not match the detector. Cropping/resizing requires corrected geometry.");
    switch (loaded->getImageFormat())
    {
    case rg::ImageFormat::UnsignedChar:
    case rg::ImageFormat::UnsignedShort:
    case rg::ImageFormat::Short:
    case rg::ImageFormat::Float:
        break;
    default:
        throw rg::Exception(L"Use scalar uint8, uint16, int16, or float32 X-ray images.");
    }
    auto image = RgImage2f::New(RgMemHost, loaded->getImageInfo());
    image->castFrom(loaded.get());
    return image;
}

RgImage2bPtr prepareInputImage(RgImage2f* image, const Config& config)
{
    if (!image || !std::isfinite(config.inputMin) || !std::isfinite(config.inputMax) ||
        config.inputMin >= config.inputMax)
        throw rg::Exception(L"Input preprocessing requires an image and finite input_min < input_max.");
    auto remapped = image->createNew();
    rgImageLinearRemap(image, config.inputMin, config.inputMax, 0, 255, true, remapped.get());
    return remapped->cast<unsigned char>();
}
} // namespace xray
