#include "DataGeneration.h"
#include <cmath>
#include <iostream>
#include <RigelRad/RigelRad.h>
#include <RigelRad/RgRadUtil.h>

namespace
{
void check(bool condition, const wchar_t* message)
{
    if (!condition)
        throw rg::Exception(message);
}

RgImage3bPtr fixture(unsigned int nx, unsigned int ny, float dx, float dy)
{
    const auto info = rg::rad::createVolumeInfo(rgSize3u(nx, ny, 3), rgVec3f(dx, dy, 2), rgVec3f(0, 0, 0));
    auto image = RgImage3b::New(RgMemHost, info);
    image->setDirectionVector(0, rgVec3f(1, 0, 0));
    image->setDirectionVector(1, rgVec3f(0, 1, 0));
    image->setDirectionVector(2, rgVec3f(0, 0, 1));
    image->setOrigin(rgPoint3f(-(nx - 1.0f) * dx / 2, -(ny - 1.0f) * dy / 2, -2));
    auto* pixels = image->getDataPtr();
    for (unsigned int i = 0; i < nx * ny * 3; ++i)
        pixels[i] = static_cast<unsigned char>(20 + i);
    return image;
}
}

int main()
{
    try
    {
        rgInit();
        xray::generation::Settings settings;
        settings.backgroundMaterialIndex = 9;
        auto image = fixture(5, 5, 1, 1);
        const auto original = image->download();
        check(xray::generation::rotateMaterialVolume(settings, image, 0) == image,
              L"Zero angle must preserve the input exactly.");
        check(xray::generation::rotateMaterialVolume(settings, image, 360) == image,
              L"Full turn must preserve the input exactly.");
        for (double angle : {90.0, -90.0, 180.0})
        {
            auto rotated = xray::generation::rotateMaterialVolume(settings, image, angle);
            const auto pixels = rotated->download();
            check(rotated->Size == image->Size, L"Cardinal rotation must preserve the input size.");
            for (unsigned int z = 0; z < 3; ++z)
                for (unsigned int y = 0; y < 5; ++y)
                    for (unsigned int x = 0; x < 5; ++x)
                    {
                        const unsigned int tx = angle == 90 ? y : (angle == -90 ? 4 - y : 4 - x);
                        const unsigned int ty = angle == 90 ? 4 - x : (angle == -90 ? x : 4 - y);
                        check(pixels[(z * rotated->Size[1] + ty) * rotated->Size[0] + tx] == original[(z * 5 + y) * 5 + x],
                              L"Material rotation sign, labels or Z planes changed.");
                    }
        }
        // Every cell has a distinct label: verify arbitrary-angle sampling in mm
        // against an independent cell-containment reference on anisotropic voxels.
        image = fixture(4, 6, 2, 1);
        const auto input = image->download();
        for (double angle : {45.0, 90.0, 217.0})
        {
            auto rotated = xray::generation::rotateMaterialVolume(settings, image, angle);
            const auto output = rotated->download();
            check(rotated->Size == image->Size, L"Oblique and anisotropic rotations must preserve the input size.");
            const double radians = angle * std::acos(-1.0) / 180;
            bool sawBackground = false;
            for (unsigned int z = 0; z < 3; ++z)
                for (unsigned int y = 0; y < rotated->Size[1]; ++y)
                    for (unsigned int x = 0; x < rotated->Size[0]; ++x)
                    {
                        const double px = (x - (rotated->Size[0] - 1.0) / 2) * 2;
                        const double py = y - (rotated->Size[1] - 1.0) / 2;
                        const double sx = std::cos(radians) * px - std::sin(radians) * py;
                        const double sy = std::sin(radians) * px + std::cos(radians) * py;
                        const int ix = static_cast<int>(std::floor((sx + 4) / 2 + 1e-10));
                        const int iy = static_cast<int>(std::floor(sy + 3 + 1e-10));
                        const bool inside = ix >= 0 && ix < 4 && iy >= 0 && iy < 6;
                        const auto expected = inside ? input[(z * 6 + iy) * 4 + ix] : 9;
                        check(output[(z * rotated->Size[1] + y) * rotated->Size[0] + x] == expected,
                              L"Anisotropic material sampling differs from physical cell containment.");
                        sawBackground = sawBackground || !inside;
                    }
            check(sawBackground, L"Out-of-bounds samples should use the background material.");
            check(rotated->Spacing == image->Spacing && rotated->Origin == image->Origin,
                  L"Rotation must preserve spacing and origin.");
            for (int axis = 0; axis < 3; ++axis)
                check(rotated->getDirectionVector(axis) == image->getDirectionVector(axis),
                      L"Rotation must preserve grid directions.");
        }
        std::cout << "Material volume rotation tests passed.\n";
        rgExit();
        return 0;
    }
    catch (const rg::Exception& error)
    {
        std::wcerr << error.getDescription().c_str() << L"\n";
        return 1;
    }
}
