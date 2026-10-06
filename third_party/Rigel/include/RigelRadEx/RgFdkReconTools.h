#pragma once
#include "RgCtGeometryDataObject.h"
#include "RgArtifactReductionMaterials.h"
#include "RgBhcParameter.h"
#include "RgFDKParameter.h"
#include "RgIVolumeSink.h"
#include "RgSMARTParameter.h"
#include "RigelPipeline/RgPipelineImageDataObject.h"
#include "RigelPipeline/RgPipelineTool.h"
#include "RigelPipeline/RgPipelineToolFactory.h"
#include "RigelPipeline/RgPipelineToolGroup.h"
#include "RigelRad/RgRadDef.h"

namespace rg
{
	rgPointerDeclaration(PipelineVolumePreprocessorDataObject);
	rgPointerDeclaration(PipelineOutOfPlaneReductionDataObject);
	rgPointerDeclaration(InternalFDKTool);
	rgPointerDeclaration(InternalFDKToolFactory);
	rgPointerDeclaration(OutOfPlaneArtifactReductionTool);
	rgPointerDeclaration(OutOfPlaneArtifactReductionToolFactory);
	rgPointerDeclaration(SMARTTool);
	rgPointerDeclaration(SMARTToolFactory);
	rgPointerDeclaration(FdkReconToolGroup);
	rgPointerDeclaration(FdkReconToolGroupFactory);

	/**
	 * @brief InternalFDKTool 의 역투영 동작 모드이다.
	 * @ingroup RadEx
	 */
	enum class FdkBackprojectionMode
	{
		Fdk, ///< 표준 FDK 역투영.
		NlbpReferenceMin, ///< 비선형 역투영용 참조 볼륨(min) 재구성.
		Nonlinear ///< 참조 볼륨을 사용하는 비선형 역투영.
	};

	/**
	 * @brief 최종 볼륨 sink 에 등록할 volume preprocessor 를 전달하는 런타임 payload 이다.
	 *
	 * SMART 가 metal-replace preprocessor 를 생성하면 이 데이터 객체로 하류 FDK Tool 에 넘긴다.
	 * preprocessor 가 metal 볼륨 목록을 자체 보유하므로 포인터만 담아도 수명이 해결된다.
	 * 런타임 전용이며 직렬화하지 않는다.
	 * @ingroup RadEx
	 */
	class RIGELRADEX_API PipelineVolumePreprocessorDataObject : public PipelineDataObject
	{
	public:
		using Self = PipelineVolumePreprocessorDataObject;
		using Pointer = PipelineVolumePreprocessorDataObjectPtr;
		using PreprocessorPtr = typename rad::InternalVolumePreprocessor<float>::Pointer;

		rgNewMacro(Self);
		rgClassNameMacro(PipelineVolumePreprocessorDataObject);

	public:
		~PipelineVolumePreprocessorDataObject() override;

		/**
		 * @brief 이 데이터 객체의 dataType 문자열을 반환한다.
		 * @return "VolumePreprocessor".
		 */
		static const String& DataType();

		PreprocessorPtr getPreprocessor() const;
		void setPreprocessor(PreprocessorPtr preprocessor);

	protected:
		PipelineVolumePreprocessorDataObject();

	private:
		PreprocessorPtr m_preprocessor;
	};

	/**
	 * @brief 면외(out-of-plane) 아티팩트 저감을 위한 비선형 역투영 참조 payload 이다.
	 *
	 * OutOfPlaneArtifactReductionTool 이 만든 참조 볼륨(NlbpReferenceMin 재구성)과 비선형 역투영
	 * 파라미터를 함께 담아 하류 재구성 Tool 로 전달한다. 런타임 전용이며 직렬화하지 않는다.
	 * @ingroup RadEx
	 */
	class RIGELRADEX_API PipelineOutOfPlaneReductionDataObject : public PipelineDataObject
	{
	public:
		using Self = PipelineOutOfPlaneReductionDataObject;
		using Pointer = PipelineOutOfPlaneReductionDataObjectPtr;

