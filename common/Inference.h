#pragma once
#include "Config.h"
#include <memory>
#include <nrt.h>

namespace xray
{
struct Polygon
{
    std::vector<RgPoint2f> contour;
    std::vector<std::vector<RgPoint2f>> holes;
};

// CAM is a vendor-coloured visualization, not a calibrated probability map.
RgImage2fPtr camToScoreMap(const unsigned char* bgr, unsigned int width, unsigned int height, float scoreWeight);
RgImage2fPtr polygonsToMask(unsigned int width, unsigned int height, const std::vector<Polygon>& polygons);

class Inference
{
  public:
    Inference(const Config& config, Method method);
    RgImage2fPtr predict(RgImage2f* image, double& inferenceMs, float& imageScore);

  private:
    Config m_config;
    Method m_method;
    std::unique_ptr<nrt::PredictorV2> m_predictor;
};
} // namespace xray
