#ifndef __RIGELEX_METAL_ARTIFACT_REDUCTION_FILTER__
#define __RIGELEX_METAL_ARTIFACT_REDUCTION_FILTER__
#include "RgVolumeList.h"
#include "RgFilterObject.h"



namespace rg
{
	namespace rad
	{
		// MAR 보정 엔진 선택. Auto 면 Materials 개수로 자동 분기(하위호환), 명시 시 해당 엔진을 강제한다.
		// OMAR 는 Auto 로 선택되지 않는다(명시 전용). Materials 구성이 NMAR 와 동일해 자동 구분이 불가하고,
		// 금속이 공기/폐에 근접한 케이스에서 신규 아티팩트를 만들 수 있어(O-MAR 논문 금기증) opt-in 으로만 동작한다.
		enum class MetalArtifactReductionMethod { Auto, LIMAR, NMAR, OMAR };

		template <typename T>
		class RIGELRADEX_API  MetalArtifactReductionFilter : public FilterObject
		{
		public:
			using Self = MetalArtifactReductionFilter;
			using Pointer = std::shared_ptr<Self>;
			rgClassNameMacro(MetalArtifactReductionFilter);
			rgNewMacro(Self);

		public:
			using Image3DType = typename rg::Image<T, 3>;
			using Image3DPtr = typename rg::Image<T, 3>::Pointer;
			using VolumeListPtr = typename VolumeList<T>::Pointer;


		public:
			virtual ~MetalArtifactReductionFilter();

		public:
			void setGeometry(rg::rad::ThreeDGeometry* val);
			rg::rad::ThreeDGeometry* getGeometry() const;

			Image3DPtr getInputProjection() const;
			void setInputProjection(Image3DPtr val);

			Image3DPtr getOutputProjection() const;
			void setOutputProjection(Image3DPtr val);

			void setInitialVolume(VolumeListPtr val);
			VolumeListPtr getInitialVolume() const;

			void setMetalVolume(VolumeListPtr val);
			VolumeListPtr getMetalVolume() const;

			void setParameter(const MetalArtifactReductionParam& param);

			// 보정 엔진을 명시한다. 기본 Auto(Materials 개수 기반 자동 분기).
			void setMethod(MetalArtifactReductionMethod val);
			MetalArtifactReductionMethod getMethod() const;

		public:
			void execute(Win32Event& stopEvent) override;


		protected:
			MetalArtifactReductionFilter();
			MetalArtifactReductionFilter(const MetalArtifactReductionFilter& rhs) = delete;
			MetalArtifactReductionFilter& operator=(const MetalArtifactReductionFilter& rhs) = delete;

		protected:
			struct impl;
			std::unique_ptr<impl> m_impl;
		};


	}
}



#endif