#pragma once
#include "DataGeneration.h"
#include "RuntimePaths.h"

namespace xray::generation
{
inline rg::String defaultConfigPath()
{
    return xray::inputPath(L"01_data_generation", L"config.json");
}
} // namespace xray::generation
