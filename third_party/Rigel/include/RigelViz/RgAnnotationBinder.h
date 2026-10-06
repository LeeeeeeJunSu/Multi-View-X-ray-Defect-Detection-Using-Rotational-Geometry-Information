#pragma once
#include "RigelViz/RgGraphicObject.h"
#include <functional>


namespace rg
{
	namespace viz
	{
		rgPointerDeclaration(AnnotationBinder);

		/// @ingroup VizClass
		/// @brief `AnnotationBinder` 클래스는 ImageDisplay 위에 표시되는 그래픽 객체 또는 측정 annotation을 표현하는 클래스입니다.
		/// @details
		/// 좌표, 스타일, 선택 상태, 그리기 동작을 보관하여 영상 위의 ROI, 도형, 측정 결과를 일관된 방식으로 렌더링합니다.
		class RIGELVIZ_API AnnotationBinder
		{
		public:
			/// @brief `AnnotationBinder` 객체를 생성합니다.
			/// @param parent `parent` 인자를 전달합니다.
			/// @param getpos `getpos` 좌표 값을 전달합니다.
			AnnotationBinder(viz::GraphicObject* parent, std::function<RgPoint2f()> getpos);
			/// @brief `AnnotationBinder` 객체가 보유한 리소스를 정리합니다.
			virtual ~AnnotationBinder();
			/// @brief `getAnnotationText` 값을 반환합니다.
			/// @param selectedSpaceName `selectedSpaceName` 인자를 전달합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			virtual String getAnnotationText(const String& selectedSpaceName) const = 0;
			virtual MeasurementKind getMeasurementKind() const { return MeasurementKind::Unknown; }
			/// @brief `getAnnotationPoint` 값을 반환합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			RgPoint2f getAnnotationPoint() const{
				return getPosition();
			}
			/// @brief `getUnitSystems` 값을 반환합니다.
			/// @return 요청한 객체 포인터를 반환합니다.
			const viz::DisplayProperty* getUnitSystems() const;
			/// @brief `setPrefix` 값을 설정합니다.
			/// @param val `val` 설정하거나 사용할 값을 전달합니다.
			void setPrefix(const String& val);
			/// @brief `getPrefix` 값을 반환합니다.
			/// @return 요청한 객체 참조를 반환합니다.
			const String& getPrefix() const { return m_prefix; }

			/// @brief `m_parent` 값을 저장합니다.
			viz::GraphicObject* m_parent;
			/// @brief `getPosition` 값을 저장합니다.
			std::function<RgPoint2f()> getPosition;
			/// @brief `m_prefix` 값을 저장합니다.
			String m_prefix;
		};



		rgPointerDeclaration(ValueAnnotationBinder);

		/// @ingroup VizClass
		/// @brief `ValueAnnotationBinder` 클래스는 ImageDisplay 위에 표시되는 그래픽 객체 또는 측정 annotation을 표현하는 클래스입니다.
		/// @details
		/// 좌표, 스타일, 선택 상태, 그리기 동작을 보관하여 영상 위의 ROI, 도형, 측정 결과를 일관된 방식으로 렌더링합니다.
		class RIGELVIZ_API ValueAnnotationBinder : public AnnotationBinder
		{
		public:
			/// @brief `New` 작업을 수행합니다.
			/// @param parent `parent` 인자를 전달합니다.
			/// @param getValue `getValue` 설정하거나 사용할 값을 전달합니다.
			/// @param getpos `getpos` 좌표 값을 전달합니다.
			/// @return 요청한 객체 포인터를 반환합니다.
			static ValueAnnotationBinderPtr New(viz::GraphicObject* parent,
				std::function<float()> getValue,
				std::function<RgPoint2f()> getpos);
		public:
			/// @brief `getAnnotationText` 값을 반환합니다.
			/// @param selectedSpaceName `selectedSpaceName` 인자를 전달합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			String getAnnotationText(const String& selectedSpaceName) const;
			MeasurementKind getMeasurementKind() const override { return MeasurementKind::Scalar; }

		private:
			ValueAnnotationBinder(viz::GraphicObject* parent, std::function<float()> getValue,
				std::function<RgPoint2f()> getpos);
		private:
			ValueAnnotationBinder(const ValueAnnotationBinder& rhs) = delete;
			ValueAnnotationBinder& operator=(const ValueAnnotationBinder& rhs) = delete;

		private:
			std::function<float()> getValue;
		};




		rgPointerDeclaration(LengthAnnotationBinder);

