#pragma once
#include "RigelAnalysis/RgImageBlobDataObject.h"
#include "RigelAnalysis/RgImageGrabCut.h"
#include "RigelPipeline/RgPipelineImageDataObject.h"
#include "RigelPipeline/RgPipelineTool.h"
#include "RigelPipeline/RgPipelineToolFactory.h"

///-------------------------------------------------------------------------------------------------
/// @file	RigelAnalysis\RgImageGrabCutTool.h
/// @brief	GrabCut 2D 분할 Pipeline Tool 과 그 팩토리.
///
/// 코어 알고리즘은 @ref rg::ImageGrabCut 이며 이 파일은 파이프라인 노드 래퍼다.
/// 툴 타입 ID 는 @c "rigel.pipeline.image2dGrabCut", 카테고리는 @c Segmentation2D 다.
///
/// ### 터미널
/// | 이름 | 방향 | 필수 | 설명 |
/// |---|---|---|---|
/// | @c image | 입력 | 예 | 분할할 영상(스칼라 uchar/short/ushort/int/uint/float) |
/// | @c marker | 입력 | **아니오** | 하드 정제 스트로크. 없어도 정상 동작한다 |
/// | @c labelImage | 출력 | — | 라벨 영상(uchar) |
/// | @c blobs | 출력 | — | 라벨별 blob 집합 |
///
/// ### 파라미터
/// @c beta, @c lambda, @c energyTolerance (float) / @c histogramBins, @c maxIterations,
/// @c foregroundLabel, @c backgroundLabel (int).
/// 기본값은 @ref rg::ImageGrabCut::Param 과 일치시킨다 — 갈리면 API 경로와 Tool 경로의
/// 동작이 달라진다(@c lambda 기본값 0.05 가 대표적이다).
///
/// ### 박스는 파라미터가 아니다
/// 박스는 **Input Region 정책**(필수 고정 Box ROI 슬롯 @c "roi")으로 받는다. 그래야 UI 에서
/// 드래그로 그릴 수 있고 업스트림 region 연결·직렬화가 기존 QA Tool 들과 같은 방식으로
/// 동작한다. 좌표를 int 파라미터 4개로 노출하면 이 셋을 전부 잃고 나중에 바꿀 때
/// 직렬화 호환성도 깨진다.
///
/// @see rg::ImageGrabCut, docs/Rigel/manual/src/9_Segmentation/11_GrabCut.md

namespace rg
{
	rgPointerDeclaration(Image2DGrabCutTool);
	rgPointerDeclaration(Image2DGrabCutToolFactory);

	///-------------------------------------------------------------------------------------------------
	/// @ingroup AnalClass
	/// @brief	GrabCut(박스 초기화 + 반복 정제) 2D 분할 Tool.
	///
	/// 박스는 파라미터가 아니라 **Input Region 정책**(고정 Box ROI 슬롯)으로 받는다.
	/// ROI 가 지정되지 않으면 영상 중앙 50% 박스를 기본값으로 만든다.
	///
	/// marker 는 **선택**이다(Graph Cut Tool 과 다른 점). 박스만으로도 동작하고,
	/// 마커를 주면 하드 제약이 되며 **박스보다 우선한다**.
	///
	/// @par 예제
	/// @code
	/// auto tool = rg::Image2DGrabCutTool::New();
	/// tool->setInputTerminalData("image", imageData);
	/// tool->setAnalysisRegion(rgBox2f(20.0f, 20.0f, 100.0f, 100.0f));  // 박스만 주면 된다
	///
	/// rg::Win32Event stopEvent;
	/// auto result = tool->run(stopEvent);
	/// if (result->getStatus() == rg::PipelineRunStatus::Succeeded)
	///     auto label = tool->getLabelImage();
	/// @endcode
	///
	/// @see rg::ImageGrabCut
	class RIGELANALYSIS_API Image2DGrabCutTool : public PipelineTool
	{
	public:
		using Self = Image2DGrabCutTool;
		using Pointer = Image2DGrabCutToolPtr;

