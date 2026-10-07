#pragma once
#include "RgPipelineDataObject.h"
#include <cstdint>
#include <vector>

namespace rg
{
	rgPointerDeclaration(PipelineChartDataObject);
	rgPointerDeclaration(PipelineFeatureMatrixDataObject);
	rgPointerDeclaration(ToolDisplayPayload);

	rgPointerDeclaration(ReportNode);
	rgPointerDeclaration(ReportSection);
	rgPointerDeclaration(ReportValue);
	rgPointerDeclaration(ReportTable);
	rgPointerDeclaration(ReportMatrix);
	rgPointerDeclaration(ReportImage);
	rgPointerDeclaration(ReportChart);

	/**
	 * @brief 보고서 내용 트리 노드의 구체 종류이다.
	 * @ingroup Pipeline
	 */
	enum class ReportNodeKind
	{
		Section, ///< 하위 노드를 담는 컨테이너이다.
		Value, ///< 이름 있는 단일 값이다.
		Table, ///< 문자열 셀 표이다.
		Matrix, ///< feature matrix 참조이다.
		Image, ///< 표시 payload 참조 영상이다.
		Chart ///< 차트 데이터 참조이다.
	};

	/**
	 * @brief 섹션이 담는 내용의 역할이다.
	 * @details 레이아웃과 Writer 가 섹션을 종류별로 다루기 위한 분류이며, 트리 구조와는 무관하다.
	 * @ingroup Pipeline
	 */
	enum class ReportSectionRole
	{
		Generic, ///< 특별한 역할이 없는 섹션이다.
		Settings, ///< 실행 설정(파라미터, ROI)을 담는다.
		Measurements, ///< 측정값을 담는다.
		Images ///< 영상과 차트를 담는다.
	};

	/**
	 * @brief ReportValue 가 보관하는 값의 종류이다.
	 * @details RigelPipeline 은 C++14 로 빌드되므로 variant 대신 종류 tag 와 멤버를 함께 둔다.
	 * @ingroup Pipeline
	 */
	enum class ReportValueKind
	{
		Bool, ///< 참/거짓 값이다.
		Int, ///< 64비트 정수 값이다.
		Real, ///< 배정밀도 실수 값이다.
		Text ///< 문자열 값이다.
	};

	/**
	 * @brief 보고서 내용 트리의 추상 노드이다.
	 *
	 * ReportNode 는 Tool 인스턴스와 무관하게 PipelineRunResult 만으로 구성할 수 있는 보고서 내용을
	 * 표현한다. 컨테이너는 ReportSection 하나뿐이고 나머지는 모두 leaf 이다. 내용 트리는 직렬화
	 * 대상이 아니다.
	 * @ingroup Pipeline
	 */
	class RIGELPIPELINE_API ReportNode : public Object
	{
	public:
		using Self = ReportNode;
		using Pointer = ReportNodePtr;

		rgClassNameMacro(ReportNode);

	public:
		/**
		 * @brief 보고서 노드를 소멸한다.
		 */
		~ReportNode() override;

		/**
		 * @brief 노드의 구체 종류를 반환한다.
		 * @return 노드 종류.
		 */
		virtual ReportNodeKind getNodeKind() const = 0;

		/**
		 * @brief 노드 식별자를 반환한다.
		 * @return 노드 식별자.
		 */
		const String& getId() const;

		/**
		 * @brief 노드 식별자를 설정한다.
		 * @param id 새 노드 식별자.
		 */
		void setId(const String& id);

		/**
		 * @brief 노드 제목을 반환한다.
		 * @return 노드 제목.
		 */
		const String& getTitle() const;

		/**
		 * @brief 노드 제목을 설정한다.
		 * @param title 새 노드 제목.
		 */
		void setTitle(const String& title);

	protected:
		ReportNode();

	private:
		String m_id;
		String m_title;
	};

	/**
	 * @brief 하위 보고서 노드를 담는 유일한 컨테이너 노드이다.
	 * @ingroup Pipeline
	 */
	class RIGELPIPELINE_API ReportSection : public ReportNode
	{
	public:
		using Self = ReportSection;
		using Pointer = ReportSectionPtr;

		rgNewMacro(Self);
		rgClassNameMacro(ReportSection);

