#pragma once

#include "RigelUI/RgD2DControl.h"

#include <functional>
#include <memory>
#include <vector>

/**
 * @file RgD2DChart.h
 * @brief 2D chart 데이터 모델과 chart control을 정의한다.
 */

namespace rg
{
	namespace pipelineui
	{
		rgPointerDeclaration(D2DChart);

		/**
		 * @brief chart series 렌더링 종류이다.
		 */
		enum class D2DChartSeriesType
		{
			/// 선 그래프이다.
			Line,
			/// step 선 그래프이다.
			StepLine,
			/// step area 그래프이다.
			StepArea,
			/// marker만 표시한다.
			Marker,
			/// guide line이다.
			GuideLine
		};

		/**
		 * @brief chart legend 위치이다.
		 */
		enum class D2DChartLegendPosition
		{
			/// legend를 표시하지 않는다.
			None,
			/// plot 위쪽에 표시한다.
			Top,
			/// plot 아래쪽에 표시한다.
			Bottom,
			/// plot 오른쪽에 표시한다.
			Right
		};

		/**
		 * @brief data point marker 모양이다.
		 */
		enum class D2DChartMarkerShape
		{
			/// marker 없음.
			None,
			/// 원형 marker.
			Circle,
			/// 사각형 marker.
			Square
		};

		/**
		 * @brief axis label 숫자 형식이다.
		 */
		enum class D2DChartAxisLabelFormat
		{
			/// 값 범위에 맞춰 자동 선택한다.
			Auto,
			/// 고정 소수점 형식이다.
			Fixed,
			/// 과학 표기법이다.
			Scientific
		};

		/**
		 * @brief chart data point이다.
		 */
		struct RIGELUI_API D2DChartPoint
		{
			/// X 값이다.
			double X = 0.0;
			/// Y 값이다.
			double Y = 0.0;
		};

		/**
		 * @brief chart axis 설정이다.
		 */
		struct RIGELUI_API D2DChartAxis
		{
			/// axis title이다.
			String Title;
			/// data 기반 자동 범위를 사용하면 true이다.
			bool AutoRange = true;
			/// 수동 범위 최소값이다.
			double Min = 0.0;
			/// 수동 범위 최대값이다.
			double Max = 1.0;
			/// grid line을 표시하면 true이다.
			bool ShowGrid = true;
			/// label 숫자 형식이다.
			D2DChartAxisLabelFormat LabelFormat = D2DChartAxisLabelFormat::Auto;
			/// label 소수점 자릿수이다. 음수이면 자동이다.
			int LabelPrecision = -1;
			/// label 뒤에 붙일 suffix이다.
			String LabelSuffix;
			/// tick을 정수 값으로만 표시하면 true이다.
			bool IntegerTicks = false;
		};

		/**
		 * @brief chart series 렌더링 스타일이다.
		 */
		struct RIGELUI_API D2DChartSeriesStyle
		{
			/// series 색상이다.
			rg::rgba Color = rg::rgba(rg::RoyalBlue);
			/// 선 두께이다.
			float LineWidth = 1.5f;
			/// dashed line이면 true이다.
			bool Dashed = false;
			/// marker를 표시하면 true이다.
			bool ShowMarker = false;
			/// marker 크기이다.
			float MarkerSize = 6.0f;
			/// marker 모양이다.
			D2DChartMarkerShape MarkerShape = D2DChartMarkerShape::Circle;
			/// data label을 표시하면 true이다.
			bool ShowDataLabel = false;
			/// data label에 point Y 값을 표시하면 true이다. false이면 series 이름을 표시한다.
			bool UsePointValueDataLabel = false;
			/// point Y 값 data label 소수점 자릿수이다.
			int DataLabelPrecision = 4;
		};

		/**
		 * @brief chart series 데이터이다.
		 */
		struct RIGELUI_API D2DChartSeries
		{
			/// series 이름이다.
			String Name;
			/// series 종류이다.
			D2DChartSeriesType Type = D2DChartSeriesType::Line;
			/// data point 목록이다.
			std::vector<D2DChartPoint> Points;
			/// series 렌더링 스타일이다.
			D2DChartSeriesStyle Style;
		};