		rgNewMacro(Self);
		rgClassNameMacro(PipelineOutOfPlaneReductionDataObject);

	public:
		~PipelineOutOfPlaneReductionDataObject() override;

		/**
		 * @brief 이 데이터 객체의 dataType 문자열을 반환한다.
		 * @return "OutOfPlaneReduction".
		 */
		static const String& DataType();

		RgImage3fPtr getReferenceVolume() const;
		void setReferenceVolume(RgImage3fPtr volume);

		const rad::NonLinearBackprojectionParam& getNonlinearBackprojectionParam() const;
		void setNonlinearBackprojectionParam(const rad::NonLinearBackprojectionParam& parameter);

	protected:
		PipelineOutOfPlaneReductionDataObject();

	private:
		RgImage3fPtr m_referenceVolume;
		rad::NonLinearBackprojectionParam m_parameter;
	};

	/**
	 * @brief InternalFDK 재구성을 파이프라인 Tool 로 감싼다.
	 *
	 * 입력 attenuation 투영 시퀀스와 CT 기하로 attenuation 볼륨을 재구성한다. 다중 GPU·분할 실행은
	 * InternalFDK 구현에 위임한다.
	 * @note RIL_CT 라이선스가 필요하다.
	 * @ingroup RadEx
	 */
	class RIGELRADEX_API InternalFDKTool : public PipelineTool
	{
	public:
		using Self = InternalFDKTool;
		using Pointer = InternalFDKToolPtr;

		rgNewMacro(Self);
		rgClassNameMacro(InternalFDKTool);

	public:
		~InternalFDKTool() override;

		PipelineRunResultPtr run(Win32Event& stopEvent) override;
		PipelineToolPtr copy() const override;

		void setFdkParameter(const rad::FDKParameter& parameter);
		rad::FDKParameter getFdkParameter() const;

		void setRoundMask(bool roundMask);
		bool getRoundMask() const;

		void setBackprojectionMode(FdkBackprojectionMode mode);
		FdkBackprojectionMode getBackprojectionMode() const;

		void setNonlinearBackprojectionParam(const rad::NonLinearBackprojectionParam& parameter);
		rad::NonLinearBackprojectionParam getNonlinearBackprojectionParam() const;

		void setVolumeSize(const RgSize3u& size);
		RgSize3u getVolumeSize() const;
		void setVolumeSpacing(const RgVec3f& spacing);
		RgVec3f getVolumeSpacing() const;
		void setVolumeOffset(const RgVec3f& offset);
		RgVec3f getVolumeOffset() const;

		rgPipelineToolDefaultSerialization(InternalFDKTool);

	protected:
		InternalFDKTool();
	};

	/// @ingroup RadEx
	class RIGELRADEX_API InternalFDKToolFactory : public PipelineToolFactory
	{
	public:
		using Self = InternalFDKToolFactory;
		using Pointer = InternalFDKToolFactoryPtr;

		rgNewMacro(Self);
		rgClassNameMacro(InternalFDKToolFactory);

		/// 요구 Feature 는 값이므로 cpp 의 rgToolRequiresFeaturesImpl 에 둔다.
		rgToolRequiresFeatures();

	public:
		~InternalFDKToolFactory() override;
		String getToolTypeId() const override;
		PipelineToolPtr create() const override;
		/// 재구성 ToolGroup 의 내부 프리미티브이므로 사용자 ToolList 에는 노출하지 않는다.
		bool isVisibleInToolList() const override;

	protected:
		InternalFDKToolFactory();
	};