	public:
		/**
		 * @brief 보고서 섹션을 소멸한다.
		 */
		~ReportSection() override;

		/**
		 * @brief 노드 종류를 반환한다.
		 * @return ReportNodeKind::Section.
		 */
		ReportNodeKind getNodeKind() const override;

		/**
		 * @brief 섹션 역할을 반환한다.
		 * @return 섹션 역할.
		 */
		ReportSectionRole getRole() const;

		/**
		 * @brief 섹션 역할을 설정한다.
		 * @param role 새 섹션 역할.
		 */
		void setRole(ReportSectionRole role);

		/**
		 * @brief 하위 노드를 추가한다.
		 * @details nullptr 는 조용히 무시한다.
		 * @param child 추가할 하위 노드.
		 * @return 실제로 추가되었으면 true 이다.
		 */
		bool addChild(ReportNodePtr child);

		/**
		 * @brief 하위 노드 개수를 반환한다.
		 * @return 하위 노드 개수.
		 */
		size_t numberOfChildren() const;

		/**
		 * @brief 인덱스로 하위 노드를 반환한다.
		 * @param index 하위 노드 인덱스.
		 * @return 하위 노드. 범위를 벗어나면 nullptr 이다.
		 */
		ReportNodePtr getChild(size_t index) const;

		/**
		 * @brief 하위 노드 목록을 반환한다.
		 * @return 하위 노드 목록.
		 */
		const std::vector<ReportNodePtr>& getChildren() const;

		/**
		 * @brief 모든 하위 노드를 제거한다.
		 */
		void clearChildren();

	protected:
		ReportSection();

	private:
		ReportSectionRole m_role;
		std::vector<ReportNodePtr> m_children;
	};

	/**
	 * @brief 이름, 종류별 값, 단위, 표시 자릿수를 가진 단일 값 노드이다.
	 * @details 값 이름은 ReportNode 의 Title 을 사용한다.
	 * @ingroup Pipeline
	 */
	class RIGELPIPELINE_API ReportValue : public ReportNode
	{
	public:
		using Self = ReportValue;
		using Pointer = ReportValuePtr;

		rgNewMacro(Self);
		rgClassNameMacro(ReportValue);

	public:
		/**
		 * @brief 참/거짓 값 노드를 만든다.
		 * @param name 값 이름.
		 * @param value 값.
		 * @return 생성된 값 노드.
		 */
		static ReportValuePtr MakeBool(const String& name, bool value);

		/**
		 * @brief 정수 값 노드를 만든다.
		 * @param name 값 이름.
		 * @param value 값.
		 * @param unit 단위 문자열.
		 * @return 생성된 값 노드.
		 */
		static ReportValuePtr MakeInt(const String& name, int64_t value, const String& unit = String());

		/**
		 * @brief 실수 값 노드를 만든다.
		 * @param name 값 이름.
		 * @param value 값.
		 * @param unit 단위 문자열.
		 * @param precision 소수점 이하 표시 자릿수.
		 * @return 생성된 값 노드.
		 */
		static ReportValuePtr MakeReal(const String& name, double value, const String& unit = String(),
			int precision = 3);

		/**
		 * @brief 문자열 값 노드를 만든다.
		 * @param name 값 이름.
		 * @param value 값.
		 * @return 생성된 값 노드.
		 */
		static ReportValuePtr MakeText(const String& name, const String& value);

		/**
		 * @brief 값 노드를 소멸한다.
		 */
		~ReportValue() override;

		/**
		 * @brief 노드 종류를 반환한다.
		 * @return ReportNodeKind::Value.
		 */
		ReportNodeKind getNodeKind() const override;

		/**
		 * @brief 값의 종류를 반환한다.
		 * @return 값 종류.
		 */
		ReportValueKind getValueKind() const;

		/**
		 * @brief 참/거짓 값을 반환한다.
		 * @return Bool 종류이면 저장된 값, 아니면 false 이다.
		 */
		bool getBoolValue() const;

		/**
		 * @brief 정수 값을 반환한다.
		 * @return Int 종류이면 저장된 값, 아니면 0 이다.
		 */
		int64_t getIntValue() const;

