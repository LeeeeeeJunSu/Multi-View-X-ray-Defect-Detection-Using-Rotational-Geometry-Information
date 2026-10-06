#pragma once
#include "RgGraphicObject.h"




namespace rg
{

	namespace viz
	{

		rgPointerDeclaration(WidgetGammaPixelMap);

		/// @ingroup VizClass
		/// @brief `WidgetGammaPixelMap` 클래스는 영상 표시를 위한 pixel mapping과 window/level 변환을 관리하는 클래스입니다.
		/// @details
		/// 원본 픽셀 값을 화면 색상 범위로 변환하는 LUT와 조절 지점을 보관하여 표시 대비를 제어합니다.
		class RIGELVIZ_API WidgetGammaPixelMap : public GraphicObject
		{
		public:
			/// @brief `SfIntensityBoundChanged` 값을 저장합니다.
			static const uint SfIntensityBoundChanged = 0x00001000;

		public:
			/// @ingroup VizEnum
			/// @brief `MeasureID` 열거형은 RigelViz 표시 동작에 사용하는 선택 값을 정의합니다.
			enum MeasureID { WindowMin, WindowMax, Gamma, NumOfMeasureItem };

		public:
			/// @brief `Self` 타입 별칭입니다.
			using Self = WidgetGammaPixelMap;


			rgClassNameMacro(WidgetGammaPixelMap);


			rgNewMacro(WidgetGammaPixelMap);


			/// @brief `New` 작업을 수행합니다.
			/// @param boundingBox `boundingBox` 인자를 전달합니다.
			/// @param minVal `minVal` 설정하거나 사용할 값을 전달합니다.
			/// @param maxVal `maxVal` 설정하거나 사용할 값을 전달합니다.
			/// @param halfValue `halfValue` 설정하거나 사용할 값을 전달합니다.
			/// @return 요청한 객체 포인터를 반환합니다.
			static WidgetGammaPixelMapPtr New(const RgBox2f& boundingBox, float minVal, float maxVal, float halfValue);


			/// @brief `New` 작업을 수행합니다.
			/// @param minVal `minVal` 설정하거나 사용할 값을 전달합니다.
			/// @param maxVal `maxVal` 설정하거나 사용할 값을 전달합니다.
			/// @param halfValue `halfValue` 설정하거나 사용할 값을 전달합니다.
			/// @return 요청한 객체 포인터를 반환합니다.
			static WidgetGammaPixelMapPtr New(float minVal, float maxVal, float halfValue);

		public:
			/// @brief `WidgetGammaPixelMap` 객체가 보유한 리소스를 정리합니다.
			virtual ~WidgetGammaPixelMap();

		public:


			/// @brief `getNormalizedMin` 값을 반환합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			float getNormalizedMin() const;


			/// @brief `setNormalizedMin` 값을 설정합니다.
			/// @param val `val` 설정하거나 사용할 값을 전달합니다.
			void setNormalizedMin(float val);


			/// @brief `getNormalizedMax` 값을 반환합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			float getNormalizedMax() const;


			/// @brief `setNormalizedMax` 값을 설정합니다.
			/// @param val `val` 설정하거나 사용할 값을 전달합니다.
			void setNormalizedMax(float val);



			/// @brief `getHalfValue` 값을 반환합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			float getHalfValue() const;


			/// @brief `setHalfValue` 값을 설정합니다.
			/// @param val `val` 설정하거나 사용할 값을 전달합니다.
			void  setHalfValue(float val);


			/// @brief `getBoundingBox` 값을 반환합니다.
			/// @return 요청한 객체 참조를 반환합니다.
			const RgBox2f& getBoundingBox() const;


		public:


			/// @brief `setWindowBounds` 값을 설정합니다.
			/// @param min `min` 인자를 전달합니다.
			/// @param max `max` 인자를 전달합니다.
			void setWindowBounds(float min, float max);


			/// @brief `getWindowBoundsMin` 값을 반환합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			float getWindowBoundsMin() const;
			/// @brief `getWindowBoundsMax` 값을 반환합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			float getWindowBoundsMax() const;


			/// @brief `getWindowMin` 값을 반환합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			float getWindowMin() const;


			/// @brief `setWindowMin` 값을 설정합니다.
			/// @param val `val` 설정하거나 사용할 값을 전달합니다.
			void setWindowMin(float val);


			/// @brief `getWindowMax` 값을 반환합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			float getWindowMax() const;


			/// @brief `setWindowMax` 값을 설정합니다.
			/// @param val `val` 설정하거나 사용할 값을 전달합니다.
			void setWindowMax(float val);


			/// @brief `getGamma` 값을 반환합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			float getGamma() const;


			/// @brief `setGamma` 값을 설정합니다.
			/// @param val `val` 설정하거나 사용할 값을 전달합니다.
			void setGamma(float val);