	/**
	 * @brief 면외(out-of-plane) 아티팩트 저감 payload 를 만드는 Tool 이다.
	 *
	 * 입력 attenuation 시퀀스와 CT 기하로 참조 볼륨을 재구성(NlbpReferenceMin, 원형 마스크 해제)하고,
	 * 비선형 역투영 파라미터와 함께 payload 로 출력한다. 하류 재구성 Tool 은 이 payload 를 받으면
	 * 비선형 역투영으로 전환한다. 이 단계는 기본적으로 bypass(off) 이며, off 이면 payload 를 비운다.
	 * @note 참조 재구성용 볼륨 기하는 이 Tool 이 직접 소유한다. 최종 재구성과 같은 값을 권장한다.
	 * @note RIL_CT 라이선스가 필요하다.
	 * @ingroup RadEx
	 */
	class RIGELRADEX_API OutOfPlaneArtifactReductionTool : public PipelineTool
	{
	public:
		using Self = OutOfPlaneArtifactReductionTool;
		using Pointer = OutOfPlaneArtifactReductionToolPtr;

		rgNewMacro(Self);
		rgClassNameMacro(OutOfPlaneArtifactReductionTool);

	public:
		~OutOfPlaneArtifactReductionTool() override;

		PipelineRunResultPtr run(Win32Event& stopEvent) override;
		PipelineToolPtr copy() const override;

		void setFdkParameter(const rad::FDKParameter& parameter);
		rad::FDKParameter getFdkParameter() const;

		void setNonlinearBackprojectionParam(const rad::NonLinearBackprojectionParam& parameter);
		rad::NonLinearBackprojectionParam getNonlinearBackprojectionParam() const;

		void setVolumeSize(const RgSize3u& size);
		RgSize3u getVolumeSize() const;
		void setVolumeSpacing(const RgVec3f& spacing);
		RgVec3f getVolumeSpacing() const;
		void setVolumeOffset(const RgVec3f& offset);
		RgVec3f getVolumeOffset() const;

		rgPipelineToolDefaultSerialization(OutOfPlaneArtifactReductionTool);

	protected:
		OutOfPlaneArtifactReductionTool();
	};

	/// @ingroup RadEx
	class RIGELRADEX_API OutOfPlaneArtifactReductionToolFactory : public PipelineToolFactory
	{
	public:
		using Self = OutOfPlaneArtifactReductionToolFactory;
		using Pointer = OutOfPlaneArtifactReductionToolFactoryPtr;

		rgNewMacro(Self);
		rgClassNameMacro(OutOfPlaneArtifactReductionToolFactory);

		/// 요구 Feature 는 값이므로 cpp 의 rgToolRequiresFeaturesImpl 에 둔다.
		rgToolRequiresFeatures();

	public:
		~OutOfPlaneArtifactReductionToolFactory() override;
		String getToolTypeId() const override;
		PipelineToolPtr create() const override;
		/// 재구성 ToolGroup 의 내부 프리미티브이므로 사용자 ToolList 에는 노출하지 않는다.
		bool isVisibleInToolList() const override;

	protected:
		OutOfPlaneArtifactReductionToolFactory();
	};