		/**
		 * @brief 실수 값을 반환한다.
		 * @return Real 종류이면 저장된 값, 아니면 0 이다.
		 */
		double getRealValue() const;

		/**
		 * @brief 문자열 값을 반환한다.
		 * @return Text 종류이면 저장된 값, 아니면 빈 문자열이다.
		 */
		const String& getTextValue() const;

		/**
		 * @brief 단위 문자열을 반환한다.
		 * @return 단위 문자열.
		 */
		const String& getUnit() const;

		/**
		 * @brief 단위 문자열을 설정한다.
		 * @param unit 새 단위 문자열.
		 */
		void setUnit(const String& unit);

		/**
		 * @brief 실수 표시 자릿수를 반환한다.
		 * @return 소수점 이하 자릿수.
		 */
		int getPrecision() const;

		/**
		 * @brief 실수 표시 자릿수를 설정한다.
		 * @param precision 새 소수점 이하 자릿수.
		 */
		void setPrecision(int precision);

		/**
		 * @brief 값을 표시 문자열로 변환한다. 단위는 포함하지 않는다.
		 * @return 표시 문자열.
		 */
		String formatValue() const;

	protected:
		ReportValue();

	private:
		ReportValueKind m_kind;
		bool m_boolValue;
		int64_t m_intValue;
		double m_realValue;
		String m_textValue;
		String m_unit;
		int m_precision;
	};

	/**
	 * @brief 문자열 셀로 구성된 표 노드이다.
	 * @ingroup Pipeline
	 */
	class RIGELPIPELINE_API ReportTable : public ReportNode
	{
	public:
		using Self = ReportTable;
		using Pointer = ReportTablePtr;

		rgNewMacro(Self);
		rgClassNameMacro(ReportTable);

	public:
		/**
		 * @brief 표 노드를 소멸한다.
		 */
		~ReportTable() override;

		/**
		 * @brief 노드 종류를 반환한다.
		 * @return ReportNodeKind::Table.
		 */
		ReportNodeKind getNodeKind() const override;

		/**
		 * @brief 열 제목 목록을 반환한다.
		 * @return 열 제목 목록.
		 */
		const std::vector<String>& getColumns() const;

		/**
		 * @brief 열 제목 목록을 설정한다.
		 * @param columns 새 열 제목 목록.
		 */
		void setColumns(const std::vector<String>& columns);

		/**
		 * @brief 행을 추가한다.
		 * @param row 문자열 셀 목록.
		 */
		void addRow(const std::vector<String>& row);

		/**
		 * @brief 행 목록을 반환한다.
		 * @return 행 목록.
		 */
		const std::vector<std::vector<String>>& getRows() const;

		/**
		 * @brief 행 개수를 반환한다.
		 * @return 행 개수.
		 */
		size_t numberOfRows() const;

	protected:
		ReportTable();

	private:
		std::vector<String> m_columns;
		std::vector<std::vector<String>> m_rows;
	};

	/**
	 * @brief feature matrix 데이터를 참조하는 노드이다.
	 * @ingroup Pipeline
	 */
	class RIGELPIPELINE_API ReportMatrix : public ReportNode
	{
	public:
		using Self = ReportMatrix;
		using Pointer = ReportMatrixPtr;

		rgNewMacro(Self);
		rgClassNameMacro(ReportMatrix);

	public:
		/**
		 * @brief matrix 노드를 소멸한다.
		 */
		~ReportMatrix() override;

		/**
		 * @brief 노드 종류를 반환한다.
		 * @return ReportNodeKind::Matrix.
		 */
		ReportNodeKind getNodeKind() const override;

		/**
		 * @brief 참조하는 feature matrix 데이터를 반환한다.
		 * @return feature matrix 데이터. 없으면 nullptr 이다.
		 */
		PipelineFeatureMatrixDataObjectPtr getMatrix() const;

		/**
		 * @brief 참조할 feature matrix 데이터를 설정한다.
		 * @param matrix feature matrix 데이터.
		 */
		void setMatrix(PipelineFeatureMatrixDataObjectPtr matrix);

		/**
		 * @brief 행 label 목록을 반환한다.
		 * @return 행 label 목록.
		 */
		const std::vector<String>& getRowLabels() const;

