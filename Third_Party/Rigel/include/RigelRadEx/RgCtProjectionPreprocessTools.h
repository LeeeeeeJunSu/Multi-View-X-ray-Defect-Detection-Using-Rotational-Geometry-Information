#pragma once
#include "RigelPipeline/RgPipelineImageDataObject.h"
#include "RigelPipeline/RgPipelineTool.h"
#include "RigelPipeline/RgPipelineToolFactory.h"
#include "RigelImageProcessing/RgImageNLMDenoising.h"

namespace rg
{
	rgPointerDeclaration(RawToTransmittanceTool);
	rgPointerDeclaration(RawToTransmittanceToolFactory);
	rgPointerDeclaration(PhotonStarvationCorrectionTool);
	rgPointerDeclaration(PhotonStarvationCorrectionToolFactory);
	rgPointerDeclaration(ProjectionBadPixelCorrectionTool);
	rgPointerDeclaration(ProjectionBadPixelCorrectionToolFactory);
	rgPointerDeclaration(ScatterCorrectionTool);
	rgPointerDeclaration(ScatterCorrectionToolFactory);
	rgPointerDeclaration(ProjectionRingReductionTool);
	rgPointerDeclaration(ProjectionRingReductionToolFactory);
	rgPointerDeclaration(DenoisingTool);
	rgPointerDeclaration(DenoisingToolFactory);
	rgPointerDeclaration(ProjectionToAttenuationTool);
	rgPointerDeclaration(ProjectionToAttenuationToolFactory);
	rgPointerDeclaration(ProjectionLinearizationTool);
	rgPointerDeclaration(ProjectionLinearizationToolFactory);

	/**
	 * @brief 투영 산란 보정 방식이다.
	 * @ingroup RadEx
	 */
	enum class ProjectionScatterCorrectionMethod
	{
		None, ///< 산란 보정을 수행하지 않는다.
		Uniform, ///< 균일 산란 비율로 오프셋을 뺀다.
		Detector ///< 검출기 산란 커널로 역디컨볼루션한다.
	};

	/**
	 * @brief 투영 ring artifact 감소 방식이다.
	 * @ingroup RadEx
	 */
	enum class ProjectionRingReductionMethod
	{
		MeanCurve = 0, ///< 평균 곡선 정규화. full stripe 대응이며 기본값이다.
		Sorting = 1, ///< 열 정렬 후 행 방향 median. partial stripe 대응이다.
		VoAlgorithm5 = 2 ///< 강한 검출 필터와 전 열 gain 정규화를 결합한 Vo Algorithm 5다.
	};

	/**
	 * @brief 투영 잡음 제거 알고리즘이다.
	 * @ingroup RadEx
	 */
	enum class ProjectionDenoisingAlgorithm
	{
		NLM = 0 ///< Non-Local Means.
	};

	/**
	 * @brief raw CT 투영 시퀀스를 ushort 투과율(transmittance) 시퀀스로 변환한다.
	 *
	 * offset/air 는 터미널로 연결된 2D 영상이 있으면 그것을 우선 사용하고, 없으면 상수 파라미터를
	 * 사용한다. 출력 시퀀스에는 Transmittance 도메인과 65535 양자화 스케일을 설정한다.
	 * @note 변환 커널은 RIL_CT 기본 라이선스를 전제로 한다.
	 * @note 광자 결핍 보정은 이 Tool 에서 분리되어 PhotonStarvationCorrectionTool 이 되었다.
	 * 옛 저장물의 psc 값은 RawToAttenuationToolGroup 이 PhotonStarvationCorrectionTool 로
	 * 이관한다(#887).
	 * @ingroup RadEx
	 */
	class RIGELRADEX_API RawToTransmittanceTool : public PipelineTool
	{
	public:
		using Self = RawToTransmittanceTool;
		using Pointer = RawToTransmittanceToolPtr;

		rgNewMacro(Self);
		rgClassNameMacro(RawToTransmittanceTool);

	public:
		~RawToTransmittanceTool() override;

		PipelineRunResultPtr run(Win32Event& stopEvent) override;
		PipelineToolPtr copy() const override;

		void setOffsetValue(float value);
		float getOffsetValue() const;

		void setAirValue(float value);
		float getAirValue() const;