		using D2DChartHoverTextFormatter = std::function<String(
			int seriesIndex,
			int pointIndex,
			const D2DChartSeries& series,
			const D2DChartPoint& point)>;

		/**
		 * @brief chart callout annotation이다.
		 */
		struct RIGELUI_API D2DChartCallout
		{
			/// callout anchor point이다.
			D2DChartPoint Point;
			/// callout text이다.
			String Text;
			/// callout 색상이다.
			rg::rgba Color = rg::rgba(rg::Crimson);
			/// anchor point에 표시할 marker 크기이다.
			float MarkerSize = 8.0f;
			/// callout label의 anchor 기준 X offset이다.
			float LabelOffsetX = 6.0f;
			/// callout label의 anchor 기준 Y offset이다.
			float LabelOffsetY = -22.0f;
			/// callout label 너비이다.
			float LabelWidth = 174.0f;
			/// callout label 높이이다.
			float LabelHeight = 22.0f;
		};

		/**
		 * @brief line/step/marker series, axis, legend, hover, pan/zoom을 지원하는 2D chart control이다.
		 */
		class RIGELUI_API D2DChart : public D2DControl
		{
		public:
			using Self = D2DChart;
			using Pointer = D2DChartPtr;

			rgNewMacro(Self);
			rgClassNameMacro(D2DChart);

			~D2DChart() override;

			/**
			 * @brief chart title을 설정한다.
			 * @param title 표시할 title.
			 */
			void setTitle(const String& title);

			/**
			 * @brief plot 영역 좌상단에 표시할 여러 줄 요약 text를 설정한다.
			 * @param text 표시할 text. 빈 문자열이면 표시하지 않는다.
			 */
			void setOverlayText(const String& text);

			/**
			 * @brief plot 영역에 표시 중인 요약 text를 반환한다.
			 * @return 현재 overlay text.
			 */
			const String& getOverlayText() const;

			/**
			 * @brief X axis 설정을 적용한다.
			 * @param axis X axis 설정.
			 */
			void setXAxis(const D2DChartAxis& axis);

			/**
			 * @brief Y axis 설정을 적용한다.
			 * @param axis Y axis 설정.
			 */
			void setYAxis(const D2DChartAxis& axis);

			/**
			 * @brief legend 위치를 설정한다.
			 * @param position legend 위치.
			 */
			void setLegendPosition(D2DChartLegendPosition position);

			/**
			 * @brief 현재 legend 위치를 반환한다.
			 * @return 현재 legend 위치.
			 */
			D2DChartLegendPosition getLegendPosition() const;

			/**
			 * @brief series 목록을 비운다.
			 */
			void clearSeries();

			/**
			 * @brief series를 추가한다.
			 * @param series 추가할 series.
			 * @return 추가된 series index.
			 */
			int addSeries(const D2DChartSeries& series);

			/**
			 * @brief 지정 index의 series를 교체한다.
			 * @param index series index.
			 * @param series 새 series 데이터.
			 */
			void setSeries(int index, const D2DChartSeries& series);

			/**
			 * @brief vertical guide line을 추가한다.
			 * @param x guide X 값.
			 * @param label guide label.
			 * @param color guide color.
			 * @return 추가된 series index.
			 */
			int addVerticalGuide(double x, const String& label, const rg::rgba& color);

			/**
			 * @brief horizontal guide line을 추가한다.
			 * @param y guide Y 값.
			 * @param label guide label.
			 * @param color guide color.
			 * @return 추가된 series index.
			 */
			int addHorizontalGuide(double y, const String& label, const rg::rgba& color);

			/**
			 * @brief callout 목록을 비운다.
			 */
			void clearCallouts();

			/**
			 * @brief callout을 추가한다.
			 * @param callout 추가할 callout.
			 * @return 추가된 callout index.
			 */
			int addCallout(const D2DChartCallout& callout);

			/**
			 * @brief series 변경 시 pan/zoom view range를 초기화할지 설정한다.
			 * @param enabled series 변경 시 view range를 초기화하면 true.
			 */
			void setResetViewOnSeriesChange(bool enabled);

			/**
			 * @brief hover point 탐색 사용 여부를 설정한다.
			 * @param enabled hover를 사용하면 true.
			 */
			void setHoverEnabled(bool enabled);