		/**
		 * @brief 행 label 목록을 설정한다.
		 * @param labels 새 행 label 목록.
		 */
		void setRowLabels(const std::vector<String>& labels);

		/**
		 * @brief 열 label 목록을 반환한다.
		 * @return 열 label 목록.
		 */
		const std::vector<String>& getColumnLabels() const;

		/**
		 * @brief 열 label 목록을 설정한다.
		 * @param labels 새 열 label 목록.
		 */
		void setColumnLabels(const std::vector<String>& labels);

	protected:
		ReportMatrix();

	private:
		PipelineFeatureMatrixDataObjectPtr m_matrix;
		std::vector<String> m_rowLabels;
		std::vector<String> m_columnLabels;
	};

	/**
	 * @brief 표시 payload 를 참조하는 영상 노드이다.
	 * @details payload 는 shared_ptr 로 보유하므로 원본 RunResult 가 먼저 사라져도 유효하다.
	 * 다만 payload 를 복사하지 않으므로, 같은 payload 를 다른 곳에서 바꾸면 보고서 출력도 바뀐다.
	 * @ingroup Pipeline
	 */
	class RIGELPIPELINE_API ReportImage : public ReportNode
	{
	public:
		using Self = ReportImage;
		using Pointer = ReportImagePtr;

		rgNewMacro(Self);
		rgClassNameMacro(ReportImage);

	public:
		/**
		 * @brief 영상 노드를 소멸한다.
		 */
		~ReportImage() override;

		/**
		 * @brief 노드 종류를 반환한다.
		 * @return ReportNodeKind::Image.
		 */
		ReportNodeKind getNodeKind() const override;

		/**
		 * @brief 참조하는 표시 payload 를 반환한다.
		 * @return 표시 payload. 없으면 nullptr 이다.
		 */
		ToolDisplayPayloadPtr getPayload() const;

		/**
		 * @brief 참조할 표시 payload 를 설정한다.
		 * @param payload 표시 payload.
		 */
		void setPayload(ToolDisplayPayloadPtr payload);

		/**
		 * @brief 영상 설명을 반환한다.
		 * @return 영상 설명.
		 */
		const String& getCaption() const;

		/**
		 * @brief 영상 설명을 설정한다.
		 * @param caption 새 영상 설명.
		 */
		void setCaption(const String& caption);

		/**
		 * @brief 출력 시 표시 폭을 반환한다.
		 * @details 내용 계층은 이 값을 채우지 않는다. 레이아웃 계층이 문서 지시를 반영해 채운다.
		 * @return 표시 폭(px). 0 이면 원본 크기로 출력한다.
		 */
		int getWidth() const;

		/**
		 * @brief 출력 시 표시 폭을 설정한다.
		 * @param width 표시 폭(px). 0 이면 원본 크기로 출력한다.
		 */
		void setWidth(int width);

	protected:
		ReportImage();

	private:
		ToolDisplayPayloadPtr m_payload;
		String m_caption;
		int m_width;
	};

	/**
	 * @brief 차트 데이터를 참조하는 노드이다.
	 * @details 차트 데이터는 shared_ptr 로 보유하므로 원본 RunResult 가 먼저 사라져도 유효하다.
	 * @ingroup Pipeline
	 */
	class RIGELPIPELINE_API ReportChart : public ReportNode
	{
	public:
		using Self = ReportChart;
		using Pointer = ReportChartPtr;

		rgNewMacro(Self);
		rgClassNameMacro(ReportChart);

	public:
		/**
		 * @brief 차트 노드를 소멸한다.
		 */
		~ReportChart() override;

		/**
		 * @brief 노드 종류를 반환한다.
		 * @return ReportNodeKind::Chart.
		 */
		ReportNodeKind getNodeKind() const override;

		/**
		 * @brief 참조하는 차트 데이터를 반환한다.
		 * @return 차트 데이터. 없으면 nullptr 이다.
		 */
		PipelineChartDataObjectPtr getChartData() const;

		/**
		 * @brief 참조할 차트 데이터를 설정한다.
		 * @param chartData 차트 데이터.
		 */
		void setChartData(PipelineChartDataObjectPtr chartData);

	protected:
		ReportChart();

	private:
		PipelineChartDataObjectPtr m_chartData;
	};
}
