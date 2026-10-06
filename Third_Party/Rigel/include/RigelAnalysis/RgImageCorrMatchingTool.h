#pragma once
#include "RigelAnalysis/RgCorrMatching.h"
#include "RigelCore/RgImageBase.h"
#include "RigelPipeline/RgPipelineAnalysisToolBase.h"
#include "RigelPipeline/RgPipelineToolFactory.h"
#include <memory>
#include <mutex>
#include <vector>

// =====================================================================================
// Image2DCorrMatchingTool
//
// CorrMatching(상관 기반 회전 대응 템플릿 매칭) 엔진의 2D 파이프라인 Tool 이다.
// ROI 에서 잘라낸 패턴을 학습(train)한 뒤 입력 영상에서 인스턴스를 찾고,
// 검출 영역을 템플릿 방향으로 정렬해 잘라낸 패치 묶음("crops")을 선택 출력으로 낸다.
//
// 픽셀 타입 규약: 입력과 패턴은 내부에서 float 로 캐스팅해 CorrMatchingParam<float>
// 하나로 처리한다(엔진 인스턴스화 축소). 패턴 asset 은 원본 타입 그대로 저장하므로
// 16-bit 패턴의 비트depth 는 보존되고, float 캐스팅은 train/run 시점에만 일어난다.
// crops 도 입력의 원본 픽셀 타입을 유지한다.
// =====================================================================================

namespace rg
{
	rgPointerDeclaration(Image2DCorrMatchingTool);
	rgPointerDeclaration(Image2DCorrMatchingToolFactory);
	rgPointerDeclaration(PipelineGraphicDataObject);
	class Image2DCorrMatchingToolModel;

	class RIGELANALYSIS_API Image2DCorrMatchingTool : public Image2DAnalysisToolBase
	{
	public:
		using Self = Image2DCorrMatchingTool;
		using Pointer = Image2DCorrMatchingToolPtr;

		rgNewMacro(Self);
		rgClassNameMacro(Image2DCorrMatchingTool);

	public:
		~Image2DCorrMatchingTool() override;

		PipelineRunResultPtr run(Win32Event& stopEvent) override;
		bool estimateOutputShape() override;
		PipelineToolPtr copy() const override;
		void copyFrom(const PipelineTool* rhs) override;
		bool saveState(PipelineSerializedToolCommonState& state,
			const PipelineSerializationContext* context = nullptr) const override;
		bool loadState(const PipelineSerializedToolCommonState& state,
			const PipelineSerializationContext* context = nullptr) override;
		bool saveExternalAssets(const PipelineSerializationContext& context,
			String* errorMessage = nullptr) const override;
		bool loadExternalAssets(const PipelineSerializationContext& context,
			String* errorMessage = nullptr) override;

		void setAngleRange(float minDeg, float maxDeg);
		void getAngleRange(float& minDeg, float& maxDeg) const;

		// 채점(지지) 영역. Rect 는 회전과 함께 쓸 수 없으므로 선택 즉시 각도 범위를 (0, 0) 으로
		// 고정하고 각도 파라미터를 숨긴다. Rect 에서 패턴 마스크를 주면 내접원과 AND 되지 않고
		// 그 마스크 자체가 채점 영역이 된다.
		void setSupportRegion(CorrSupportRegion region);
		CorrSupportRegion getSupportRegion() const;
		void updateSupportRegionParameterVisibility();

		void setMinScore(float score);
		float getMinScore() const;
		void setMaxMatches(int maxMatches);
		int getMaxMatches() const;
		void setMinDistanceRatio(float ratio);
		float getMinDistanceRatio() const;
		void setNumLevels(int levels);
		int getNumLevels() const;

		bool applyPatternFromImage(BufferedImage2Ptr image, const RgBox2f& roiBox, String* errorMessage = nullptr);
		bool setPatternMask(RgMaskImage2Ptr mask, String* errorMessage = nullptr);
		void clearPattern();
		bool trainPattern(String* errorMessage = nullptr);

		bool hasPattern() const;
		bool hasRequiredPattern() const override { return hasPattern(); }
		bool hasTrainedModel();
		bool isPatternDirty();
		BufferedImage2Ptr getPatternBufferedImage() const;
		RgImage2bPtr getPatternImage() const;
		RgMaskImage2Ptr getPatternMask() const;
		GeometricMatchingResultListPtr getLastMatchingResult();
		PipelineGraphicDataObjectPtr getLastResultGraphics();

		// train 이 실제로 사용한 해상도 계층 수(학습 전이면 0).
		int getLevelsUsed();

