#pragma once
#include "RgBpcAnalyzer.h"

namespace rg
{
    /// BPC 분류 결과를 markdown 보고서로 내보낸다. 규격 적합성을 주장하는 문서가 아니라
    /// 분류 결과를 사람이 읽을 수 있게 옮겨 적는 문서다. 합격 여부 판정은 QA Rule 이 한다.
    class RIGELANALYSIS_API BpcReportGenerator
    {
    public:
        static bool exportToMarkdown(const rg::String& filePath, const BpcAnalysisResultPtr& result);
    };
}
