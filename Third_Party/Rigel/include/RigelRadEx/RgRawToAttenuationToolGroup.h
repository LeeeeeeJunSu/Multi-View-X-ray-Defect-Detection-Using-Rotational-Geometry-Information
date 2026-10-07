#pragma once
#include "RigelPipeline/RgPipelineToolGroup.h"
#include "RigelPipeline/RgPipelineToolFactory.h"
#include "RigelRadEx/RgCtProjectionPreprocessTools.h"

namespace rg
{
	rgPointerDeclaration(RawToAttenuationToolGroup);
	rgPointerDeclaration(RawToAttenuationToolGroupFactory);

	/**
	 * @brief raw CT 투영 시퀀스를 감쇠(attenuation) 시퀀스로 바꾸는 전처리 파이프라인 복합 Tool.
	 *
	 * 고정 그래프: [Raw To Transmittance] → [Ring Reduction] → [Bad Pixel Correction]
	 * → [Scatter Correction] → [Photon Starvation Correction] → [Denoising]
	 * → [Projection To Attenuation] → [Projection Linearization]. 생성자에서 한 번만 구성한다.
	 * 검출기 결함(불량 열·불량 화소·광자 결핍)을 컨볼루션 계열 단계보다 먼저 보정해 결함이
	 * 이웃으로 번지지 않게 한 순서다.
	 * 그룹 자신은 파라미터를 소유하지 않는다. 단계별 파라미터의 소유 관계:
	 * 각 자식 Tool 이 직접 소유·노출한다. 단계 on/off 는 자식의 bypass 토글로 한다.
	 *
	 * 기본값은 선택 단계 6종(Ring/BadPixel/Scatter/PhotonStarvation/Denoise/Linearization)이 모두
	 * off 이므로 순수 raw → transmittance → attenuation 변환이다. 필수 단계인 첫 Tool 과 -log Tool 은
	 * bypass 할 수 없고 그룹 자체도 bypass 를 지원하지 않는다.
	 *
	 * 6단계로 저장된 옛 그래프는 로드 시 이 순서로 자동 이관된다. 이관은 기존 자식을 그대로 두고
	 * 제자리에서 재배선하므로 node ID 와 파라미터 경로가 보존된다.
	 *
	 * 실행은 자식을 순차 호출하지 않고 그룹이 직접 융합 실행한다. 프레임 단위 코어를 단독 Tool 과
	 * 공유하므로 결과는 같고, 중간 시퀀스를 만들지 않아 전송과 메모리를 아낀다. 내부 계산은 GPU에서
	 * 수행하지만 다음 재구성 단계와 GPU 메모리가 겹치지 않도록 최종 출력 시퀀스는 host에 보관한다.
	 * Studio 에서 자식 하나를 지정해 실행하는 경우(내부 run target)에는 베이스 구현에 위임한다.
	 * @ingroup RadEx
	 */
	class RIGELRADEX_API RawToAttenuationToolGroup : public PipelineToolGroup
	{
	public:
		using Self = RawToAttenuationToolGroup;
		using Pointer = RawToAttenuationToolGroupPtr;

		rgNewMacro(Self);
		rgClassNameMacro(RawToAttenuationToolGroup);

	public:
		~RawToAttenuationToolGroup() override;

		PipelineRunResultPtr run(Win32Event& stopEvent) override;
		PipelineToolPtr copy() const override;
		void copyFrom(const PipelineTool* rhs) override;

		/// 고정 그래프의 자식 접근자이다.
		RawToTransmittanceToolPtr getTransmittanceTool() const;
		ProjectionRingReductionToolPtr getRingReductionTool() const;
		ProjectionBadPixelCorrectionToolPtr getBadPixelCorrectionTool() const;
		ScatterCorrectionToolPtr getScatterCorrectionTool() const;
		PhotonStarvationCorrectionToolPtr getPhotonStarvationTool() const;
		DenoisingToolPtr getDenoisingTool() const;
		ProjectionToAttenuationToolPtr getAttenuationTool() const;
		ProjectionLinearizationToolPtr getLinearizationTool() const;

		/**
		 * @brief 융합 실행의 중간 결과를 raw 파일로 덤프할 디렉터리를 설정한다.
		 * @details 비어 있으면 덤프하지 않는다. 파일 이름 끝은 이미지 크기가 된다.
		 * @param directory 덤프 디렉터리. 비우면 비활성화한다.
		 */
		void setDebugDumpDirectory(const String& directory);
		const String& getDebugDumpDirectory() const;

	protected:
		RawToAttenuationToolGroup();
		bool onGraphRestored() override;
		virtual PipelineToolPtr createChildTool(const String& toolTypeId) const;

	private:
		friend class cereal::access;

		template <typename Archive>
		void save(Archive& archive, const uint version) const;

		template <typename Archive>
		void load(Archive& archive, const uint version);

		template <typename Archive>
		static void load_and_construct(Archive& archive,
			cereal::construct<RawToAttenuationToolGroup>& construct, const uint version);

		bool buildFixedGraph();
		bool isFixedGraph() const;
		bool isLegacySixStageGraph() const;
		PipelineRunResultPtr runFused(Win32Event& stopEvent);

		String m_debugDumpDirectory;
	};

	/// @ingroup RadEx
	class RIGELRADEX_API RawToAttenuationToolGroupFactory : public PipelineToolFactory
	{
	public:
		using Self = RawToAttenuationToolGroupFactory;
		using Pointer = RawToAttenuationToolGroupFactoryPtr;

		rgNewMacro(Self);
		rgClassNameMacro(RawToAttenuationToolGroupFactory);

		/// 요구 Feature 는 값이므로 cpp 의 rgToolRequiresFeaturesImpl 에 둔다.
		rgToolRequiresFeatures();

	public:
		~RawToAttenuationToolGroupFactory() override;
		String getToolTypeId() const override;
		PipelineToolPtr create() const override;

	protected:
		RawToAttenuationToolGroupFactory();
	};
}

rgRegisterSerializableClass(rg::RawToAttenuationToolGroup, rg::PipelineToolGroup, 0);