		/**
		 * @brief 옛 저장물에서 잡아 둔 광자 결핍 보정 값을 1회 꺼낸다.
		 * @details 값이 있으면 인자에 담고 내부 보관값을 비운다. 그룹 마이그레이션이 이 값을
		 * PhotonStarvationCorrectionTool 자식으로 옮기는 데 쓴다. 소비되지 않은 채 실행에
		 * 도달하면 run() 이 경고를 남기고 버린다.
		 * @param filterIntensity 잡아 둔 filterIntensity 를 받는다.
		 * @param airLevel 잡아 둔 airLevel 을 받는다.
		 * @return 잡아 둔 값이 있었으면 true 이다.
		 */
		bool takeLegacyPhotonStarvation(float& filterIntensity, float& airLevel);

		rgPipelineToolDefaultSerialization(RawToTransmittanceTool);

	protected:
		RawToTransmittanceTool();

		void onParametersRestoring(const ParameterGroup& loaded) override;

	private:
		/// 옛 스키마(psc/*)의 값을 잠시 담는 자리다. 현재 스키마에 없으므로 파라미터로 복원되지 않는다.
		struct LegacyPhotonStarvation
		{
			bool Present = false;
			float FilterIntensity = 0.0f;
			float AirLevel = 65535.0f;
		};

		LegacyPhotonStarvation m_legacyPhotonStarvation;
	};

	/// @ingroup RadEx
	class RIGELRADEX_API RawToTransmittanceToolFactory : public PipelineToolFactory
	{
	public:
		using Self = RawToTransmittanceToolFactory;
		using Pointer = RawToTransmittanceToolFactoryPtr;

		rgNewMacro(Self);
		rgClassNameMacro(RawToTransmittanceToolFactory);

		/// 요구 Feature 는 값이므로 cpp 의 rgToolRequiresFeaturesImpl 에 둔다.
		rgToolRequiresFeatures();

	public:
		~RawToTransmittanceToolFactory() override;
		String getToolTypeId() const override;
		PipelineToolPtr create() const override;
		bool isVisibleInToolList() const override;

	protected:
		RawToTransmittanceToolFactory();
	};

	/**
	 * @brief 투과율(transmittance) 투영 시퀀스의 광자 결핍(photon starvation)을 보정한다.
	 *
	 * 저계수 화소만 골라 끌어올리는 보정이라 입력은 투과율 도메인이어야 한다. filterIntensity 가
	 * 0이면 항등이다. 보정 프리미티브가 in-place 안전성을 보장하지 않아 out-of-place 로만 실행한다.
	 * @note airLevel 이 0 이하이면 실행 전에 실패로 끝낸다.
	 * @ingroup RadEx
	 */
	class RIGELRADEX_API PhotonStarvationCorrectionTool : public PipelineTool
	{
	public:
		using Self = PhotonStarvationCorrectionTool;
		using Pointer = PhotonStarvationCorrectionToolPtr;

		rgNewMacro(Self);
		rgClassNameMacro(PhotonStarvationCorrectionTool);

	public:
		~PhotonStarvationCorrectionTool() override;

		PipelineRunResultPtr run(Win32Event& stopEvent) override;
		PipelineToolPtr copy() const override;

		void setPhotonStarvationFilterIntensity(float value);
		float getPhotonStarvationFilterIntensity() const;

		void setPhotonStarvationAirLevel(float value);
		float getPhotonStarvationAirLevel() const;

		rgPipelineToolDefaultSerialization(PhotonStarvationCorrectionTool);

	protected:
		PhotonStarvationCorrectionTool();
	};

	/// @ingroup RadEx
	class RIGELRADEX_API PhotonStarvationCorrectionToolFactory : public PipelineToolFactory
	{
	public:
		using Self = PhotonStarvationCorrectionToolFactory;
		using Pointer = PhotonStarvationCorrectionToolFactoryPtr;

		rgNewMacro(Self);
		rgClassNameMacro(PhotonStarvationCorrectionToolFactory);

		/// 보정 프리미티브가 RIL_CT 를 검사하므로 같은 값을 선언한다.
		/// 요구 Feature 는 값이므로 cpp 의 rgToolRequiresFeaturesImpl 에 둔다.
		rgToolRequiresFeatures();

	public:
		~PhotonStarvationCorrectionToolFactory() override;
		String getToolTypeId() const override;
		PipelineToolPtr create() const override;
		bool isVisibleInToolList() const override;