		rgNewMacro(Self);
		rgClassNameMacro(Image2DGrabCutTool);

	public:
		~Image2DGrabCutTool() override;

		///-------------------------------------------------------------------------------------------------
		/// @brief	GrabCut 분할을 수행한다.
		///
		/// 실패해도 예외를 던지지 않고 @c PipelineRunStatus::Failed 결과를 반환한다
		/// (코어가 던지는 @c std::invalid_argument 는 내부에서 메시지로 변환된다).
		///
		/// @param [in,out]	stopEvent	취소 이벤트. **반복 경계에서만** 반영된다 —
		/// 							단일 min-cut 은 중단할 수 없다.
		/// @return	실행 결과. 성공 시 @c labelImage / @c blobs 출력과 표시 항목을 포함한다.
		PipelineRunResultPtr run(Win32Event& stopEvent) override;

		/// @brief	파라미터와 ROI 를 복제한 새 Tool 을 만든다.
		/// @return	복제본. 실행 결과와 **주입 marker 는 전파되지 않는다**(runtime 데이터).
		PipelineToolPtr copy() const override;

		/// @brief	@p rhs 의 파라미터를 이 Tool 로 복사한다. 실행 결과는 초기화된다.
		/// @param	rhs	원본 Tool. @c nullptr 이거나 자기 자신이면 아무 일도 하지 않는다.
		void copyFrom(const PipelineTool* rhs) override;

		/// @brief n-link 가중치 강도 계수를 설정한다. 음수는 0 으로 clamp 된다. @see rg::ImageGrabCut
		void setBeta(float beta);
		/// @brief n-link 가중치 강도 계수. 기본 90.
		float getBeta() const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	데이터 항 가중치를 설정한다.
		///
		/// **양쪽으로 위험한 파라미터다.** 너무 크면 저대비·고노이즈·음영에서 손해고,
		/// 너무 작으면 박스 안이 전부 하드 배경으로 흡수되어 **빈 전경**이 된다.
		/// 코어가 @c lambda<=0 을 예외로 막으므로 여기서 **양수 하한으로 clamp** 한다.
		/// @param	lambda	데이터 항 가중치. 기본 0.05(측정 기반 재보정값).
		void setLambda(float lambda);
		/// @brief 데이터 항 가중치. 기본 0.05. 항상 양수다.
		float getLambda() const;

		/// @brief 밝기 히스토그램 bin 수를 설정한다(최소 1).
		void setHistogramBins(int bins);
		/// @brief 밝기 히스토그램 bin 수. 기본 64.
		int getHistogramBins() const;

		/// @brief 반복 상한을 설정한다(최소 1). 반복마다 min-cut 을 다시 푼다.
		void setMaxIterations(int iterations);
		/// @brief 반복 상한. 기본 5.
		int getMaxIterations() const;

		/// @brief 상대 에너지 개선 정지 임계를 설정한다. 0 이면 라벨 불변일 때만 정지한다.
		void setEnergyTolerance(float tolerance);
		/// @brief 상대 에너지 개선 정지 임계. 기본 1e-6.
		float getEnergyTolerance() const;

		/// @brief 전경 라벨 값을 설정한다(1~255). marker 해석 값이자 출력 라벨 값이다.
		void setForegroundLabel(int label);
		/// @brief 전경 라벨 값. 기본 1.
		int getForegroundLabel() const;

		/// @brief 배경 라벨 값을 설정한다(1~255). 전경 라벨과 달라야 한다.
		void setBackgroundLabel(int label);
		/// @brief 배경 라벨 값. 기본 2.
		int getBackgroundLabel() const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	분석 박스(ROI)를 지정한다.
		///
		/// 로컬 Input Region 으로 설정되므로 업스트림 region 연결이 있으면 그쪽이 우선한다.
		/// @param	region	영상 좌표계의 박스. 지정하지 않으면 실행 시 중앙 50% 박스가 생성된다.
		/// @see getAnalysisRegion
		void setAnalysisRegion(const RgBox2f& region);

