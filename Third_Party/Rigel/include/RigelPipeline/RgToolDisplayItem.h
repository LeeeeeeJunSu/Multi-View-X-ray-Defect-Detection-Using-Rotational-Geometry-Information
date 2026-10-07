#pragma once
#include "RgPipelineDataObject.h"
#include <vector>

namespace rg
{
	rgPointerDeclaration(PipelineRunResult);
	rgPointerDeclaration(PipelineChartDataObject);
	rgPointerDeclaration(PipelineImage2DProviderDataObject);
	rgPointerDeclaration(ToolDisplayPayload);
	rgPointerDeclaration(Image2DToolDisplayPayload);
	rgPointerDeclaration(Image2DProviderToolDisplayPayload);
	rgPointerDeclaration(Image3DToolDisplayPayload);
	rgPointerDeclaration(ChartToolDisplayPayload);
	rgPointerDeclaration(TableToolDisplayPayload);

	/**
	 * @brief 파이프라인 결과 차트의 2차원 데이터 점이다.
	 * @ingroup Pipeline
	 */
	struct RIGELPIPELINE_API PipelineChartPoint
	{
		double X; ///< X축 값.
		double Y; ///< Y축 값.

		/**
		 * @brief 원점 값을 가진 차트 점을 생성한다.
		 */
		PipelineChartPoint();

		/**
		 * @brief 지정한 좌표의 차트 점을 생성한다.
		 * @param x X축 값.
		 * @param y Y축 값.
		 */
		PipelineChartPoint(double x, double y);
	};

	/**
	 * @brief 차트 series를 그리는 방식이다.
	 */
	enum class PipelineChartSeriesKind
	{
		Line, ///< 선 그래프로 표시한다.
		Area ///< 영역 그래프로 표시한다.
	};

	/**
	 * @brief 하나의 차트 series 이름, 표시 방식, 점 목록을 보관한다.
	 * @ingroup Pipeline
	 */
	struct RIGELPIPELINE_API PipelineChartSeries
	{
		String Name; ///< series 이름.
		PipelineChartSeriesKind Kind; ///< series 표시 방식.
		std::vector<PipelineChartPoint> Points; ///< series를 구성하는 점 목록.

		/**
		 * @brief 빈 차트 series를 생성한다.
		 */
		PipelineChartSeries();

		/**
		 * @brief 선 그래프 차트 series를 생성한다.
		 * @param name series 이름.
		 * @param points series 점 목록.
		 */
		PipelineChartSeries(const String& name, const std::vector<PipelineChartPoint>& points);

		/**
		 * @brief 지정한 표시 방식의 차트 series를 생성한다.
		 * @param name series 이름.
		 * @param kind series 표시 방식.
		 * @param points series 점 목록.
		 */
		PipelineChartSeries(const String& name, PipelineChartSeriesKind kind,
			const std::vector<PipelineChartPoint>& points);
	};

	/**
	 * @brief Tool 실행 결과를 UI에 표시할 payload 종류를 나타낸다.
	 */
	enum class ToolDisplayPayloadKind
	{
		Unknown, ///< 표시 종류가 지정되지 않았다.
		Image2D, ///< 단일 2D 영상 payload이다.
		Image3D, ///< 3D 볼륨 payload이다.
		Chart, ///< 차트 payload이다.
		Table, ///< 테이블 payload이다.
		Text, ///< 텍스트 payload이다.
		Composite, ///< 여러 표시 payload를 묶은 payload이다.
		Image2DProvider ///< 지연 materialize 가능한 2D image provider payload이다.
	};

	/**
	 * @brief Tool 표시 payload의 추상 기반 클래스.
	 *
	 * ToolDisplayPayload는 PipelineRunResult의 ToolDisplayItem에 들어가는 실제 표시 데이터를
	 * 다형적으로 표현한다. 파생 클래스는 영상, 시퀀스, 볼륨, 차트, 테이블처럼 UI가 처리할
	 * 데이터 종류를 getKind()로 명시하고 필요한 PipelineDataObject 참조를 보관한다.
	 * @ingroup Pipeline
	 */
	class RIGELPIPELINE_API ToolDisplayPayload : public Object
	{
	public:
		using Self = ToolDisplayPayload;
		using Pointer = ToolDisplayPayloadPtr;