	protected:
		PhotonStarvationCorrectionToolFactory();
	};

	/**
	 * @brief 투과율(transmittance) 투영 시퀀스의 불량 화소를 bad pixel map 으로 보정한다.
	 *
	 * 맵은 직렬화된 맵 파일(*.bpm)에서 읽는다. 맵 크기와 결함 위치는 파일이 갖고, 최대 결함
	 * 클러스터 크기는 이 Tool 의 파라미터가 정한다(파일에 저장된 값을 덮어쓴다). 맵 파일이
	 * 비어 있으면 시퀀스를 그대로 통과시킨다.
	 * @note 맵 크기가 투영 프레임 크기와 다르거나 파일을 읽지 못하면 실행 전에 실패로 끝낸다.
	 * @note 보정 프리미티브가 in-place 안전성을 보장하지 않아 out-of-place 로만 실행한다.
	 * @ingroup RadEx
	 */
	class RIGELRADEX_API ProjectionBadPixelCorrectionTool : public PipelineTool
	{
	public:
		using Self = ProjectionBadPixelCorrectionTool;
		using Pointer = ProjectionBadPixelCorrectionToolPtr;

		rgNewMacro(Self);
		rgClassNameMacro(ProjectionBadPixelCorrectionTool);

	public:
		~ProjectionBadPixelCorrectionTool() override;

		PipelineRunResultPtr run(Win32Event& stopEvent) override;
		PipelineToolPtr copy() const override;

		void setBadPixelMapFile(const String& value);
		const String& getBadPixelMapFile() const;

		void setMaxDefectClusterSize(int value);
		int getMaxDefectClusterSize() const;

		rgPipelineToolDefaultSerialization(ProjectionBadPixelCorrectionTool);

	protected:
		ProjectionBadPixelCorrectionTool();
	};

	/// @ingroup RadEx
	class RIGELRADEX_API ProjectionBadPixelCorrectionToolFactory : public PipelineToolFactory
	{
	public:
		using Self = ProjectionBadPixelCorrectionToolFactory;
		using Pointer = ProjectionBadPixelCorrectionToolFactoryPtr;

		rgNewMacro(Self);
		rgClassNameMacro(ProjectionBadPixelCorrectionToolFactory);

		/// 라이선스 요구가 없다 — 보정 프리미티브와 2D BPC Tool 도 게이트가 없다.
		bool isAvailableUnderCurrentLicense() const override { return true; }

	public:
		~ProjectionBadPixelCorrectionToolFactory() override;
		String getToolTypeId() const override;
		PipelineToolPtr create() const override;
		bool isVisibleInToolList() const override;

	protected:
		ProjectionBadPixelCorrectionToolFactory();
	};

	/**
	 * @brief 투과율(transmittance) 투영 시퀀스에 산란 보정을 적용한다.
	 *
	 * 방식이 None 이면 입력을 그대로 복사한다. Detector 방식은 커널과 스크래치를 시퀀스마다 한 번만
	 * 만들어 모든 프레임에 재사용한다. 산란 프리미티브는 in-place 안전성이 보장되지 않아
	 * out-of-place 로만 실행한다.
	 * @ingroup RadEx
	 */
	class RIGELRADEX_API ScatterCorrectionTool : public PipelineTool
	{
	public:
		using Self = ScatterCorrectionTool;
		using Pointer = ScatterCorrectionToolPtr;

		rgNewMacro(Self);
		rgClassNameMacro(ScatterCorrectionTool);

	public:
		~ScatterCorrectionTool() override;

		PipelineRunResultPtr run(Win32Event& stopEvent) override;
		PipelineToolPtr copy() const override;

		void setScatterMethod(ProjectionScatterCorrectionMethod method);
		ProjectionScatterCorrectionMethod getScatterMethod() const;

		void setScatterAirLevel(float value);
		float getScatterAirLevel() const;

		void setScatterToPrimaryRatio(float value);
		float getScatterToPrimaryRatio() const;

		void setScatterSigma(float value);
		float getScatterSigma() const;

		void setScatterAmplitude(float value);
		float getScatterAmplitude() const;

		rgPipelineToolDefaultSerialization(ScatterCorrectionTool);

	protected:
		ScatterCorrectionTool();
	};

