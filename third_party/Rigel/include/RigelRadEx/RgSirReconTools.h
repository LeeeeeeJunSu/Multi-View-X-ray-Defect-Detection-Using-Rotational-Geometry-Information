#pragma once
#include "RgFdkReconTools.h"
#include "RgRadExDef.h"

namespace rg
{
	rgPointerDeclaration(SirReconTool);
	rgPointerDeclaration(SirReconToolFactory);
	rgPointerDeclaration(SirReconToolGroup);
	rgPointerDeclaration(SirReconToolGroupFactory);

	/**
	 * @brief SirReconTool 이 초기 볼륨의 음수 voxel 을 처리하는 방식이다.
	 *
	 * SIR 는 곱셈형 갱신을 사용하므로 음수 초기값이 남으면 반복이 발산하거나 부호가 고정된다.
	 * 초기 FDK 를 내부에서 실행하는 경로에서는 라이브러리가 이 처리를 자동으로 수행하지만,
	 * 초기 볼륨을 외부에서 주입하는 경로에서는 수행되지 않으므로 Tool 이 대신 재현한다.
	 * @ingroup RadEx
	 */
	enum class SirNegativeHandling
	{
		Offset, ///< 전역 최소값이 음수일 때만 볼륨 전체를 그만큼 이동한다(기본).
		Clip, ///< 임계(1e-4) 이하 voxel 을 임계값으로 자른다.
		None ///< 아무 처리도 하지 않는다.
	};

	/**
	 * @brief 통계적 반복 재구성(SIR)을 파이프라인 Tool 로 감싼다.
	 *
	 * 입력 attenuation 투영 시퀀스와 CT 기하, 그리고 **필수 초기 볼륨**으로 attenuation 볼륨을
	 * 재구성한다. 초기 볼륨은 상류의 FDK 계열 Tool 이 공급하는 것을 전제로 하며, Tool 은 입력
	 * 데이터를 변형하지 않도록 복사본에 음수 처리를 적용한 뒤 반복 재구성의 시작값으로 사용한다.
	 *
	 * @note 후처리(FDK 혼합·고주파 융합)와 FDK 세기 스케일은 노출하지 않는다. 해당 기능은 내부
	 * 초기 FDK 실행 경로를 전제로 하므로 초기 볼륨 주입 경로에서는 동작하지 않는다.
	 * @note FOV 원형 마스킹은 사용하지 않는다(라이브러리 기본값과 동일). 마스킹된 0 voxel 은
	 * 곱셈형 갱신에서 회복되지 않는다.
	 * @note 실행 장치는 제한하지 않는다. 반복 재구성은 자체 pass 관리로 장치를 배분한다.
	 * @note RIL_CT 라이선스가 필요하다.
	 * @ingroup RadEx
	 */
	class RIGELRADEX_API SirReconTool : public PipelineTool
	{
	public:
		using Self = SirReconTool;
		using Pointer = SirReconToolPtr;

		rgNewMacro(Self);
		rgClassNameMacro(SirReconTool);

	public:
		~SirReconTool() override;

		PipelineRunResultPtr run(Win32Event& stopEvent) override;
		PipelineToolPtr copy() const override;

		void setNumberOfIteration(int value);
		int getNumberOfIteration() const;

		void setNumberOfSubset(int value);
		int getNumberOfSubset() const;

		void setRegularizationType(rad::RegularizationType type);
		rad::RegularizationType getRegularizationType() const;

		/// 정규화 세기이다. [0, 1] 로 클램프된다.
		void setLambda(float value);
		float getLambda() const;

		/// Huber 정규화의 에지 임계이다. 다른 정규화 타입에서는 무시된다.
		void setDelta(float value);
		float getDelta() const;

		void setSubsetSizeOptimization(bool enabled);
		bool getSubsetSizeOptimization() const;

		void setNegativeHandling(SirNegativeHandling handling);
		SirNegativeHandling getNegativeHandling() const;

		void setProjectionAlgorithm(rad::ProjectionAlgorithmConstants algorithm);
		rad::ProjectionAlgorithmConstants getProjectionAlgorithm() const;

		void setMatchedBackprojectionEnabled(bool enabled);
		bool getMatchedBackprojectionEnabled() const;

		void setRoiReconstruction(bool enabled);
		bool getRoiReconstruction() const;

		void setVolumeSize(const RgSize3u& size);
		RgSize3u getVolumeSize() const;
		void setVolumeSpacing(const RgVec3f& spacing);
		RgVec3f getVolumeSpacing() const;
		void setVolumeOffset(const RgVec3f& offset);
		RgVec3f getVolumeOffset() const;

		rgPipelineToolDefaultSerialization(SirReconTool);

	protected:
		SirReconTool();
	};

	/// @ingroup RadEx
	class RIGELRADEX_API SirReconToolFactory : public PipelineToolFactory
	{
	public:
		using Self = SirReconToolFactory;
		using Pointer = SirReconToolFactoryPtr;

		rgNewMacro(Self);
		rgClassNameMacro(SirReconToolFactory);

		/// 요구 Feature 는 값이므로 cpp 의 rgToolRequiresFeaturesImpl 에 둔다.
		rgToolRequiresFeatures();

