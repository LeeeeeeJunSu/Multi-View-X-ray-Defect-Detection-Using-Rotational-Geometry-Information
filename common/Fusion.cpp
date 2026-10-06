#include "Fusion.h"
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
    m_sum = rg::rad::createVolume(
        memory, config.rigelDevice, rgSize3u(config.volumeSize[0], config.volumeSize[1], config.volumeSize[2]),
        rgVec3f(config.voxelSpacingMm[0], config.voxelSpacingMm[1], config.voxelSpacingMm[2]),
        rgVec3f(config.volumeCenterMm[0], config.volumeCenterMm[1], config.volumeCenterMm[2]));
    m_coverage = m_sum->createNew();
    m_work = m_sum->createNew();
    m_geometry = rg::rad::ConebeamGeometry::New();
    for (const auto& view : config.views)
        m_geometry->addProjection(config.sodMm, config.sddMm, view.gantryAngleDeg[0], view.gantryAngleDeg[1],
                                  view.gantryAngleDeg[2], view.detectorOffsetMm[0], view.detectorOffsetMm[1],
                                  view.sourceOffsetMm[0], view.sourceOffsetMm[1]);
}

RgImage2fPtr Fusion::createProjection(unsigned int index) const
{
    if (index >= m_config.views.size())
        throw rg::Exception(L"Invalid view index.");
    const auto info = rg::rad::createProjectionInfo(m_config.width, m_config.height, m_config.pixelPitchMm[0],
                                                    m_config.pixelPitchMm[1]);
    auto projection = RgImage2f::New(m_sum->getMemType(), info, m_config.rigelDevice);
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

void Fusion::finalize()
{
    if (m_finalized || m_accumulated != m_config.views.size())
        throw rg::Exception(L"Finalize only after every view was accumulated.");
    rg::div<float, 3>(m_sum.get(), m_coverage.get(), 0.0f, m_sum.get(), nullptr, m_stream.get());
    rg::clamp<float, 3>(m_sum.get(), 0.0f, 1.0f, m_sum.get(), nullptr, m_stream.get());
    m_mask = m_sum->createNew();
    rgImageThresholdBinary<float, float, 3>(m_sum.get(), m_mask.get(), m_config.volumeThreshold, 0, 1, nullptr,
                                            m_stream.get());
    if (m_stream)
        m_stream->synchronize();
    m_finalized = true;
}

RgImage2bPtr Fusion::reproject(unsigned int index) const
{
    if (!m_finalized)
        throw rg::Exception(L"Finalize fusion before forward projection.");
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
