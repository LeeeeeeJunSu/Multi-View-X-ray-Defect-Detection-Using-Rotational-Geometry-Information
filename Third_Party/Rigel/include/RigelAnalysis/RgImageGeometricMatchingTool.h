#pragma once
#include "RigelAnalysis/RgGeometricMatching.h"
#include "RigelAnalysis/RgGeometricShapeMatching.h"
#include "RigelCore/RgImageBase.h"
#include "RigelPipeline/RgPipelineAnalysisToolBase.h"
#include "RigelPipeline/RgPipelineToolFactory.h"
#include <memory>
#include <mutex>
#include <vector>

namespace rg
{
	rgPointerDeclaration(Image2DGeometricMatchingTool);
	rgPointerDeclaration(Image2DGeometricMatchingToolFactory);
	rgPointerDeclaration(PipelineGraphicDataObject);
	class Image2DGeometricMatchingToolModel;

	enum class Image2DGeometricMatchingAlgorithm
	{
		GeometricMatching = 0,
		GeometricShapeMatching = 1
	};

	enum class Image2DGeometricMatchingResultGraphicMode
	{
		DetectedPrimitives = 0,
		AllPrimitives = 1
	};

	enum class Image2DGeometricMatchingResultEdgeMode
	{
		SingleResult = 0,
		AllResults = 1
	};

	class RIGELANALYSIS_API Image2DGeometricMatchingTool : public Image2DAnalysisToolBase
	{
	public:
		using Self = Image2DGeometricMatchingTool;
		using Pointer = Image2DGeometricMatchingToolPtr;

		rgNewMacro(Self);
		rgClassNameMacro(Image2DGeometricMatchingTool);

	public:
		~Image2DGeometricMatchingTool() override;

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

		void setAlgorithm(Image2DGeometricMatchingAlgorithm algorithm);
		Image2DGeometricMatchingAlgorithm getAlgorithm() const;
		void updateAlgorithmParameterVisibility();
		void setEdgeStrength(float strength);
		float getEdgeStrength() const;
		void setAngleRange(float minDeg, float maxDeg);
		void getAngleRange(float& minDeg, float& maxDeg) const;
		void setScaleRange(float minScale, float maxScale);
		void getScaleRange(float& minScale, float& maxScale) const;
		void setMinScore(float score);
		float getMinScore() const;
		// 내부 균질(empty) 영역 페널티 λ(0=끔). 윤곽만 흉내 내는 오검출(인접 부품 조합)을
		// 감산 기각한다. 상세는 RgGeometricMatching.h 의 setEmptyRegionPenalty 참조.
		void setEmptyRegionPenalty(float lambda);
		float getEmptyRegionPenalty() const;
		void setMaxMatches(int maxMatches);
		int getMaxMatches() const;
		void setMinDistanceRatio(float ratio);
		float getMinDistanceRatio() const;
		void setPolarity(GeometricPolarity polarity);
		GeometricPolarity getPolarity() const;
		void setRefine(bool enable);
		bool getRefine() const;
		void setMinContourLength(int lengthPx);
		int getMinContourLength() const;
		void setContourTolerance(float tolerancePx);
		float getContourTolerance() const;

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
		RgImage2bPtr getTrainEdgeImage();
		std::vector<GeometricPrimitive> getTrainPrimitives();
		GeometricMatchingResultListPtr getLastMatchingResult();
		RgImage2bPtr getLastResultEdgeImage();
		RgImage2bPtr getLastResultEdgeImage(Image2DGeometricMatchingResultEdgeMode mode, size_t resultIndex);
		PipelineGraphicDataObjectPtr getLastResultGraphics();
		PipelineGraphicDataObjectPtr getLastResultGraphics(Image2DGeometricMatchingResultGraphicMode mode);
		PipelineGraphicDataObjectPtr getLastResultGraphics(Image2DGeometricMatchingResultGraphicMode mode, bool includeResultRoi);
		std::vector<GeometricPrimitive> getLastResultPrimitives(size_t resultIndex);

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
			Image2DGeometricMatchingAlgorithm Algorithm = Image2DGeometricMatchingAlgorithm::GeometricMatching;
			float EdgeStrength = 0.3f;
			float MinAngle = -40.0f;
			float MaxAngle = 40.0f;
			float MinScale = 0.9f;
			float MaxScale = 1.1f;
			float MinScore = 0.35f;
			float EmptyRegionPenalty = 0.0f;
			int MaxMatches = 10;
			float MinDistanceRatio = 0.4f;
			bool Refine = true;
			int MinContourLength = 20;
			float ContourTolerance = 2.0f;
			GeometricPolarity Polarity = GeometricPolarity::UsePolarity;
		};

	protected:
		Image2DGeometricMatchingTool();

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
		std::shared_ptr<Image2DGeometricMatchingToolModel> m_model;
		Image2DGeometricMatchingAlgorithm m_modelAlgorithm;
		MatchingSettings m_trainedSettings;
		bool m_modelDirty;
		RgImage2bPtr m_trainEdgeImage;
		std::vector<GeometricPrimitive> m_trainPrimitives;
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

			updateAlgorithmParameterVisibility();
			{
				std::lock_guard<std::mutex> stateLock(m_stateMutex);
				clearSessionStateLocked();
				m_serializedPatternImageAvailable = hasPatternImage;
				m_serializedPatternMaskAvailable = hasPatternMask;
				m_trainedSettings = currentSettings();
			}
		}

		template <typename Archive>
		static void load_and_construct(Archive& archive, cereal::construct<Image2DGeometricMatchingTool>& construct, const uint version)
		{
			construct();
			construct->load(archive, version);
		}
	};

	class RIGELANALYSIS_API Image2DGeometricMatchingToolFactory : public PipelineToolFactory
	{
	public:
		using Self = Image2DGeometricMatchingToolFactory;
		using Pointer = Image2DGeometricMatchingToolFactoryPtr;

		rgNewMacro(Self);
		rgClassNameMacro(Image2DGeometricMatchingToolFactory);

		/// 요구 Feature 는 값이므로 cpp 의 rgToolRequiresFeaturesImpl 에 둔다.
		rgToolRequiresFeatures();

	public:
		~Image2DGeometricMatchingToolFactory() override;

		String getToolTypeId() const override;
		PipelineToolPtr create() const override;

	protected:
		Image2DGeometricMatchingToolFactory();
	};
}

rgRegisterSerializableClass(rg::Image2DGeometricMatchingTool, rg::PipelineTool, 1);