	/**
	 * @brief SMART(BHC/MAR 통합) 투영 보정을 파이프라인 Tool 로 감싼다.
	 *
	 * 측정 attenuation 시퀀스와 초기 볼륨으로 보정 시퀀스를 만들고, metal-replace preprocessor 가
	 * 생성되면 최종 FDK 에 전달할 payload 로 함께 출력한다.
	 *
	 * `initialVolume` 입력은 선택이다. 연결되면 그 볼륨을 초기 볼륨으로 사용하고(외부 초기 볼륨 계약),
	 * 연결되지 않으면 이 Tool 이 자체 `volume/*` 파라미터로 초기 FDK 를 직접 실행한다(자기완결 경로).
	 * `outOfPlaneReduction` payload 가 들어오면 자기완결 초기 FDK 를 비선형 역투영으로 전환하며,
	 * 이 경우 payload 를 소비하고 하류로 전달하지 않는다(bypass 일 때만 그대로 통과한다).
	 * @note 자기완결 경로의 `volume/*` 는 최종 재구성과 같은 값을 권장한다.
	 * @note `initialVolume` 과 `outOfPlaneReduction` 이 동시에 연결되면 payload 는 **무시된다**.
	 * 외부 초기 볼륨이 이미 확정된 값이라 비선형 역투영으로 다시 만들 대상이 없고, 실행 경로는
	 * payload 를 소비한 것으로 보아 출력으로도 전달하지 않는다. 재구성 ToolGroup 의 고정 그래프에서는
	 * `initialVolume` 을 연결하지 않으므로 이 조합은 나타나지 않으며, Tool 을 단독으로 조립할 때만
	 * 주의하면 된다(payload 를 쓰려면 `initialVolume` 을 연결하지 않아야 한다).
	 * @note Materials 와 BHC 파라미터는 런타임 주입이며 직렬화하지 않는다.
	 * @ingroup RadEx
	 */
	class RIGELRADEX_API SMARTTool : public PipelineTool
	{
	public:
		using Self = SMARTTool;
		using Pointer = SMARTToolPtr;

		rgNewMacro(Self);
		rgClassNameMacro(SMARTTool);

	public:
		~SMARTTool() override;

		PipelineRunResultPtr run(Win32Event& stopEvent) override;
		PipelineToolPtr copy() const override;

		/// 런타임 주입(직렬화 제외).
		void setArtifactReductionMaterials(rad::ArtifactReductionMaterialsPtr materials);
		rad::ArtifactReductionMaterialsPtr getArtifactReductionMaterials() const;

		/// 런타임 주입(직렬화 제외). BHC 엔진이 선택되는 조합에서는 필수이다.
		void setBhcParameter(rad::bhc::BhcParameterPtr parameter);
		rad::bhc::BhcParameterPtr getBhcParameter() const;

		void setFdkParameter(const rad::FDKParameter& parameter);
		rad::FDKParameter getFdkParameter() const;

		void setBhcOverride(rad::BhcEngine engine);
		rad::BhcEngine getBhcOverride() const;

		void setMarParameter(const rad::MarParameter& parameter);
		rad::MarParameter getMarParameter() const;

		void setGpuMemoryBudget(size_t bytes);
		size_t getGpuMemoryBudget() const;

		/// 자기완결 초기 FDK 의 볼륨 기하이다(initialVolume 미연결 경로에서만 사용한다).
		void setVolumeSize(const RgSize3u& size);
		RgSize3u getVolumeSize() const;
		void setVolumeSpacing(const RgVec3f& spacing);
		RgVec3f getVolumeSpacing() const;
		void setVolumeOffset(const RgVec3f& offset);
		RgVec3f getVolumeOffset() const;

		rgPipelineToolDefaultSerialization(SMARTTool);

	protected:
		SMARTTool();

	private:
		rad::ArtifactReductionMaterialsPtr m_materials;
		rad::bhc::BhcParameterPtr m_bhc;
	};

	/// @ingroup RadEx
	class RIGELRADEX_API SMARTToolFactory : public PipelineToolFactory
	{
	public:
		using Self = SMARTToolFactory;
		using Pointer = SMARTToolFactoryPtr;

		rgNewMacro(Self);
		rgClassNameMacro(SMARTToolFactory);

		/// 요구 Feature 는 값이므로 cpp 의 rgToolRequiresFeaturesImpl 에 둔다.
		rgToolRequiresFeatures();

	public:
		~SMARTToolFactory() override;
		String getToolTypeId() const override;
		PipelineToolPtr create() const override;
		/// 재구성 ToolGroup 의 내부 프리미티브이므로 사용자 ToolList 에는 노출하지 않는다.
		bool isVisibleInToolList() const override;

	protected:
		SMARTToolFactory();
	};