		rgClassNameMacro(ToolDisplayPayload);

	public:
		/**
		 * @brief 표시 payload를 소멸한다.
		 */
		~ToolDisplayPayload() override;

		/**
		 * @brief 표시 payload 종류를 반환한다.
		 * @return payload 종류.
		 */
		virtual ToolDisplayPayloadKind getKind() const = 0;

	protected:
		ToolDisplayPayload();
	};

	/**
	 * @brief 차트 표시를 위한 제목, 축 이름, series 목록을 보관하는 데이터 객체.
	 *
	 * PipelineChartDataObject는 분석 결과나 품질 지표를 UI 차트로 표시할 때 사용하는
	 * PipelineDataObject이다. 여러 series를 보관할 수 있으며, 각 series는 선 또는 영역
	 * 그래프로 렌더링될 수 있다.
	 * @ingroup Pipeline
	 */
	class RIGELPIPELINE_API PipelineChartDataObject : public PipelineDataObject
	{
	public:
		using Self = PipelineChartDataObject;
		using Pointer = PipelineChartDataObjectPtr;

		rgNewMacro(Self);
		rgClassNameMacro(PipelineChartDataObject);

	public:
		/**
		 * @brief 차트 데이터 객체를 소멸한다.
		 */
		~PipelineChartDataObject() override;

		/**
		 * @brief 차트 제목을 반환한다.
		 * @return 차트 제목.
		 */
		const String& getTitle() const;

		/**
		 * @brief 차트 제목을 설정한다.
		 * @param title 새 차트 제목.
		 */
		void setTitle(const String& title);

		/**
		 * @brief X축 이름을 반환한다.
		 * @return X축 label.
		 */
		const String& getXLabel() const;

		/**
		 * @brief X축 이름을 설정한다.
		 * @param label 새 X축 label.
		 */
		void setXLabel(const String& label);

		/**
		 * @brief Y축 이름을 반환한다.
		 * @return Y축 label.
		 */
		const String& getYLabel() const;

		/**
		 * @brief Y축 이름을 설정한다.
		 * @param label 새 Y축 label.
		 */
		void setYLabel(const String& label);

		/**
		 * @brief 선 그래프 series를 추가한다.
		 * @param name series 이름.
		 * @param points series 점 목록.
		 */
		void addSeries(const String& name, const std::vector<PipelineChartPoint>& points);

		/**
		 * @brief 영역 그래프 series를 추가한다.
		 * @param name series 이름.
		 * @param points series 점 목록.
		 */
		void addAreaSeries(const String& name, const std::vector<PipelineChartPoint>& points);

		/**
		 * @brief 차트 series 목록을 반환한다.
		 * @return series 목록.
		 */
		const std::vector<PipelineChartSeries>& getSeries() const;

		/**
		 * @brief 모든 차트 series를 제거한다.
		 */
		void clearSeries();

		/**
		 * @brief 보고서에 차트 원본 데이터 표를 포함할지 반환한다.
		 * @return 포함하면 true. 기본값은 true 이다.
		 */
		bool getIncludeDataTableInReport() const;

		/**
		 * @brief 보고서의 차트 원본 데이터 표 포함 여부를 설정한다.
		 * @param include 포함 여부.
		 */
		void setIncludeDataTableInReport(bool include);

	protected:
		PipelineChartDataObject();

	private:
		String m_title;
		String m_xLabel;
		String m_yLabel;
		std::vector<PipelineChartSeries> m_series;
		bool m_includeDataTableInReport;
	};

	/**
	 * @brief 2D 영상과 선택적 graphics/overlays를 함께 표시하는 payload.
	 *
	 * Image2DToolDisplayPayload는 결과 영상 하나에 ROI, annotation, overlay 데이터를 함께 묶어
	 * UI 표시 계층으로 전달한다. Tool은 이 payload를 ToolDisplayItem에 담아 입력/출력 영상을
	 * 동일한 표시 경로로 노출할 수 있다.
	 * @ingroup Pipeline
	 */
	class RIGELPIPELINE_API Image2DToolDisplayPayload : public ToolDisplayPayload
	{
	public:
		using Self = Image2DToolDisplayPayload;
		using Pointer = Image2DToolDisplayPayloadPtr;