		/// @brief	현재 유효한 분석 박스(ROI)를 반환한다.
		/// @param [out]	region	유효한 ROI 박스.
		/// @return	ROI 가 있으면 true, 없으면 false(이 경우 @p region 은 변경되지 않는다).
		bool getAnalysisRegion(RgBox2f& region) const;

		/**
		 * @brief 대화형(runtime)으로 생성한 marker 영상 데이터를 주입한다.
		 *
		 * marker 는 두 경로로 전달할 수 있고 우선순위는 다음과 같다:
		 * 1. marker 입력 터미널의 외부 데이터(연결 또는 setInputTerminalData) — 있으면 항상 우선.
		 * 2. 이 함수로 주입한 marker — 터미널 데이터가 없을 때만 사용.
		 *
		 * 주입 marker 는 runtime 데이터라 직렬화되지 않으며 copy() 로 복제된 Tool 에는
		 * 전파되지 않는다(Image2DGraphCutTool 과 동일 규약).
		 * @param data 주입할 marker 영상 데이터. nullptr 이면 제거와 같다.
		 */
		void setMarkerImageData(PipelineImage2DDataObjectPtr data);

		/// @brief 주입된 marker 영상 데이터를 반환한다. 없으면 nullptr.
		PipelineImage2DDataObjectPtr getMarkerImageData() const;

		/// @brief 주입된 marker 영상 데이터를 제거한다.
		void clearMarkerImageData();

		/// @brief 마지막 실행의 라벨 영상. 실행 전이거나 실패했으면 @c nullptr.
		RgImage2bPtr getLabelImage() const;
		/// @brief 마지막 실행의 blob 맵. 실행 전이거나 실패했으면 @c nullptr.
		BlobMap2Ptr getBlobMap() const;
		/// @brief	마지막 실행이 **출력한 라벨링**의 min-cut 에너지. 실행 전이면 0.
		/// 		반복 중 최소 에너지이며 마지막 반복의 값이 아닐 수 있다.
		double getLastEnergy() const;
		/// @brief 마지막 실행이 수행한 반복 수. 실행 전이면 0.
		int getLastIterationCount() const;
		/// @brief 실행 결과(라벨/blob/출력 터미널)를 비운다. 파라미터는 유지된다.
		void clearRuntimeResults();

		rgPipelineToolDefaultSerialization(Image2DGrabCutTool);

	protected:
		Image2DGrabCutTool();

	private:
		PipelineImage2DDataObjectPtr m_injectedMarkerData;
		RgImage2bPtr m_cachedMarker;
		RgImage2bPtr m_labelImage;
		RgImage2uPtr m_uintLabelImage;
		BlobMap2Ptr m_blobMap;
		double m_lastEnergy = 0.0;
		uint m_lastIterations = 0;
	};

	///-------------------------------------------------------------------------------------------------
	/// @ingroup AnalClass
	/// @brief	@ref rg::Image2DGrabCutTool 팩토리.
	///
	/// @c RgAnalysisToolRegistry 가 @c registerFactoryIfMissing 으로 등록한다.
	class RIGELANALYSIS_API Image2DGrabCutToolFactory : public PipelineToolFactory
	{
	public:
		using Self = Image2DGrabCutToolFactory;
		using Pointer = Image2DGrabCutToolFactoryPtr;

		rgNewMacro(Self);
		rgClassNameMacro(Image2DGrabCutToolFactory);

		/// 요구 Feature 는 값이므로 cpp 의 rgToolRequiresFeaturesImpl 에 둔다.
		rgToolRequiresFeatures();

	public:
		~Image2DGrabCutToolFactory() override;

		/// @brief	툴 타입 ID. @return @c "rigel.pipeline.image2dGrabCut"
		String getToolTypeId() const override;
		/// @brief	새 @ref rg::Image2DGrabCutTool 인스턴스를 만든다. @return 생성된 Tool.
		PipelineToolPtr create() const override;

	protected:
		Image2DGrabCutToolFactory();
	};
}

rgRegisterSerializableClass(rg::Image2DGrabCutTool, rg::PipelineTool, 0);