	/// @ingroup RadEx
	class RIGELRADEX_API ScatterCorrectionToolFactory : public PipelineToolFactory
	{
	public:
		using Self = ScatterCorrectionToolFactory;
		using Pointer = ScatterCorrectionToolFactoryPtr;

		rgNewMacro(Self);
		rgClassNameMacro(ScatterCorrectionToolFactory);

		/// **배정 원칙에서 벗어난 의도적 예외다.**
		/// 기본 method 가 None 이라 "기본 설정에서 반드시 필요한 최소 집합" 원칙대로면
		/// 요구가 없다. 그럼에도 RIL_AAR 로 선언하는 것은 산란 보정이 AAR 등급의
		/// 대표 기능이라 UI 에서 등급을 드러내는 편이 낫다는 판단이다.
		/// 무해한 이유: 이 Tool 은 bypass 를 지원하고(setBypassSupported(true)) 입출력 terminal
		/// id/dataType 이 같으므로, 실행기가 미가용 Tool 을 강제로 우회시킨다
		/// (rgCanExecutePipelineToolUnderLicense). AAR 이 없는 고객의 CT Job 은 이 Tool 을
		/// 건너뛰고 그대로 완주한다.
		/// 요구 Feature 는 값이므로 cpp 의 rgToolRequiresFeaturesImpl 에 둔다.
		rgToolRequiresFeatures();

	public:
		~ScatterCorrectionToolFactory() override;
		String getToolTypeId() const override;
		PipelineToolPtr create() const override;
		bool isVisibleInToolList() const override;

	protected:
		ScatterCorrectionToolFactory();
	};

	/**
	 * @brief 투과율 투영 시퀀스에서 ring artifact 를 감소시킨다.
	 *
	 * 내부 필터가 연속 3D 스택(width x height x view)을 요구하므로, 입력 프레임이 하나의 연속
	 * 스택을 alias 하지 않으면 새 스택으로 한 번 pack 한 뒤 실행한다. GPU 스테이징이 필수라
	 * 계산 디바이스가 없으면 실패한다.
	 * @ingroup RadEx
	 */
	class RIGELRADEX_API ProjectionRingReductionTool : public PipelineTool
	{
	public:
		using Self = ProjectionRingReductionTool;
		using Pointer = ProjectionRingReductionToolPtr;

		rgNewMacro(Self);
		rgClassNameMacro(ProjectionRingReductionTool);

	public:
		~ProjectionRingReductionTool() override;

		PipelineRunResultPtr run(Win32Event& stopEvent) override;
		PipelineToolPtr copy() const override;

		void setMethod(ProjectionRingReductionMethod method);
		ProjectionRingReductionMethod getMethod() const;

		/**
		 * @brief Sorting 방식의 행 방향 median 창 크기를 설정한다.
		 * @param value 창 크기. 홀수 3~63 으로 보정된다.
		 */
		void setSortMedianWindow(int value);
		int getSortMedianWindow() const;

		/**
		 * @brief Sorting 방식의 결함 열 검출 SNR 임계를 설정한다. 검출된 결함 열에만 보정을 적용한다.
		 * @param value SNR 임계. 0 이면 검출 없이 모든 열에 적용한다. 음수는 0 으로 보정된다.
		 */
		void setSortDefectSnr(float value);
		float getSortDefectSnr() const;

		void setFilterStrength(float value);
		float getFilterStrength() const;

		void setUnresponsivePixelCorrection(bool value);
		bool getUnresponsivePixelCorrection() const;

		/**
		 * @brief 최대 투영 값을 설정한다. 값은 ushort 범위(0~65535)로 클램프된다.
		 * @param value 최대 투영 값.
		 */
		void setMaximumProjectionValue(int value);
		int getMaximumProjectionValue() const;

		bool loadState(const PipelineSerializedToolCommonState& state,
			const PipelineSerializationContext* context = nullptr) override;

	private:
		friend class cereal::access;
		template <typename Archive>
		void save(Archive& archive, const uint version) const
		{
			UNREFERENCED_PARAMETER(version);
			rgSerializeBaseObject(archive, "pipelineTool", rg::PipelineTool);
		}
		template <typename Archive>
		void load(Archive& archive, const uint version)
		{
			UNREFERENCED_PARAMETER(version);
			rgSerializeBaseObject(archive, "pipelineTool", rg::PipelineTool);
			normalizeMethodParameterSchema();
		}
		template <typename Archive>
		static void load_and_construct(Archive& archive,
			cereal::construct<ProjectionRingReductionTool>& construct, const uint version)
		{
			construct();
			construct->load(archive, version);
		}
		void normalizeMethodParameterSchema();