		rgNewMacro(Self);
		rgClassNameMacro(Image2DToolDisplayPayload);

	public:
		/**
		 * @brief 2D 영상 표시 payload를 소멸한다.
		 */
		~Image2DToolDisplayPayload() override;

		/**
		 * @brief payload 종류를 반환한다.
		 * @return ToolDisplayPayloadKind::Image2D.
		 */
		ToolDisplayPayloadKind getKind() const override;

		/**
		 * @brief 표시할 2D 영상 데이터를 반환한다.
		 * @return 영상 데이터 객체.
		 */
		PipelineDataObjectPtr getImage() const;

		/**
		 * @brief 표시할 2D 영상 데이터를 설정한다.
		 * @param image 영상 데이터 객체.
		 */
		void setImage(PipelineDataObjectPtr image);

		/**
		 * @brief 영상 위에 그릴 graphics 목록을 반환한다.
		 * @return graphics 데이터 목록.
		 */
		const std::vector<PipelineDataObjectPtr>& getGraphics() const;

		/**
		 * @brief 영상 위에 겹칠 overlay 목록을 반환한다.
		 * @return overlay 데이터 목록.
		 */
		const std::vector<PipelineDataObjectPtr>& getOverlays() const;

		/**
		 * @brief graphics 데이터를 추가한다.
		 * @param graphic 추가할 graphics 데이터 객체.
		 */
		void addGraphic(PipelineDataObjectPtr graphic);

		/**
		 * @brief overlay 데이터를 추가한다.
		 * @param overlay 추가할 overlay 데이터 객체.
		 */
		void addOverlay(PipelineDataObjectPtr overlay);

	protected:
		Image2DToolDisplayPayload();

	private:
		PipelineDataObjectPtr m_image;
		std::vector<PipelineDataObjectPtr> m_graphics;
		std::vector<PipelineDataObjectPtr> m_overlays;
	};

	/**
	 * @brief 지연 materialize 가능한 2D image provider를 표시하는 payload.
	 *
	 * UI는 provider의 descriptor로 항목 목록을 구성하고 필요한 항목만 materialize한다.
	 * @ingroup Pipeline
	 */
	class RIGELPIPELINE_API Image2DProviderToolDisplayPayload : public ToolDisplayPayload
	{
	public:
		using Self = Image2DProviderToolDisplayPayload;
		using Pointer = Image2DProviderToolDisplayPayloadPtr;

		rgNewMacro(Self);
		rgClassNameMacro(Image2DProviderToolDisplayPayload);

	public:
		~Image2DProviderToolDisplayPayload() override;

		ToolDisplayPayloadKind getKind() const override;

		PipelineImage2DProviderDataObjectPtr getProviderData() const;

		void setProviderData(PipelineImage2DProviderDataObjectPtr providerData);

	protected:
		Image2DProviderToolDisplayPayload();

	private:
		PipelineImage2DProviderDataObjectPtr m_providerData;
	};

	/**
	 * @brief 3D 볼륨 데이터를 표시하는 payload.
	 *
	 * Image3DToolDisplayPayload는 PipelineImage3DDataObject 같은 볼륨 데이터를 ToolDisplayItem에
	 * 담기 위한 표시 전용 컨테이너이다. UI는 getKind()와 getVolume()을 통해 결과가 3D 렌더링 또는
	 * 슬라이스 표시 대상으로 처리되어야 함을 알 수 있다.
	 * @ingroup Pipeline
	 */
	class RIGELPIPELINE_API Image3DToolDisplayPayload : public ToolDisplayPayload
	{
	public:
		using Self = Image3DToolDisplayPayload;
		using Pointer = Image3DToolDisplayPayloadPtr;

		rgNewMacro(Self);
		rgClassNameMacro(Image3DToolDisplayPayload);

	public:
		/**
		 * @brief 3D 볼륨 표시 payload를 소멸한다.
		 */
		~Image3DToolDisplayPayload() override;

		/**
		 * @brief payload 종류를 반환한다.
		 * @return ToolDisplayPayloadKind::Image3D.
		 */
		ToolDisplayPayloadKind getKind() const override;

		/**
		 * @brief 표시할 볼륨 데이터 객체를 반환한다.
		 * @return 볼륨 데이터 객체.
		 */
		PipelineDataObjectPtr getVolume() const;

