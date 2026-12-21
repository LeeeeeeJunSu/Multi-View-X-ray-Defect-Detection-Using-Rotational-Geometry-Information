#include "Fusion.h"
#include <cmath>
#include <iostream>

namespace
{
void check(bool condition, const wchar_t* message)
{
    if (!condition)
        throw rg::Exception(message);
}

xray::Config fixture(unsigned int views, bool fov)
{
    xray::Config config;
    config.rigelGpu = false;
    config.width = 24;
    config.height = 20;
    config.pixelPitchMm = {.4f, .4f};
    config.sodMm = 100;
    config.sddMm = 120;
    config.detectorThicknessMm = .25f;
    config.volumeSize = {21, 21, 21};
    config.voxelSpacingMm = {2, 2, 2};
    config.reconstructionGrid = fov ? L"detector_fov" : L"source_grid";
    for (unsigned int index = 0; index < views; ++index)
    {
        xray::View view;
        view.gantryAngleScalarDeg = index * 360.0f / views;
        config.views.push_back(view);
    }
    return config;
}

void constantTest(unsigned int views, float value, bool fov)
{
    const auto config = fixture(views, fov);
    xray::Fusion fusion(config);
    if (fov)
    {
        const auto volume = fusion.scoreVolume();
        const float pitch = .4f * 100 / 119.875f;
        for (int axis = 0; axis < 3; ++axis)
        {
            check(std::abs(volume->Spacing[axis] - pitch) < 1e-6f, L"FOV spacing ignored magnification.");
            check(std::abs(volume->Origin[axis] + (volume->Size[axis] - 1) * pitch / 2) < 1e-5f,
                  L"FOV reconstruction is not centered in world coordinates.");
        }
        check(volume->Size[0] != config.volumeSize[0] && volume->Size[2] != config.volumeSize[2],
              L"FOV grid reused the simulation voxel counts.");
        check(config.volumeSize[0] == 21 && config.voxelSpacingMm[0] == 2,
              L"Reconstruction changed the source simulation grid.");
    }
    auto score = RgImage2f::New(RgMemHost, rgSize2u(config.width, config.height));
    score->fill(value);
    for (unsigned int index = 0; index < views; ++index)
        fusion.accumulate(score.get(), index);
    fusion.finalize(false);
    check(!fusion.maskVolume(), L"Normalized-only fusion allocated a threshold mask.");
    const auto normalized = fusion.scoreVolume()->download();
    const auto coverage = fusion.coverageVolume()->download();
    size_t covered = 0, uncovered = 0;
    for (size_t index = 0; index < normalized.size(); ++index)
    {
        check(std::isfinite(normalized[index]) && std::isfinite(coverage[index]), L"Fusion contains nonfinite values.");
        if (coverage[index] > 0)
        {
            ++covered;
            check(std::abs(normalized[index] - value) < 2e-5f,
                  L"Coverage normalization changed a constant input or clamped the normalized output.");
        }
        else
        {
            ++uncovered;
            check(normalized[index] == 0, L"Uncovered voxels must have zero normalized output.");
        }
    }
    check(covered > 0, L"No reconstructed voxels received projections.");
    if (!fov)
        check(uncovered > 0, L"Test fixture did not exercise zero-coverage voxels.");
    bool rejected = false;
    try
    {
        fusion.reproject(0);
    }
    catch (const rg::Exception&)
    {
        rejected = true;
    }
    check(rejected, L"Normalized-only output was incorrectly reprojected as a detection mask.");
}
void zeroScoreViewsAreIncluded()
{
    const auto config = fixture(18, false);
    xray::Fusion fusion(config);
    auto score = RgImage2f::New(RgMemHost, rgSize2u(config.width, config.height));
    for (unsigned int view = 0; view < 18; ++view)
    {
        score->fill(view == 17 ? 1.0f : 0.0f);
        fusion.accumulate(score.get(), view);
    }
    fusion.finalize(false);
    const auto values = fusion.scoreVolume()->download();
    const auto coverage = fusion.coverageVolume()->download();
    const size_t center = 10 + 21 * (10 + 21 * 10);
    check(fusion.accumulatedViews() == 18, L"Zero-score source views were skipped before backprojection.");
    check(std::abs(coverage[center] - 18) < 1e-5f, L"Every source view must contribute to coverage.");
    check(std::abs(values[center] - 1.0f / 18) < 1e-5f,
          L"Zero-score source views must remain in the normalized 3D average.");
}
} // namespace

int main()
{
    rg::InitOptions options;
    options.interactiveSession = false;
    rgInit(options);
    int result = 0;
    try
    {
        constantTest(3, .375f, false);
        constantTest(18, .375f, false);
        constantTest(18, 1.25f, true);
        zeroScoreViewsAreIncluded();
        std::cout << "FOV grid and pre-threshold coverage normalization checks passed.\n";
    }
    catch (const rg::Exception& error)
    {
        std::wcerr << error.getDescription().c_str() << L"\n";
        result = 1;
    }
    rgExit();
    return result;
}
