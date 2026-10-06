#ifndef __RIGELEX_PRIOR_IMAGE_GENERATION_FILTER__
#define __RIGELEX_PRIOR_IMAGE_GENERATION_FILTER__
#include "RgFilterObject.h"


namespace rg
{
	namespace rad
	{
		template <typename T>
		class RIGELRADEX_API PriorImageGenerationFilter : public FilterObject
		{
		public:
			using Self = PriorImageGenerationFilter;
			using Pointer = std::shared_ptr<Self>;
			rgClassNameMacro(PriorImageGenerationFilter);
			rgNewMacro(Self);

		public:
			using Image3DType = typename rg::Image<T, 3>;
			using Image3DPtr = typename rg::Image<T, 3>::Pointer;

		public:
			virtual ~PriorImageGenerationFilter();

		public:
			Image3DPtr getInputVolume() const;
			void setInputVolume(Image3DPtr val);

			Image3DPtr getOutputVolume() const;
			void setOutputVolume(Image3DPtr val);

			ArtifactReductionMaterialsPtr getMaterials() const;
			void setMaterials(ArtifactReductionMaterialsPtr val);

			// 다중 임계값 분할 전 슬라이스 in-plane 가우시안 스무딩(0=off, 기본 off).
			// NMAR prior 용 — streak 오분류 억제. setSigma 미호출 호출자는 기존 동작 유지.
			float getSigma() const;
			void setSigma(float val);

			// 생성 직후 prior 잡음 정리(in-plane open -> close, 0=off, 기본 off).
			//  open  : air 영역의 밝은 speck 잡음 제거
			//  close : 아티팩트로 hole(air) 로 남은 조직 픽셀 채움
			// 슬라이스 GPU 루프 안에서 수행되므로 별도 볼륨 패스가 없다. 미호출 호출자는 기존 동작 유지.
			int getNoiseOpeningRadius() const;
			void setNoiseOpeningRadius(int val);
			int getHoleClosingRadius() const;
			void setHoleClosingRadius(int val);

		public:
			void execute(Win32Event& stopEvent) override;


		protected:
			PriorImageGenerationFilter();
			PriorImageGenerationFilter(const PriorImageGenerationFilter& rhs) = delete;
			PriorImageGenerationFilter& operator=(const PriorImageGenerationFilter& rhs) = delete;

		protected:
			struct impl;
			std::unique_ptr<impl> m_impl;
		};






	}
}

#endif
