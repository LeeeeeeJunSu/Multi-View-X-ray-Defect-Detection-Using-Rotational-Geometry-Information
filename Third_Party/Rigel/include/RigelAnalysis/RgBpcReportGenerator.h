#pragma once
#include "RgBpcAnalyzer.h"

namespace rg
{
    class RIGELANALYSIS_API BpcReportGenerator
    {
    public:
        static bool exportToMarkdown(const rg::String& filePath, const BpcAnalysisResultPtr& result);
    };
}