		public:


			/// @brief `getAllowOutsideBoundingBox` 값을 반환합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool getAllowOutsideBoundingBox() const;


			/// @brief `setAllowOutsideBoundingBox` 값을 설정합니다.
			/// @param val `val` 설정하거나 사용할 값을 전달합니다.
			void setAllowOutsideBoundingBox(bool val);

		public:


			/// @brief `copyBase` 작업을 수행합니다.
			/// @return 요청한 객체 포인터를 반환합니다.
			GraphicObjectPtr copyBase() const override;


			/// @brief `copy` 작업을 수행합니다.
			/// @return 요청한 객체 포인터를 반환합니다.
			WidgetGammaPixelMapPtr copy() const;


			/// @brief `copyOf` 작업을 수행합니다.
			/// @param rhs `rhs` 인자를 전달합니다.
			void copyOf(const WidgetGammaPixelMap* rhs);


			/// @brief `equals` 작업을 수행합니다.
			/// @param rhs `rhs` 인자를 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool equals(const GraphicObject* rhs) const override;


			/// @brief `equals` 작업을 수행합니다.
			/// @param rhs `rhs` 인자를 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool equals(const WidgetGammaPixelMapPtr rhs) const;


			/// @brief `equals` 작업을 수행합니다.
			/// @param rhs `rhs` 인자를 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool equals(const WidgetGammaPixelMap* rhs) const;

		public:


			/// @brief `move` 그래픽 객체의 기하 상태를 변경합니다.
			/// @param delta `delta` 인자를 전달합니다.
			void move(const RgVec2f& delta) override;

			/// @brief `getManipulatorMovePolicy` 값을 반환합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			GraphicManipulatorSnapPolicy getManipulatorMovePolicy() const override;

			/// @brief `getManipulatorResizePolicy` 값을 반환합니다.
			/// @param handleId `handleId` 인자를 전달합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			GraphicManipulatorSnapPolicy getManipulatorResizePolicy(int handleId) const override;


			/// @brief `pointOnObject` 작업을 수행합니다.
			/// @param pt `pt` 인자를 전달합니다.
			/// @param tolerance `tolerance` 인자를 전달합니다.
			/// @param localToViewportTransform `localToViewportTransform` 인자를 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool pointOnObject(const RgPoint2f& pt, float tolerance, const RgMatrix3x3f& localToViewportTransform = RgMatrix3x3f()) const override;


			/// @brief `numberOfHandles` 작업을 수행합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			size_t numberOfHandles() const override;


			/// @brief `getHandlePosition` 값을 반환합니다.
			/// @param id `id` 인자를 전달합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			RgPoint2f getHandlePosition(int id) const override;


			/// @brief `setHandlePosition` 값을 설정합니다.
			/// @param id `id` 인자를 전달합니다.
			/// @param val `val` 설정하거나 사용할 값을 전달합니다.
			void setHandlePosition(int id, const RgPoint2f& val) override;


			/// @brief `intersect` 작업을 수행합니다.
			/// @param box `box` 인자를 전달합니다.
			/// @param localToViewportTransform `localToViewportTransform` 인자를 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool intersect(const RgBox2f& box, const RgMatrix3x3f& localToViewportTransform = RgMatrix3x3f()) const override;

		public:


			/// @brief `setMeasureSlotOn` 값을 설정합니다.
			/// @param measureID `measureID` 인자를 전달합니다.
			/// @param prefix `prefix` 인자를 전달합니다.
			/// @return 요청한 객체 포인터를 반환합니다.

			/// @brief `getPropertyDescriptors` 값을 반환합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			std::vector<GraphicPropertyDescriptor> getPropertyDescriptors() const override;
			/// @brief `readProperty` 작업을 수행합니다.
			/// @param id `id` 인자를 전달합니다.
			/// @param value `value` 설정하거나 사용할 값을 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool readProperty(int id, GraphicPropertyValue& value) const override;
			/// @brief `writeProperty` 작업을 수행합니다.
			/// @param id `id` 인자를 전달합니다.
			/// @param value `value` 설정하거나 사용할 값을 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool writeProperty(int id, const GraphicPropertyValue& value) override;

		private:


			void draw(DrawCommandCollection* cmdColl, viz::DisplayProperty* annProp, const RgMatrix3x3f& localToViewportTransform) override;


		private:
			WidgetGammaPixelMap();


			WidgetGammaPixelMap(const RgBox2f& box, float min, float max, float halfValue);

		private:
			RgBox2f m_boundingBox;
			float m_normalizedWindowMin;
			float m_normalizedWindowMax;
			float m_halfValue;
			float m_windowMin;
			float m_windowMax;
			bool m_allowOutsideBoundingBox;
		};
	}
}
