#pragma once
#include "RigelAnalysis/RgAnalysisDef.h"
#include "RigelPipeline/RgPipelineDataObject.h"
#include "RigelPipeline/RgPipelineTool.h"
#include "RigelPipeline/RgReportContent.h"

namespace rg
{
	rgPointerDeclaration(AnalysisResultDataObject);
	rgPointerDeclaration(GCnrAnalysisResult);
	rgPointerDeclaration(MtfAnalysisResult);
	rgPointerDeclaration(NpsAnalysisResult);
	rgPointerDeclaration(SnrAnalysisResult);

	///-------------------------------------------------------------------------------------------------
	/// @brief	분석 결과 타입별 보고서 내용 생성 규칙이다.
	///
	///			기본 template 은 nullptr 을 돌려준다. 보고서 내용을 제공하지 않는 결과 타입은
	///			조용히 건너뛰며, 지원하는 타입만 특수화를 추가한다.
	template <typename ResultT>
	struct ReportContentTraits
	{
		/**
		 * @brief 분석 결과를 보고서 노드로 옮긴다.
		 * @param result 보고서로 옮길 분석 결과.
		 * @return 보고서 노드. 지원하지 않는 타입이면 nullptr 이다.
		 */
		static ReportNodePtr build(const ResultT& result)
		{
			UNREFERENCED_PARAMETER(result);
			return nullptr;
		}
	};

	///-------------------------------------------------------------------------------------------------
	/// @brief	SNR 분석 결과의 보고서 내용 생성 규칙이다.
	template <>
	struct RIGELANALYSIS_API ReportContentTraits<SnrAnalysisResult>
	{
		/**
		 * @brief SNR 분석 결과를 보고서 노드로 옮긴다.
		 * @param result 보고서로 옮길 SNR 분석 결과.
		 * @return 측정값을 담은 보고서 섹션.
		 */
		static ReportNodePtr build(const SnrAnalysisResult& result);
	};

	///-------------------------------------------------------------------------------------------------
	/// @brief CNR/gCNR 분석 결과의 보고서 내용 생성 규칙이다.
	template <>
	struct RIGELANALYSIS_API ReportContentTraits<GCnrAnalysisResult>
	{
		/**
		 * @brief CNR/gCNR 분석 결과를 보고서 노드로 옮긴다.
		 * @param result 보고서로 옮길 CNR/gCNR 분석 결과.
		 * @return 측정값을 담은 보고서 섹션.
		 */
		static ReportNodePtr build(const GCnrAnalysisResult& result);
	};

	///-------------------------------------------------------------------------------------------------
	/// @brief MTF 분석 결과의 보고서 내용 생성 규칙이다.
	template <>
	struct RIGELANALYSIS_API ReportContentTraits<MtfAnalysisResult>
	{
		/**
		 * @brief MTF 분석 결과를 보고서 노드로 옮긴다.
		 * @param result 보고서로 옮길 MTF 분석 결과.
		 * @return 핵심 측정값을 담은 보고서 섹션.
		 */
		static ReportNodePtr build(const MtfAnalysisResult& result);
	};

	///-------------------------------------------------------------------------------------------------
	/// @brief NPS 분석 결과의 보고서 내용 생성 규칙이다.
	template <>
	struct RIGELANALYSIS_API ReportContentTraits<NpsAnalysisResult>
	{
		/**
		 * @brief NPS 분석 결과를 보고서 노드로 옮긴다.
		 * @param result 보고서로 옮길 NPS 분석 결과.
		 * @return fitting 측정값을 담은 보고서 섹션.
		 */
		static ReportNodePtr build(const NpsAnalysisResult& result);
	};

	///-------------------------------------------------------------------------------------------------
	/// @brief	QA 분석 Tool 출력 DataObject 공통 베이스.
	///
	///			typed 분석 결과를 감싸 파이프라인 데이터 흐름으로 내보내는 제네릭 접근점이다.
	///			출력 전용이라 직렬화하지 않는다. Job 저장 대상은 Tool 파라미터다.
	class RIGELANALYSIS_API AnalysisResultDataObject : public PipelineDataObject
	{
	public:
		using Self = AnalysisResultDataObject;
		using Pointer = AnalysisResultDataObjectPtr;
		rgClassNameMacro(AnalysisResultDataObject);

		/// @brief 터미널 연결 호환성 판단에 쓰는 데이터 타입 문자열.
		static const String& DataType();

		/// @brief 분석 결과 출력 터미널의 공통 ID.
		static const String& TerminalId();

		~AnalysisResultDataObject() override;

		/// @brief 감싼 분석 결과를 타입 소거 형태로 반환한다. 없으면 null.
		virtual ObjectPtr getResultObject() const = 0;

		/// @brief 감싼 결과의 클래스 이름을 반환한다. 없으면 빈 문자열.
		String getResultClassName() const;

	protected:
		AnalysisResultDataObject();
	};

	///-------------------------------------------------------------------------------------------------
	/// @brief	분석 결과 타입별 출력 래퍼. 결과 객체는 수정 없이 감싼다.
	template <typename ResultT>
	class TypedAnalysisResultDataObject : public AnalysisResultDataObject, public ReportContentProvider
	{
	public:
		using Self = TypedAnalysisResultDataObject<ResultT>;
		using Pointer = std::shared_ptr<Self>;
		rgNewMacro(Self);

		~TypedAnalysisResultDataObject() override {}

		/**
		 * @brief 분석 결과를 감싼 출력 DataObject 를 만든다.
		 * @param result 감쌀 분석 결과.
		 * @param displayName UI 에 표시할 이름.
		 * @return 생성된 출력 DataObject.
		 */
		static Pointer Create(std::shared_ptr<ResultT> result, const String& displayName)
		{
			auto data = New();
			data->setDescriptor(PipelineDataObjectDescriptor(AnalysisResultDataObject::TerminalId(),
				displayName, AnalysisResultDataObject::DataType(), PipelineDataObjectRole::Measurement));
			data->setResult(std::move(result));
			return data;
		}

		/**
		 * @brief Tool 의 분석 결과 출력 터미널에서 typed 결과를 꺼낸다.
		 * @param tool 결과를 조회할 Tool.
		 * @return 분석 결과. 아직 실행하지 않았거나 실패했으면 null 이다.
		 */
		static std::shared_ptr<ResultT> From(const PipelineTool& tool)
		{
			auto data = std::dynamic_pointer_cast<Self>(
				tool.getOutputTerminalData(AnalysisResultDataObject::TerminalId()));
			return data ? data->getResult() : nullptr;
		}

		void setResult(std::shared_ptr<ResultT> result)
		{
			m_result = std::move(result);
			modified();
		}

		std::shared_ptr<ResultT> getResult() const { return m_result; }

		ObjectPtr getResultObject() const override { return m_result; }

		/**
		 * @brief 감싼 결과를 타입별 traits 로 보고서 노드로 옮긴다.
		 * @return 보고서 노드. 결과가 없거나 지원하지 않는 타입이면 nullptr 이다.
		 */
		ReportNodePtr buildReportNodes() const override
		{
			auto result = getResult();
			if (nullptr == result)
				return nullptr;

			return ReportContentTraits<ResultT>::build(*result);
		}

	protected:
		TypedAnalysisResultDataObject() {}

	private:
		std::shared_ptr<ResultT> m_result;
	};
}