	/**
	 * @brief FDK 재구성 파이프라인을 고정 그래프로 구성하는 복합 Tool.
	 *
	 * 그래프는 [OutOfPlane Artifact Reduction] → [SMART Projection Correction] → [FDK] 로 고정이며
	 * 생성자에서 한 번만 구성한다. 그룹 자신은 파라미터를 소유하지 않고 재구성 파라미터는 각 자식
	 * Tool 이 직접 소유·노출한다. 경로 선택은 mode 파라미터가 아니라 자식의 bypass 토글로 한다.
	 *
	 * 기본값은 OOP·SMART 모두 off(bypass) 이므로 순수 FDK 재구성이다. SMART 만 켜면 SMART 보정
	 * 경로, OOP 만 켜면 비선형 역투영 경로, 둘 다 켜면 SMART 의 자기완결 초기 FDK 가 비선형 역투영이
	 * 되는 경로가 된다(최종 재구성은 항상 일반 FDK). 최종 FDK 자식은 bypass 할 수 없다.
	 * @note 구 버전(recon/mode 기반) 그래프를 복원하면 자식 타입 시그니처로 구 mode 를 추론해
	 * 고정 그래프로 1회 이관한다.
	 * @note 클러스터(다중) 볼륨은 지원하지 않는다. 해당 구성은 FDK 파사드 경로를 사용한다.
	 * @ingroup RadEx
	 */
	class RIGELRADEX_API FdkReconToolGroup : public PipelineToolGroup
	{
	public:
		using Self = FdkReconToolGroup;
		using Pointer = FdkReconToolGroupPtr;

		rgNewMacro(Self);
		rgClassNameMacro(FdkReconToolGroup);

	public:
		~FdkReconToolGroup() override;

		PipelineRunResultPtr run(Win32Event& stopEvent) override;
		PipelineToolPtr copy() const override;
		void copyFrom(const PipelineTool* rhs) override;

		/**
		 * @brief 최종 FDK 자식의 fdk/volume 값을 선택 단계(OOP/SMART) 자식으로 전파한다.
		 * @details 고정 그래프 안에서 재구성 파라미터의 단일 소스는 최종 FDK 자식이다. 선택 단계의
		 * 같은 파라미터는 UI 에서 숨기고 실행 직전에 이 함수로 동기화한다. 파라미터를 그리드 밖에서
		 * 바꾼 뒤 실행 없이 상태를 맞추고 싶을 때 직접 호출할 수 있다.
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
		InternalFDKToolPtr getFinalFdkTool() const;

	protected:
		FdkReconToolGroup();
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
			cereal::construct<FdkReconToolGroup>& construct, const uint version);

		bool buildFixedGraph();
		bool isFixedGraph() const;
		bool migrateLegacyGraph();

		rad::ArtifactReductionMaterialsPtr m_materials;
		rad::bhc::BhcParameterPtr m_bhc;
	};

	/// @ingroup RadEx
	class RIGELRADEX_API FdkReconToolGroupFactory : public PipelineToolFactory
	{
	public:
		using Self = FdkReconToolGroupFactory;
		using Pointer = FdkReconToolGroupFactoryPtr;

		rgNewMacro(Self);
		rgClassNameMacro(FdkReconToolGroupFactory);

		/// 요구 Feature 는 값이므로 cpp 의 rgToolRequiresFeaturesImpl 에 둔다.
		rgToolRequiresFeatures();

	public:
		~FdkReconToolGroupFactory() override;
		String getToolTypeId() const override;
		PipelineToolPtr create() const override;

	protected:
		FdkReconToolGroupFactory();
	};
}

rgRegisterSerializableClass(rg::InternalFDKTool, rg::PipelineTool, 0);
rgRegisterSerializableClass(rg::OutOfPlaneArtifactReductionTool, rg::PipelineTool, 0);
rgRegisterSerializableClass(rg::SMARTTool, rg::PipelineTool, 0);
rgRegisterSerializableClass(rg::FdkReconToolGroup, rg::PipelineToolGroup, 0);
