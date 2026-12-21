#include "Fusion.h"
#include "AcquisitionGeometry.h"
#include <algorithm>
#include <cmath>
#include <limits>
#include <RigelImageProcessing/RigelImageProcessing.h>
#include <RigelImageProcessing/RgImageMath.hpp>
#include <RigelImageProcessing/RgImageThreshold.h>
#include <RigelRad/RgRadUtil.h>
#include <RigelRad/RgBackprojection.h>
#include <RigelRad/RgForwardProjection.h>

namespace xray
{
Fusion::Fusion(const Config& config) : m_config(config)
{
    const auto memory = config.rigelGpu ? RgMemGpu : RgMemHost;
    if (config.rigelGpu)
        m_stream = rg::Stream::New(config.rigelDevice);
    // ISO's native -Y source, +X detector U, +Z detector V match GGEMS world coordinates.
    m_geometry = rg::rad::ConebeamGeometryISO::New();
    for (const auto& view : config.views)
    {
        const auto rotation = acquisitionRotation(config.rotationAxis, view.gantryAngleScalarDeg);
        // GGEMS integrates at the entrance face of the finite-thickness detector.
        const float detectorDistance = config.sddMm - config.detectorThicknessMm / 2 - config.sodMm;
        const auto source = rotateAcquisitionPoint(rotation, {0, -config.sodMm, view.scanZMm});
        const auto detector = rotateAcquisitionPoint(rotation, {0, detectorDistance, view.scanZMm});
        const auto u = rotateAcquisitionPoint(rotation, {1, 0, 0});
        const auto v = rotateAcquisitionPoint(rotation, {0, 0, 1});
        const auto vector = [](const std::array<double, 3>& value) {
            return rgVec3f(static_cast<float>(value[0]), static_cast<float>(value[1]), static_cast<float>(value[2]));
        };
        const rg::rad::SDUV pose(vector(source), vector(detector), vector(u), vector(v));
        if (!m_geometry->addProjection(pose))
            throw rg::Exception(L"Cannot represent the GGEMS source/detector pose in Rigel reconstruction geometry.");
    }
    auto size = rgSize3u(config.volumeSize[0], config.volumeSize[1], config.volumeSize[2]);
    auto spacing = rgVec3f(config.voxelSpacingMm[0], config.voxelSpacingMm[1], config.voxelSpacingMm[2]);
    auto center = rgVec3f(0, 0, 0);
    if (config.reconstructionGrid == L"detector_fov")
    {
        if (config.views.empty() || config.rotationAxis != L"z")
            throw rg::Exception(L"Detector-FOV reconstruction currently requires a Z-axis circular acquisition.");
        for (const auto& view : config.views)
            if (std::abs(view.scanZMm - config.views.front().scanZMm) > 1e-5)
                throw rg::Exception(L"Detector-FOV reconstruction requires a single scan-Z position.");
        auto projection = rg::rad::createProjection(RgMemHost, 0, config.width, config.height, config.pixelPitchMm[0],
                                                    config.pixelPitchMm[1]);
        projection->setDirectionVector(0, rgVec2f(1, 0));
        projection->setDirectionVector(1, rgVec2f(0, 1));
        projection->setOrigin(rgPoint2f(-static_cast<float>(config.width - 1) * config.pixelPitchMm[0] / 2,
                                        -static_cast<float>(config.height - 1) * config.pixelPitchMm[1] / 2));
        // Public Rigel FOV includes the cone region; coverage records actual view support.
        // Evidence: RgRadUtil.h; bundled rad12.5 Streak Artifacts Preview and RgRadUtilTests.
        const auto fov = rg::rad::getReconstructionFov(m_geometry.get(), projection.get(), false, true);
        // Object-plane detector sampling, as in bundled RgBackprojectionTests.
        const double entranceSdd = config.sddMm - config.detectorThicknessMm / 2;
        const float pitch = static_cast<float>(std::min(config.pixelPitchMm[0], config.pixelPitchMm[1]) *
                                               static_cast<double>(config.sodMm) / entranceSdd);
        if (!std::isfinite(pitch) || pitch <= 0)
            throw rg::Exception(L"Invalid object-plane detector pitch.");
        spacing = rgVec3f(pitch, pitch, pitch);
        for (unsigned int axis = 0; axis < 3; ++axis)
        {
            const double extent = static_cast<double>(fov.m_max[axis]) - fov.m_min[axis];
            const double samples = std::floor(extent / pitch + 1e-5) + 1;
            if (!std::isfinite(samples) || samples < 2 || samples > 65536)
                throw rg::Exception(L"Invalid reconstruction FOV or derived grid size.");
            size[axis] = static_cast<unsigned int>(samples);
            center[axis] = (fov.m_min[axis] + fov.m_max[axis]) / 2;
        }
    }
    m_sum = rg::rad::createVolume(memory, config.rigelDevice, size, spacing, center);
    // Saved RAW voxels and GGEMS use increasing +X/+Y/+Z world coordinates.
    for (unsigned int axis = 0; axis < 3; ++axis)
    {
        auto direction = rgVec3f(0, 0, 0);
        direction[axis] = 1;
        m_sum->setDirectionVector(axis, direction);
    }
    m_sum->setOrigin(rgPoint3f(center[0] - static_cast<float>(size[0] - 1) * spacing[0] / 2,
                               center[1] - static_cast<float>(size[1] - 1) * spacing[1] / 2,
                               center[2] - static_cast<float>(size[2] - 1) * spacing[2] / 2));
    m_coverage = m_sum->createNew();
    m_work = m_sum->createNew();
}

RgImage2fPtr Fusion::createProjection(unsigned int index) const
{
    if (index >= m_config.views.size())
        throw rg::Exception(L"Invalid view index.");
    const auto info = rg::rad::createProjectionInfo(m_config.width, m_config.height, m_config.pixelPitchMm[0],
                                                    m_config.pixelPitchMm[1]);
    auto projection = RgImage2f::New(m_sum->getMemType(), info, m_config.rigelDevice);
    // Saved TIFF columns follow detector U and rows follow detector V (+Z at zero gantry angle).
    projection->setDirectionVector(0, rgVec2f(1, 0));
    projection->setDirectionVector(1, rgVec2f(0, 1));
    projection->setOrigin(rgPoint2f(-static_cast<float>(m_config.width - 1) * m_config.pixelPitchMm[0] / 2,
                                    -static_cast<float>(m_config.height - 1) * m_config.pixelPitchMm[1] / 2));
    projection->setImageIndex(index);
    return projection;
}

void Fusion::accumulate(RgImage2f* score, unsigned int index)
{
    if (m_finalized || index != m_accumulated || index >= m_config.views.size() || score->Size[0] != m_config.width ||
        score->Size[1] != m_config.height)
        throw rg::Exception(L"Accumulate each detector-sized score map once, in view order.");
    auto projection = createProjection(index);
    // Preserve the configured detector geometry when transferring SDK output pixels.
    const auto pixels = score->download();
    projection->upload(pixels.data());
    auto ones = createProjection(index);
    ones->fill(1.0f);
    m_work->fill(0, m_stream.get());
    rgBackprojection(projection.get(), m_geometry.get(), m_work.get(),
                     rg::rad::BackprojectionAlgorithmConstants::PixelDriven, true, m_stream.get());
    rg::add<float, 3>(m_sum.get(), m_work.get(), m_sum.get(), nullptr, m_stream.get());
    // Normalize with identical geometry/weights, including truncated detector coverage.
    m_work->fill(0, m_stream.get());
    rgBackprojection(ones.get(), m_geometry.get(), m_work.get(), rg::rad::BackprojectionAlgorithmConstants::PixelDriven,
                     true, m_stream.get());
    rg::add<float, 3>(m_coverage.get(), m_work.get(), m_coverage.get(), nullptr, m_stream.get());
    if (m_stream)
        m_stream->synchronize();
    ++m_accumulated;
}

void Fusion::finalize(bool createDetectionMask)
{
    if (m_finalized || m_accumulated != m_config.views.size())
        throw rg::Exception(L"Finalize only after every view was accumulated.");
    rg::div<float, 3>(m_sum.get(), m_coverage.get(), 0.0f, m_sum.get(), nullptr, m_stream.get());
    if (createDetectionMask)
    {
        rg::clamp<float, 3>(m_sum.get(), 0.0f, 1.0f, m_sum.get(), nullptr, m_stream.get());
        m_mask = m_sum->createNew();
        rgImageThresholdBinary<float, float, 3>(m_sum.get(), m_mask.get(), m_config.volumeThreshold, 0, 1, nullptr,
                                                m_stream.get());
    }
    if (m_stream)
        m_stream->synchronize();
    m_finalized = true;
}

RgImage2bPtr Fusion::reproject(unsigned int index) const
{
    if (!m_finalized || !m_mask)
        throw rg::Exception(L"Create a detection mask before forward projection.");
    auto projection = createProjection(index)->cast<unsigned char>();
    projection->setImageIndex(index);
    rgBinaryForwardProjection(m_mask.get(), m_geometry.get(), projection.get(),
                              rg::rad::ProjectionAlgorithmConstants::ExactRayDriven, false, m_stream.get());
    // The CPU/GPU SDK paths use different foreground scales; export 0/255 consistently.
    rgImageThresholdBinary<unsigned char, unsigned char, 2>(projection.get(), projection.get(), 0, 0, 255, nullptr,
                                                            m_stream.get());
    if (m_stream)
        m_stream->synchronize();
    return projection;
}
} // namespace xray