	protected:
		ProjectionRingReductionTool();
	};

	/// @ingroup RadEx
	class RIGELRADEX_API ProjectionRingReductionToolFactory : public PipelineToolFactory
	{
	public:
		using Self = ProjectionRingReductionToolFactory;
		using Pointer = ProjectionRingReductionToolFactoryPtr;

		rgNewMacro(Self);
		rgClassNameMacro(ProjectionRingReductionToolFactory);

		/// 요구 Feature 는 값이므로 cpp 의 rgToolRequiresFeaturesImpl 에 둔다.
		rgToolRequiresFeatures();

	public:
		~ProjectionRingReductionToolFactory() override;
		String getToolTypeId() const override;
		PipelineToolPtr create() const override;
		bool isVisibleInToolList() const override;

	protected:
		ProjectionRingReductionToolFactory();
	};

	/**
	 * @brief 투과율 투영 시퀀스의 잡음을 제거한다.
	 *
	 * 현재 알고리즘은 Non-Local Means 하나이며, 파라미터 의미는 2D NLM Tool 과 같다.
	 * 프리미티브가 별도 출력 버퍼를 요구하므로 in-place 실행을 선언하지 않는다.
	 * @ingroup RadEx
	 */
	class RIGELRADEX_API DenoisingTool : public PipelineTool
	{
	public:
		using Self = DenoisingTool;
		using Pointer = DenoisingToolPtr;

		rgNewMacro(Self);
		rgClassNameMacro(DenoisingTool);

	public:
		~DenoisingTool() override;

		PipelineRunResultPtr run(Win32Event& stopEvent) override;
		PipelineToolPtr copy() const override;

		void setAlgorithm(ProjectionDenoisingAlgorithm algorithm);
		ProjectionDenoisingAlgorithm getAlgorithm() const;

		void setNoise(float value);
		float getNoise() const;

		/**
		 * @brief NLM 필터 강도를 설정한다. 30/50/80/100% 중 가장 가까운 값으로 스냅한다.
		 * @param value 0~1 범위의 강도.
		 */
		void setFilterStrength(float value);
		float getFilterStrength() const;

		void setWindowSize(NLMWindowSize value);
		NLMWindowSize getWindowSize() const;

		rgPipelineToolDefaultSerialization(DenoisingTool);

	protected:
		DenoisingTool();
	};

	/// @ingroup RadEx
	class RIGELRADEX_API DenoisingToolFactory : public PipelineToolFactory
	{
	public:
		using Self = DenoisingToolFactory;
		using Pointer = DenoisingToolFactoryPtr;

		rgNewMacro(Self);
		rgClassNameMacro(DenoisingToolFactory);

		/// 라이선스 요구가 없다 — 이 Tool 의 실행 경로에 게이트가 없다.
		bool isAvailableUnderCurrentLicense() const override { return true; }

	public:
		~DenoisingToolFactory() override;
		String getToolTypeId() const override;
		PipelineToolPtr create() const override;
		bool isVisibleInToolList() const override;

	protected:
		DenoisingToolFactory();
	};

	/**
	 * @brief 투과율 시퀀스를 float 감쇠(attenuation) 시퀀스로 변환한다.
	 *
	 * -log 변환만 수행한다. 산란 보정은 ScatterCorrectionTool, 선형화는
	 * ProjectionLinearizationTool 이 담당한다. 픽셀 타입이 바뀌므로 in-place 실행을 선언하지 않는다.
	 * @ingroup RadEx
	 */
	class RIGELRADEX_API ProjectionToAttenuationTool : public PipelineTool
	{
	public:
		using Self = ProjectionToAttenuationTool;
		using Pointer = ProjectionToAttenuationToolPtr;

		rgNewMacro(Self);
		rgClassNameMacro(ProjectionToAttenuationTool);

	public:
		~ProjectionToAttenuationTool() override;

		PipelineRunResultPtr run(Win32Event& stopEvent) override;
		PipelineToolPtr copy() const override;

		rgPipelineToolDefaultSerialization(ProjectionToAttenuationTool);

	protected:
		ProjectionToAttenuationTool();
	};