			/**
			 * @brief hover tooltip text formatter를 설정한다.
			 * @param formatter formatter. 빈 함수는 기본 formatter로 복구한다.
			 */
			void setHoverTextFormatter(
				D2DChartHoverTextFormatter formatter);

			/**
			 * @brief 현재 hover point의 tooltip text를 반환한다.
			 * @return hover가 없거나 formatter 결과가 비어 있으면 빈 문자열.
			 */
			String getCurrentHoverText() const;

			/**
			 * @brief pan 사용 여부를 설정한다.
			 * @param enabled pan을 사용하면 true.
			 */
			void setPanEnabled(bool enabled);

			/**
			 * @brief pan 사용 여부를 반환한다.
			 * @return pan 사용 중이면 true.
			 */
			bool isPanEnabled() const;

			/**
			 * @brief zoom 사용 여부를 설정한다.
			 * @param enabled zoom을 사용하면 true.
			 */
			void setZoomEnabled(bool enabled);

			/**
			 * @brief zoom 사용 여부를 반환한다.
			 * @return zoom 사용 중이면 true.
			 */
			bool isZoomEnabled() const;

			/**
			 * @brief hover point 상태를 해제한다.
			 */
			bool clearHoverPoint();

			/**
			 * @brief pan/zoom view range를 초기화한다.
			 */
			void resetView();

			/**
			 * @brief chart desired size를 계산한다.
			 * @param context 렌더링/측정 context.
			 * @param availableSize 사용 가능한 크기.
			 * @return desired size.
			 */
			D2D1_SIZE_F measure(const D2DRenderContext& context, D2D1_SIZE_F availableSize) const override;

			/**
			 * @brief chart를 렌더링한다.
			 * @param context 렌더링 context.
			 */
			void draw(const D2DRenderContext& context) const override;

			/**
			 * @brief hover point 또는 pan drag move를 처리한다.
			 * @param x control 좌표계 X.
			 * @param y control 좌표계 Y.
			 * @return 입력을 처리했으면 true.
			 */
			bool handleMouseMove(float x, float y) override;

			/**
			 * @brief wheel zoom을 처리한다.
			 * @param wheelDelta wheel delta.
			 * @param horizontal 수평 wheel이면 true.
			 * @return 입력을 처리했으면 true.
			 */
			bool handleMouseWheel(int wheelDelta, bool horizontal) override;

			/**
			 * @brief pan drag 시작을 처리한다.
			 * @param x control 좌표계 X.
			 * @param y control 좌표계 Y.
			 * @return 입력을 처리했으면 true.
			 */
			bool handleMouseDown(float x, float y) override;

			/**
			 * @brief pan drag 종료를 처리한다.
			 * @param x control 좌표계 X.
			 * @param y control 좌표계 Y.
			 * @return 입력을 처리했으면 true.
			 */
			bool handleMouseUp(float x, float y) override;

			/**
			 * @brief pan drag capture 상태를 반환한다.
			 * @return capture 중이면 true.
			 */
			bool isMouseCaptureActive() const override;

			/**
			 * @brief pan drag와 hover 상태를 취소한다.
			 * @return 상태가 변경되었으면 true.
			 */
			bool cancelPointerState() override;

			/**
			 * @brief chart keyboard 입력을 처리한다.
			 * @param key Win32 virtual key code.
			 * @return 입력을 처리했으면 true.
			 */
			bool handleKeyDown(WPARAM key) override;

			/// hover point가 변경될 때 series/point index와 point를 전달하는 signal이다.
			RgFastSignal<void(int seriesIndex, int pointIndex, D2DChartPoint point)> HoverPointChangedEvent;
			/// hover point가 해제될 때 발생하는 signal이다.
			RgFastSignal<void()> HoverPointClearedEvent;

		protected:
			D2DChart();

		private:
			struct AxisRange
			{
				double Min = 0.0;
				double Max = 1.0;
			};

			D2D1_RECT_F getPlotRect(const D2DRenderContext& context) const;
			D2D1_POINT_2F dataToScreen(D2DChartPoint point, const D2D1_RECT_F& plotRect, const AxisRange& xRange, const AxisRange& yRange) const;

		private:
			struct Impl;
			std::unique_ptr<Impl> m_impl;
		};
	}
}
