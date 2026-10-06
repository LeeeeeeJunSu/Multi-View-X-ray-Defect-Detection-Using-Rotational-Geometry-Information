#pragma once
#include "Config.h"
#include <RigelRad/RigelRad.h>
#include <RigelRad/RgConebeamGeometry.h>

namespace xray
{
class Fusion
{
  public:
    explicit Fusion(const Config& config);
    RgImage2fPtr createProjection(unsigned int index) const;
    void accumulate(RgImage2f* score, unsigned int index);
    void finalize();
    RgImage2bPtr reproject(unsigned int index) const;
    RgImage3fPtr scoreVolume() const
    {
        return m_sum;
    }
    RgImage3fPtr maskVolume() const
    {
        return m_mask;
    }
    rg::rad::ConebeamGeometryPtr geometry() const
    {
        return m_geometry;
    }

  private:
    Config m_config;
    RgImage3fPtr m_sum;
    RgImage3fPtr m_coverage;
    RgImage3fPtr m_mask;
    RgImage3fPtr m_work;
    rg::rad::ConebeamGeometryPtr m_geometry;
    rg::StreamPtr m_stream;
    unsigned int m_accumulated = 0;
    bool m_finalized = false;
};
} // namespace xray
