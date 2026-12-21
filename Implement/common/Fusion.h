#pragma once
#include "Config.h"
#include <RigelRad/RigelRad.h>
#include <RigelRad/RgConebeamGeometryISO.h>

namespace xray
{
class Fusion
{
  public:
    explicit Fusion(const Config& config);
    void accumulate(RgImage2f* score, unsigned int index);
    void finalize(bool createDetectionMask = true);
    RgImage2bPtr reproject(unsigned int index) const;
    RgImage3fPtr scoreVolume() const
    {
        return m_sum;
    }
    RgImage3fPtr maskVolume() const
    {
        return m_mask;
    }
    RgImage3fPtr coverageVolume() const
    {
        return m_coverage;
    }
    unsigned int accumulatedViews() const
    {
        return m_accumulated;
    }

  private:
    RgImage2fPtr createProjection(unsigned int index) const;
    Config m_config;
    RgImage3fPtr m_sum;
    RgImage3fPtr m_coverage;
    RgImage3fPtr m_mask;
    RgImage3fPtr m_work;
    rg::rad::ConebeamGeometryISOPtr m_geometry;
    rg::StreamPtr m_stream;
    unsigned int m_accumulated = 0;
    bool m_finalized = false;
};
} // namespace xray