		///-------------------------------------------------------------------------------------------------
		/// @brief	Returns the image information of one matched region of the last run.
		///
		/// 		The returned information describes the matched instance on the input image in physical
		/// 		coordinates: Size equals the trained pattern size, Origin is where the pattern pixel
		/// 		(0, 0) sits and the Direction columns are the pattern axes. It is the same information
		/// 		used to produce the "crops" output, so an external caller can re-crop, measure or draw
		/// 		the region without repeating the matching.
		///
		/// 		The returned object is the instance held by the internal cache and must not be
		/// 		modified; copy it first when a modified region is needed.
		///
		/// @param	resultIndex	Zero based index of the matching result.
		///
		/// @return	Image information of the matched region, or nullptr when the index is out of range or
		/// 		no valid run result is available.

		ImageInfo<2>::Pointer getLastResultRegionInfo(size_t resultIndex);

		struct MatchingSettings
		{
			float MinAngle = -180.0f;
			float MaxAngle = 180.0f;
			CorrSupportRegion SupportRegion = CorrSupportRegion::Circle;
			float MinScore = 0.7f;
			int MaxMatches = 1;
			float MinDistanceRatio = 0.4f;
			int NumLevels = 0;
		};

	protected:
		Image2DCorrMatchingTool();

	private:
		MatchingSettings currentSettings() const;
		bool settingsMatchTrainedModel(const MatchingSettings& settings) const;
		bool synchronizeParameterDirtyState();
		bool synchronizeParameterDirtyState(const MatchingSettings& settings);
		void clearSessionStateLocked();
		void clearModelStateLocked(bool dirty);
		void clearCachedRunState();

	private:
		mutable std::mutex m_stateMutex;
		mutable std::mutex m_runMutex;
		BufferedImage2Ptr m_patternImage;
		RgMaskImage2Ptr m_patternMask;
		std::shared_ptr<Image2DCorrMatchingToolModel> m_model;
		MatchingSettings m_trainedSettings;
		bool m_modelDirty;
		GeometricMatchingResultListPtr m_lastResult;
		PipelineGraphicDataObjectPtr m_lastResultGraphics;
		std::vector<ImageInfo<2>::Pointer> m_lastRegionInfos;
		bool m_serializedPatternImageAvailable;
		bool m_serializedPatternMaskAvailable;

	private:
		friend class cereal::access;
		template <typename Archive>
		void save(Archive& archive, const uint version) const
		{
			UNREFERENCED_PARAMETER(version);
			bool hasPatternImage = false;
			bool hasPatternMask = false;
			{
				std::lock_guard<std::mutex> stateLock(m_stateMutex);
				hasPatternImage = nullptr != m_patternImage;
				hasPatternMask = nullptr != m_patternMask && nullptr != m_patternMask->getImage();
			}

			rgSerializeBaseObject(archive, "pipelineTool", rg::PipelineTool);
			archive(
				rgMakeNvp2("hasPatternImage", hasPatternImage),
				rgMakeNvp2("hasPatternMask", hasPatternMask));
		}

		template <typename Archive>
		void load(Archive& archive, const uint version)
		{
			bool hasPatternImage = false;
			bool hasPatternMask = false;
			rgSerializeBaseObject(archive, "pipelineTool", rg::PipelineTool);
			if (version >= 1)
			{
				archive(
					rgMakeNvp2("hasPatternImage", hasPatternImage),
					rgMakeNvp2("hasPatternMask", hasPatternMask));
			}

			updateSupportRegionParameterVisibility();
			{
				std::lock_guard<std::mutex> stateLock(m_stateMutex);
				clearSessionStateLocked();
				m_serializedPatternImageAvailable = hasPatternImage;
				m_serializedPatternMaskAvailable = hasPatternMask;
				m_trainedSettings = currentSettings();
			}
		}

		template <typename Archive>
		static void load_and_construct(Archive& archive, cereal::construct<Image2DCorrMatchingTool>& construct, const uint version)
		{
			construct();
			construct->load(archive, version);
		}
	};

	class RIGELANALYSIS_API Image2DCorrMatchingToolFactory : public PipelineToolFactory
	{
	public:
		using Self = Image2DCorrMatchingToolFactory;
		using Pointer = Image2DCorrMatchingToolFactoryPtr;

		rgNewMacro(Self);
		rgClassNameMacro(Image2DCorrMatchingToolFactory);

		/// 요구 Feature 는 값이므로 cpp 의 rgToolRequiresFeaturesImpl 에 둔다.
		rgToolRequiresFeatures();

	public:
		~Image2DCorrMatchingToolFactory() override;

		String getToolTypeId() const override;
		PipelineToolPtr create() const override;

	protected:
		Image2DCorrMatchingToolFactory();
	};
}

rgRegisterSerializableClass(rg::Image2DCorrMatchingTool, rg::PipelineTool, 1);