		/**
		 * @brief 표시할 볼륨 데이터 객체를 설정한다.
		 * @param volume 볼륨 데이터 객체.
		 */
		void setVolume(PipelineDataObjectPtr volume);

		/**
		 * @brief 볼륨 단면과 함께 PixelMap을 표시할지 설정한다.
		 * @param visible PixelMap 표시 여부.
		 */
		void setPixelMapVisible(bool visible);

		/**
		 * @brief 볼륨 단면과 함께 PixelMap을 표시하는지 반환한다.
		 * @return PixelMap 표시 여부.
		 */
		bool isPixelMapVisible() const;

	protected:
		Image3DToolDisplayPayload();

	private:
		PipelineDataObjectPtr m_volume;
		bool m_pixelMapVisible;
	};

	/**
	 * @brief 차트 데이터를 표시하는 payload.
	 *
	 * ChartToolDisplayPayload는 PipelineChartDataObject를 실행 결과의 표시 항목으로 전달한다.
	 * Tool은 수치 분석 결과를 차트 payload로 노출하고, UI 계층은 이를 series 기반 그래프로
	 * 렌더링한다.
	 * @ingroup Pipeline
	 */
	class RIGELPIPELINE_API ChartToolDisplayPayload : public ToolDisplayPayload
	{
	public:
		using Self = ChartToolDisplayPayload;
		using Pointer = ChartToolDisplayPayloadPtr;

		rgNewMacro(Self);
		rgClassNameMacro(ChartToolDisplayPayload);

	public:
		/**
		 * @brief 차트 표시 payload를 소멸한다.
		 */
		~ChartToolDisplayPayload() override;

		/**
		 * @brief payload 종류를 반환한다.
		 * @return ToolDisplayPayloadKind::Chart.
		 */
		ToolDisplayPayloadKind getKind() const override;

		/**
		 * @brief 표시할 차트 데이터 객체를 반환한다.
		 * @return 차트 데이터 객체.
		 */
		PipelineDataObjectPtr getChartData() const;

		/**
		 * @brief 표시할 차트 데이터 객체를 설정한다.
		 * @param chartData 차트 데이터 객체.
		 */
		void setChartData(PipelineDataObjectPtr chartData);

	protected:
		ChartToolDisplayPayload();

	private:
		PipelineDataObjectPtr m_chartData;
	};

	/**
	 * @brief 테이블 데이터를 표시하는 payload.
	 *
	 * TableToolDisplayPayload는 표 형태 데이터 객체를 ToolDisplayItem에 담기 위한 payload이다.
	 * 현재는 데이터 객체 참조와 payload kind를 제공하는 역할에 집중하며, 실제 table schema는
	 * 전달되는 PipelineDataObject의 구체 타입이 정의한다.
	 * @ingroup Pipeline
	 */
	class RIGELPIPELINE_API TableToolDisplayPayload : public ToolDisplayPayload
	{
	public:
		using Self = TableToolDisplayPayload;
		using Pointer = TableToolDisplayPayloadPtr;

		rgNewMacro(Self);
		rgClassNameMacro(TableToolDisplayPayload);

	public:
		/**
		 * @brief 테이블 표시 payload를 소멸한다.
		 */
		~TableToolDisplayPayload() override;

		/**
		 * @brief payload 종류를 반환한다.
		 * @return ToolDisplayPayloadKind::Table.
		 */
		ToolDisplayPayloadKind getKind() const override;

		/**
		 * @brief 표시할 테이블 데이터 객체를 반환한다.
		 * @return 테이블 데이터 객체.
		 */
		PipelineDataObjectPtr getTableData() const;

		/**
		 * @brief 표시할 테이블 데이터 객체를 설정한다.
		 * @param tableData 테이블 데이터 객체.
		 */
		void setTableData(PipelineDataObjectPtr tableData);

	protected:
		TableToolDisplayPayload();

	private:
		PipelineDataObjectPtr m_tableData;
	};

