#pragma once

#include "RgJobTemplate.h"

namespace rg
{
	/**
	 * @brief 테스트와 예제에서 사용하는 과거 JobTemplate 편의 preset을 제공한다.
	 * @details catalog 등록이나 런타임 Job 종류 탐색에는 사용하지 않는다.
	 * @ingroup Pipeline
	 */
	class RIGELPIPELINE_API JobTemplatePresets
	{
	public:
		static JobTemplate Image2DAnalysis();
		static JobTemplate Image2DProcessing();
		static JobTemplate ImageSequenceAnalysis();
		static JobTemplate ImageFileListProcessing();
		static JobTemplate CtProjectionReconstruction();
	};
}
