#pragma once
#include <RigelCore/RgFilePath.h>

namespace xray
{
// CMake embeds the checkout location so launching from any working directory uses the same files.
inline rg::String projectPath(const rg::String& relative)
{
    return rg::FilePath::join(rg::String(XRAY_SOURCE_DIR), relative);
}

inline rg::String inputPath(const rg::String& project, const rg::String& relative)
{
    return projectPath(rg::String(L"Data/input/") + project + L"/" + relative);
}

inline rg::String outputPath(const rg::String& project, const rg::String& relative)
{
    return projectPath(rg::String(L"Data/output/") + project + L"/" + relative);
}
} // namespace xray