	/**
	 * @brief 입력 2D 영상 표시 항목을 실행 결과에 추가한다.
	 * @param result 표시 항목을 추가할 실행 결과.
	 * @param imageData 표시할 입력 영상 데이터.
	 * @param graphicsData 영상 위에 함께 표시할 graphics 데이터.
	 * @param isDefault 기본 표시 항목으로 지정할지 여부.
	 * @return 추가에 성공하면 true이다.
	 */
	RIGELPIPELINE_API bool addInputImageDisplayItem(PipelineRunResultPtr result,
		PipelineDataObjectPtr imageData, PipelineDataObjectPtr graphicsData = nullptr,
		bool isDefault = false);

	/**
	 * @brief 출력 2D 영상 표시 항목을 실행 결과에 추가한다.
	 * @param result 표시 항목을 추가할 실행 결과.
	 * @param imageData 표시할 출력 영상 데이터.
	 * @param isDefault 기본 표시 항목으로 지정할지 여부.
	 * @return 추가에 성공하면 true이다.
	 */
	RIGELPIPELINE_API bool addOutputImageDisplayItem(PipelineRunResultPtr result,
		PipelineDataObjectPtr imageData, bool isDefault = true);

	/**
	 * @brief 2D image provider 표시 항목을 실행 결과에 추가한다.
	 * @param result 표시 항목을 추가할 실행 결과.
	 * @param providerData 표시할 provider terminal 데이터.
	 * @param isDefault 기본 표시 항목으로 지정할지 여부.
	 * @return 추가에 성공하면 true이다.
	 */
	RIGELPIPELINE_API bool addImage2DProviderDisplayItem(PipelineRunResultPtr result,
		PipelineImage2DProviderDataObjectPtr providerData, bool isDefault = true);

	/**
	 * @brief 입력 3D 볼륨 표시 항목을 실행 결과에 추가한다.
	 * @param result 표시 항목을 추가할 실행 결과.
	 * @param volumeData 표시할 입력 볼륨 데이터.
	 * @param isDefault 기본 표시 항목으로 지정할지 여부.
	 * @return 추가에 성공하면 true이다.
	 */
	RIGELPIPELINE_API bool addInputVolumeDisplayItem(PipelineRunResultPtr result,
		PipelineDataObjectPtr volumeData, bool isDefault = false);

	/**
	 * @brief 출력 3D 볼륨 표시 항목을 실행 결과에 추가한다.
	 * @param result 표시 항목을 추가할 실행 결과.
	 * @param volumeData 표시할 출력 볼륨 데이터.
	 * @param isDefault 기본 표시 항목으로 지정할지 여부.
	 * @return 추가에 성공하면 true이다.
	 */
	RIGELPIPELINE_API bool addOutputVolumeDisplayItem(PipelineRunResultPtr result,
		PipelineDataObjectPtr volumeData, bool isDefault = true);

	/**
	 * @brief 2D 영상, overlays, graphics를 포함한 표시 항목을 실행 결과에 추가한다.
	 * @param result 표시 항목을 추가할 실행 결과.
	 * @param id 표시 항목 ID.
	 * @param displayName UI 표시 이름.
	 * @param imageData 기준 영상 데이터.
	 * @param overlays 영상 위에 겹칠 overlay 데이터 목록.
	 * @param graphics 영상 위에 그릴 graphics 데이터 목록.
	 * @param isDefault 기본 표시 항목으로 지정할지 여부.
	 * @return 추가에 성공하면 true이다.
	 */
	RIGELPIPELINE_API bool addImageOverlayDisplayItem(PipelineRunResultPtr result,
		const String& id, const String& displayName, PipelineDataObjectPtr imageData,
		const std::vector<PipelineDataObjectPtr>& overlays,
		const std::vector<PipelineDataObjectPtr>& graphics,
		bool isDefault = true);

	/**
	 * @brief 차트 표시 항목을 실행 결과에 추가한다.
	 * @param result 표시 항목을 추가할 실행 결과.
	 * @param id 표시 항목 ID.
	 * @param displayName UI 표시 이름.
	 * @param chartData 표시할 차트 데이터.
	 * @param isDefault 기본 표시 항목으로 지정할지 여부.
	 * @return 추가에 성공하면 true이다.
	 */
	RIGELPIPELINE_API bool addChartDisplayItem(PipelineRunResultPtr result,
		const String& id, const String& displayName, PipelineChartDataObjectPtr chartData,
		bool isDefault = true);
}
