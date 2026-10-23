#pragma once
#include "Config.h"
#include <memory>
#include <nrt.h>

namespace xray
{
class Inference
{
  public:
    Inference(const Config& config, Method method);
    void savePredictor(const rg::String& path);
    RgImage2fPtr predict(RgImage2f* image, double& inferenceMs, float& imageScore);

  private:
    Config m_config;
    Method m_method;
    std::unique_ptr<nrt::PredictorV2> m_predictor;
};
} // namespace xray