		/// @ingroup VizClass
		/// @brief `LengthAnnotationBinder` 클래스는 ImageDisplay 위에 표시되는 그래픽 객체 또는 측정 annotation을 표현하는 클래스입니다.
		/// @details
		/// 좌표, 스타일, 선택 상태, 그리기 동작을 보관하여 영상 위의 ROI, 도형, 측정 결과를 일관된 방식으로 렌더링합니다.
		class RIGELVIZ_API LengthAnnotationBinder : public AnnotationBinder
		{
		public:
			/// @brief `New` 작업을 수행합니다.
			/// @param parent `parent` 인자를 전달합니다.
			/// @param getValue `getValue` 설정하거나 사용할 값을 전달합니다.
			/// @param getpos `getpos` 좌표 값을 전달합니다.
			/// @return 요청한 객체 포인터를 반환합니다.
			static LengthAnnotationBinderPtr New(	viz::GraphicObject* parent,
													std::function<float()> getValue,
													std::function<RgPoint2f()> getpos);
		public:
			/// @brief `getAnnotationText` 값을 반환합니다.
			/// @param selectedSpaceName `selectedSpaceName` 인자를 전달합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			String getAnnotationText(const String& selectedSpaceName) const;
			MeasurementKind getMeasurementKind() const override { return MeasurementKind::Length; }

		private:
			LengthAnnotationBinder(viz::GraphicObject* parent, std::function<float()> getValue,
			                       std::function<RgPoint2f()> getpos);
		private:
			LengthAnnotationBinder(const LengthAnnotationBinder& rhs) = delete;
			LengthAnnotationBinder& operator=(const LengthAnnotationBinder& rhs) = delete;

		private:
			std::function<float()> getLength;
		};




		rgPointerDeclaration(AreaAnnotationBinder);

		/// @ingroup VizClass
		/// @brief `AreaAnnotationBinder` 클래스는 ImageDisplay 위에 표시되는 그래픽 객체 또는 측정 annotation을 표현하는 클래스입니다.
		/// @details
		/// 좌표, 스타일, 선택 상태, 그리기 동작을 보관하여 영상 위의 ROI, 도형, 측정 결과를 일관된 방식으로 렌더링합니다.
		class RIGELVIZ_API AreaAnnotationBinder : public AnnotationBinder
		{
		public:
			/// @brief `New` 작업을 수행합니다.
			/// @param parent `parent` 인자를 전달합니다.
			/// @param getValue `getValue` 설정하거나 사용할 값을 전달합니다.
			/// @param getpos `getpos` 좌표 값을 전달합니다.
			/// @return 요청한 객체 포인터를 반환합니다.
			static AreaAnnotationBinderPtr New(viz::GraphicObject* parent,
				std::function<float()> getValue,
				std::function<RgPoint2f()> getpos);
		public:
			/// @brief `getAnnotationText` 값을 반환합니다.
			/// @param selectedSpaceName `selectedSpaceName` 인자를 전달합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			String getAnnotationText(const String& selectedSpaceName) const;
			MeasurementKind getMeasurementKind() const override { return MeasurementKind::Area; }

		private:
			AreaAnnotationBinder(viz::GraphicObject* parent, std::function<float()> getAr, std::function<RgPoint2f()> getpos);
		private:
			AreaAnnotationBinder(const AreaAnnotationBinder& rhs) = delete;
			AreaAnnotationBinder& operator=(const AreaAnnotationBinder& rhs) = delete;

		private:
			std::function<float()> getArea;
		};





		rgPointerDeclaration(AngleAnnotationBinder);

		/// @ingroup VizClass
		/// @brief `AngleAnnotationBinder` 클래스는 ImageDisplay 위에 표시되는 그래픽 객체 또는 측정 annotation을 표현하는 클래스입니다.
		/// @details
		/// 좌표, 스타일, 선택 상태, 그리기 동작을 보관하여 영상 위의 ROI, 도형, 측정 결과를 일관된 방식으로 렌더링합니다.
		class RIGELVIZ_API AngleAnnotationBinder : public AnnotationBinder
		{
		public:
			/// @brief `New` 작업을 수행합니다.
			/// @param parent `parent` 인자를 전달합니다.
			/// @param getValue `getValue` 설정하거나 사용할 값을 전달합니다.
			/// @param getpos `getpos` 좌표 값을 전달합니다.
			/// @return 요청한 객체 포인터를 반환합니다.
			static AngleAnnotationBinderPtr New(viz::GraphicObject* parent,
				std::function<float()> getValue,
				std::function<RgPoint2f()> getpos);
		public:
			/// @brief `getAnnotationText` 값을 반환합니다.
			/// @param selectedSpaceName `selectedSpaceName` 인자를 전달합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			String getAnnotationText(const String& selectedSpaceName) const;
			MeasurementKind getMeasurementKind() const override { return MeasurementKind::Angle; }