	/// @ingroup RadEx
	class RIGELRADEX_API ProjectionToAttenuationToolFactory : public PipelineToolFactory
	{
	public:
		using Self = ProjectionToAttenuationToolFactory;
		using Pointer = ProjectionToAttenuationToolFactoryPtr;

		rgNewMacro(Self);
		rgClassNameMacro(ProjectionToAttenuationToolFactory);

		/// 라이선스 요구가 없다 — 이 Tool 의 실행 경로에 게이트가 없다.
		bool isAvailableUnderCurrentLicense() const override { return true; }

	public:
		~ProjectionToAttenuationToolFactory() override;
		String getToolTypeId() const override;
		PipelineToolPtr create() const override;
		bool isVisibleInToolList() const override;

	protected:
		ProjectionToAttenuationToolFactory();
	};

	/**
	 * @brief 감쇠(attenuation) 투영 시퀀스에 다항 선형화를 적용한다(single material BHC).
	 *
	 * 상수항은 0으로 고정하고 1~3차 계수만 사용한다. 계수가 항등(1, 0, 0)이면 선형화를 건너뛴다.
	 * 프레임을 provider 로 지연 materialize 하는 계약이라 in-place 실행은 선언하지 않는다.
	 * @ingroup RadEx
	 */
	class RIGELRADEX_API ProjectionLinearizationTool : public PipelineTool
	{
	public:
		using Self = ProjectionLinearizationTool;
		using Pointer = ProjectionLinearizationToolPtr;

		rgNewMacro(Self);
		rgClassNameMacro(ProjectionLinearizationTool);

	public:
		~ProjectionLinearizationTool() override;

		PipelineRunResultPtr run(Win32Event& stopEvent) override;
		PipelineToolPtr copy() const override;

		/**
		 * @brief 선형화 다항 계수를 설정한다. 상수항은 0으로 고정한다.
		 * @param c1 1차 계수.
		 * @param c2 2차 계수.
		 * @param c3 3차 계수.
		 */
		void setLinearizationCoefficients(float c1, float c2, float c3);
		float getLinearizationCoefficient1() const;
		float getLinearizationCoefficient2() const;
		float getLinearizationCoefficient3() const;

		rgPipelineToolDefaultSerialization(ProjectionLinearizationTool);

	protected:
		ProjectionLinearizationTool();
	};

	/// @ingroup RadEx
	class RIGELRADEX_API ProjectionLinearizationToolFactory : public PipelineToolFactory
	{
	public:
		using Self = ProjectionLinearizationToolFactory;
		using Pointer = ProjectionLinearizationToolFactoryPtr;

		rgNewMacro(Self);
		rgClassNameMacro(ProjectionLinearizationToolFactory);

		/// ScatterCorrection 과 같은 형태의 의도적 예외다 — 기본 계수(1,0,0)는 상류에서
		/// 항등으로 걸러지므로 최소 집합 원칙대로면 요구가 없다. 단일물질 BHC 가 RIL_CT
		/// 등급 기능이라 선언으로 드러낸다. 미가용이면 3단계에서 bypass 된다.
		/// 요구 Feature 는 값이므로 cpp 의 rgToolRequiresFeaturesImpl 에 둔다.
		rgToolRequiresFeatures();

	public:
		~ProjectionLinearizationToolFactory() override;
		String getToolTypeId() const override;
		PipelineToolPtr create() const override;
		bool isVisibleInToolList() const override;

	protected:
		ProjectionLinearizationToolFactory();
	};
}

rgRegisterSerializableClass(rg::RawToTransmittanceTool, rg::PipelineTool, 0);
rgRegisterSerializableClass(rg::PhotonStarvationCorrectionTool, rg::PipelineTool, 0);
rgRegisterSerializableClass(rg::ProjectionBadPixelCorrectionTool, rg::PipelineTool, 0);
rgRegisterSerializableClass(rg::ScatterCorrectionTool, rg::PipelineTool, 0);
rgRegisterSerializableClass(rg::ProjectionRingReductionTool, rg::PipelineTool, 0);
rgRegisterSerializableClass(rg::DenoisingTool, rg::PipelineTool, 0);
rgRegisterSerializableClass(rg::ProjectionToAttenuationTool, rg::PipelineTool, 0);
rgRegisterSerializableClass(rg::ProjectionLinearizationTool, rg::PipelineTool, 0);