	public:
		~SirReconToolFactory() override;
		String getToolTypeId() const override;
		PipelineToolPtr create() const override;
		/// 재구성 ToolGroup 의 내부 프리미티브이므로 사용자 ToolList 에는 노출하지 않는다.
		bool isVisibleInToolList() const override;

	protected:
		SirReconToolFactory();
	};

	/**
	 * @brief 초기 볼륨 생성 단계와 SIR 를 고정 그래프로 구성하는 복합 Tool.
	 *
	 * 그래프는 [OutOfPlane Artifact Reduction] → [SMART Projection Correction] → [FDK] → [SIR] 로
	 * 고정이며 생성자에서 한 번만 구성한다. FdkReconToolGroup 을 중첩하지 않고 같은 프리미티브를
	 * 직접 자식으로 조합하며, 경로 선택은 mode 파라미터가 아니라 자식의 bypass 토글로 한다.
	 *
	 * 기본값은 OOP·SMART 모두 off(bypass) 이므로 "FDK 초기 볼륨 → SIR" 이다. SMART 를 켜면 SIR 가
	 * 보정 시퀀스를 반복하고 초기 볼륨도 보정 시퀀스 FDK 가 되며, metal-replace payload 는 FDK 와
	 * SIR 양쪽에 전달된다. OOP 를 켜면 FDK 가 비선형 역투영으로 초기 볼륨을 만든다. FDK·SIR 자식은
	 * bypass 할 수 없다.
	 * @note 구 버전(recon/mode 기반) 그래프를 복원하면 자식 타입 시그니처로 구 mode 를 추론해
	 * 고정 그래프로 1회 이관한다.
	 * @note 초기 볼륨을 만드는 FDK 자식은 항상 원형 마스크를 끈다. 마스킹으로 0 이 된 voxel 은
	 * 곱셈형 반복 갱신에서 회복되지 않아 FOV 경계가 결과에 그대로 남는다.
	 * @ingroup RadEx
	 */
	class RIGELRADEX_API SirReconToolGroup : public PipelineToolGroup
	{
	public:
		using Self = SirReconToolGroup;
		using Pointer = SirReconToolGroupPtr;

		rgNewMacro(Self);
		rgClassNameMacro(SirReconToolGroup);

	public:
		~SirReconToolGroup() override;

		PipelineRunResultPtr run(Win32Event& stopEvent) override;
		PipelineToolPtr copy() const override;
		void copyFrom(const PipelineTool* rhs) override;

		/**
		 * @brief FDK 자식의 fdk/volume 값을 선택 단계(OOP/SMART) 자식으로 전파한다.
		 * @details 고정 그래프 안에서 재구성 파라미터의 단일 소스는 초기 볼륨을 만드는 FDK 자식이다.
		 * 선택 단계의 같은 파라미터는 UI 에서 숨기고 실행 직전에 이 함수로 동기화한다.
		 */
		void synchronizeSharedChildParameters();

		/// SMART 자식에 전달할 런타임 주입(직렬화 제외).
		void setArtifactReductionMaterials(rad::ArtifactReductionMaterialsPtr materials);
		rad::ArtifactReductionMaterialsPtr getArtifactReductionMaterials() const;
		void setBhcParameter(rad::bhc::BhcParameterPtr parameter);
		rad::bhc::BhcParameterPtr getBhcParameter() const;

		/// 고정 그래프의 자식 접근자이다.
		OutOfPlaneArtifactReductionToolPtr getOutOfPlaneTool() const;
		SMARTToolPtr getSmartTool() const;
		InternalFDKToolPtr getInitialFdkTool() const;
		SirReconToolPtr getSirTool() const;

	protected:
		SirReconToolGroup();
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
			cereal::construct<SirReconToolGroup>& construct, const uint version);

		bool buildFixedGraph();
		bool isFixedGraph() const;
		bool migrateLegacyGraph();

		rad::ArtifactReductionMaterialsPtr m_materials;
		rad::bhc::BhcParameterPtr m_bhc;
	};

	/// @ingroup RadEx
	class RIGELRADEX_API SirReconToolGroupFactory : public PipelineToolFactory
	{
	public:
		using Self = SirReconToolGroupFactory;
		using Pointer = SirReconToolGroupFactoryPtr;

		rgNewMacro(Self);
		rgClassNameMacro(SirReconToolGroupFactory);

		/// 고정 그래프의 bypass 불가 자식이 RIL_CT 와 RIL_IRT 을 둘 다 요구한다.
		/// 단일 Feature 매크로로 표현할 수 없어 손으로 구현한다. 값은 cpp 에 있다.
		bool isAvailableUnderCurrentLicense() const override;
		String getLicenseRequirementMessage() const override;

	public:
		~SirReconToolGroupFactory() override;
		String getToolTypeId() const override;
		PipelineToolPtr create() const override;

	protected:
		SirReconToolGroupFactory();
	};
}

rgRegisterSerializableClass(rg::SirReconTool, rg::PipelineTool, 0);
rgRegisterSerializableClass(rg::SirReconToolGroup, rg::PipelineToolGroup, 0);