		private:
			AngleAnnotationBinder(viz::GraphicObject* parent, std::function<float()> getValue, std::function<RgPoint2f()> getpos);
		private:
			AngleAnnotationBinder(const AngleAnnotationBinder& rhs) = delete;
			AngleAnnotationBinder& operator=(const AngleAnnotationBinder& rhs) = delete;

		private:
			std::function<float()> getAngle;
		};




		rgPointerDeclaration(PercentAnnotationBinder);

		/// @ingroup VizClass
		/// @brief `PercentAnnotationBinder` 클래스는 ImageDisplay 위에 표시되는 그래픽 객체 또는 측정 annotation을 표현하는 클래스입니다.
		/// @details
		/// 좌표, 스타일, 선택 상태, 그리기 동작을 보관하여 영상 위의 ROI, 도형, 측정 결과를 일관된 방식으로 렌더링합니다.
		class RIGELVIZ_API PercentAnnotationBinder : public AnnotationBinder
		{
		public:
			/// @brief `New` 작업을 수행합니다.
			/// @param parent `parent` 인자를 전달합니다.
			/// @param getValue `getValue` 설정하거나 사용할 값을 전달합니다.
			/// @param getpos `getpos` 좌표 값을 전달합니다.
			/// @return 요청한 객체 포인터를 반환합니다.
			static PercentAnnotationBinderPtr New(viz::GraphicObject* parent,
				std::function<float()> getValue,
				std::function<RgPoint2f()> getpos);
		public:
			/// @brief `getAnnotationText` 값을 반환합니다.
			/// @param selectedSpaceName `selectedSpaceName` 인자를 전달합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			String getAnnotationText(const String& selectedSpaceName) const;
			MeasurementKind getMeasurementKind() const override { return MeasurementKind::Percent; }

		private:
			PercentAnnotationBinder(viz::GraphicObject* parent, std::function<float()> getValue,
				std::function<RgPoint2f()> getpos);
		private:
			PercentAnnotationBinder(const PercentAnnotationBinder& rhs) = delete;
			PercentAnnotationBinder& operator=(const PercentAnnotationBinder& rhs) = delete;

		private:
			std::function<float()> getPercent;
		};




		rgPointerDeclaration(PositionAnnotationBinder);

		/// @ingroup VizClass
		/// @brief `PositionAnnotationBinder` 클래스는 ImageDisplay 위에 표시되는 그래픽 객체 또는 측정 annotation을 표현하는 클래스입니다.
		/// @details
		/// 좌표, 스타일, 선택 상태, 그리기 동작을 보관하여 영상 위의 ROI, 도형, 측정 결과를 일관된 방식으로 렌더링합니다.
		class RIGELVIZ_API PositionAnnotationBinder : public AnnotationBinder
		{
		public:
			/// @brief `New` 작업을 수행합니다.
			/// @param parent `parent` 인자를 전달합니다.
			/// @param getValue `getValue` 설정하거나 사용할 값을 전달합니다.
			/// @param getpos `getpos` 좌표 값을 전달합니다.
			/// @return 요청한 객체 포인터를 반환합니다.
			static PositionAnnotationBinderPtr New(viz::GraphicObject* parent,
				std::function<RgPoint2f()> getValue,
				std::function<RgPoint2f()> getpos);
		public:
			/// @brief `getAnnotationText` 값을 반환합니다.
			/// @param selectedSpaceName `selectedSpaceName` 인자를 전달합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			String getAnnotationText(const String& selectedSpaceName) const;
			MeasurementKind getMeasurementKind() const override { return MeasurementKind::Position; }

		private:
			PositionAnnotationBinder(viz::GraphicObject* parent, std::function<RgPoint2f()> getValue,
				std::function<RgPoint2f()> getpos);
		private:
			PositionAnnotationBinder(const PositionAnnotationBinder& rhs) = delete;
			PositionAnnotationBinder& operator=(const PositionAnnotationBinder& rhs) = delete;

		private:
			std::function<RgPoint2f()> getPosition;
		};

	}
}
