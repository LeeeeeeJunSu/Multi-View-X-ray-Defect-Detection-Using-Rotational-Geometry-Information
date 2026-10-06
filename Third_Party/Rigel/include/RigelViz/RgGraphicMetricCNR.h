#pragma once

#include "RgGraphicBox.h"

namespace rg
{
	namespace viz
	{
		rgPointerDeclaration(GraphicMetricCNR);

		/// @ingroup VizEnum
		/// @brief `GraphicMetricCNRBackgroundMode` 열거형은 RigelViz 표시 동작에 사용하는 선택 값을 정의합니다.
		enum class GraphicMetricCNRBackgroundMode
		{
			AstmAnnulus, ///< AstmAnnulus 옵션을 의미합니다.
			SeparateRoi, ///< SeparateRoi 옵션을 의미합니다.
		};

		/// @ingroup VizClass
		/// @brief `GraphicMetricCNR` 클래스는 ImageDisplay 위에 표시되는 그래픽 객체 또는 측정 annotation을 표현하는 클래스입니다.
		/// @details
		/// 좌표, 스타일, 선택 상태, 그리기 동작을 보관하여 영상 위의 ROI, 도형, 측정 결과를 일관된 방식으로 렌더링합니다.
		class RIGELVIZ_API GraphicMetricCNR : public GraphicBox
		{
		public:
			/// @brief `Self` 타입 별칭입니다.
			using Self = GraphicMetricCNR;
			/// @brief `Pointer` 타입 별칭입니다.
			using Pointer = GraphicMetricCNRPtr;
			rgClassNameMacro(GraphicMetricCNR);

		public:
			/// @brief `New` 작업을 수행합니다.
			/// @return 요청한 객체 포인터를 반환합니다.
			static GraphicMetricCNRPtr New();
			/// @brief `New` 작업을 수행합니다.
			/// @param box `box` 인자를 전달합니다.
			/// @return 요청한 객체 포인터를 반환합니다.
			static GraphicMetricCNRPtr New(const RgBox2f& box);
			/// @brief `New` 작업을 수행합니다.
			/// @param pt1 `pt1` 인자를 전달합니다.
			/// @param pt2 `pt2` 인자를 전달합니다.
			/// @return 요청한 객체 포인터를 반환합니다.
			static GraphicMetricCNRPtr New(const RgPoint2f& pt1, const RgPoint2f& pt2);
			/// @brief `New` 작업을 수행합니다.
			/// @param pt `pt` 인자를 전달합니다.
			/// @param size `size` 크기 또는 길이 값을 전달합니다.
			/// @return 요청한 객체 포인터를 반환합니다.
			static GraphicMetricCNRPtr New(const RgPoint2f& pt, const RgSize2f& size);
			/// @brief `New` 작업을 수행합니다.
			/// @param x `x` 인자를 전달합니다.
			/// @param y `y` 인자를 전달합니다.
			/// @param w `w` 인자를 전달합니다.
			/// @param h `h` 인자를 전달합니다.
			/// @return 요청한 객체 포인터를 반환합니다.
			static GraphicMetricCNRPtr New(float x, float y, float w, float h);

		public:
			/// @brief `GraphicMetricCNR` 객체가 보유한 리소스를 정리합니다.
			virtual ~GraphicMetricCNR() {}

		public:
			/// @brief `getForegroundBox` 값을 반환합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			RgBox2f getForegroundBox() const { return getGeometry(); }
			/// @brief `getInnerBox` 값을 반환합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			RgBox2f getInnerBox() const { return scaleBox(getForegroundBox(), 2.0f); }
			/// @brief `getOuterBox` 값을 반환합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			RgBox2f getOuterBox() const { return scaleBox(getForegroundBox(), 4.0f); }
			/// @brief `getBackgroundMode` 값을 반환합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			GraphicMetricCNRBackgroundMode getBackgroundMode() const { return m_backgroundMode; }
			/// @brief `setBackgroundMode` 값을 설정합니다.
			/// @param mode `mode` 인자를 전달합니다.
			void setBackgroundMode(GraphicMetricCNRBackgroundMode mode);
			/// @brief `getBackgroundBox` 값을 반환합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			RgBox2f getBackgroundBox() const;
			/// @brief `setBackgroundBox` 값을 설정합니다.
			/// @param box `box` 인자를 전달합니다.
			void setBackgroundBox(const RgBox2f& box);
			/// @brief `getBackgroundLineColor` 값을 반환합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			rgba getBackgroundLineColor() const { return m_backgroundLineColor; }
			/// @brief `setBackgroundLineColor` 값을 설정합니다.
			/// @param color `color` 표시 색상 값을 전달합니다.
			void setBackgroundLineColor(rgba color);
			/// @brief `getExclusionLineColor` 값을 반환합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			rgba getExclusionLineColor() const { return m_exclusionLineColor; }
			/// @brief `setExclusionLineColor` 값을 설정합니다.
			/// @param color `color` 표시 색상 값을 전달합니다.
			void setExclusionLineColor(rgba color);

		public:
			/// @brief `equals` 작업을 수행합니다.
			/// @param rhs `rhs` 인자를 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool equals(const GraphicObject* rhs) const override;
			/// @brief `equals` 작업을 수행합니다.
			/// @param rhs `rhs` 인자를 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool equals(const GraphicMetricCNRPtr rhs) const;
			/// @brief `equals` 작업을 수행합니다.
			/// @param rhs `rhs` 인자를 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool equals(const GraphicMetricCNR* rhs) const;

		public:
			/// @brief `copyBase` 작업을 수행합니다.
			/// @return 요청한 객체 포인터를 반환합니다.
			GraphicObjectPtr copyBase() const override;
			/// @brief `copy` 작업을 수행합니다.
			/// @return 요청한 객체 포인터를 반환합니다.
			GraphicMetricCNRPtr copy() const;
			/// @brief `copyOf` 작업을 수행합니다.
			/// @param rhs `rhs` 인자를 전달합니다.
			void copyOf(const GraphicMetricCNR* rhs);

		public:
			/// @brief `boundingBox` 작업을 수행합니다.
			/// @return 요청한 객체 참조를 반환합니다.
			const RgBox2f& boundingBox() const;
			/// @brief `move` 그래픽 객체의 기하 상태를 변경합니다.
			/// @param delta `delta` 인자를 전달합니다.
			void move(const RgVec2f& delta) override;
			/// @brief `transform` 작업을 수행합니다.
			/// @param mat `mat` 인자를 전달합니다.
			void transform(const RgMatrix3x3f& mat) override;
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
			/// @brief `getManipulatorResizePolicy` 값을 반환합니다.
			/// @param handleId `handleId` 인자를 전달합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			GraphicManipulatorSnapPolicy getManipulatorResizePolicy(int handleId) const override;
			/// @brief `constrainManipulatorResizePoint` 작업을 수행합니다.
			/// @param handleId `handleId` 인자를 전달합니다.
			/// @param inputPoint `inputPoint` 좌표 값을 전달합니다.
			/// @param shiftPressed `shiftPressed` 인자를 전달합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			RgPoint2f constrainManipulatorResizePoint(
				int handleId,
				const RgPoint2f& inputPoint,
				bool shiftPressed) const override;
			/// @brief `getManipulatorHandleCursor` 값을 반환합니다.
			/// @param handleId `handleId` 인자를 전달합니다.
			/// @param localToDeviceTransform `localToDeviceTransform` 인자를 전달합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			ManipulatorCursorType getManipulatorHandleCursor(
				int handleId,
				const RgMatrix3x3f& localToDeviceTransform) const override;
			/// @brief `pointOnObject` 작업을 수행합니다.
			/// @param pt `pt` 인자를 전달합니다.
			/// @param tolerance `tolerance` 인자를 전달합니다.
			/// @param localToViewportTransform `localToViewportTransform` 인자를 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool pointOnObject(const RgPoint2f& pt, float tolerance, const RgMatrix3x3f& localToViewportTransform = RgMatrix3x3f()) const override;
			/// @brief `intersect` 작업을 수행합니다.
			/// @param box `box` 인자를 전달합니다.
			/// @param localToViewportTransform `localToViewportTransform` 인자를 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool intersect(const RgBox2f& box, const RgMatrix3x3f& localToViewportTransform = RgMatrix3x3f()) const override;

		protected:
			void draw(DrawCommandCollection* cmdColl, viz::DisplayProperty* annProp, const RgMatrix3x3f& localToViewportTransform) override;

		protected:
			GraphicMetricCNR();
			explicit GraphicMetricCNR(const RgBox2f& box);
			GraphicMetricCNR(const RgPoint2f& pt1, const RgPoint2f& pt2);
			GraphicMetricCNR(const RgPoint2f& pt, const RgSize2f& sz);

		protected:
			friend class cereal::access;

			template <typename OutputArchive>
			void save(OutputArchive& archive, const uint version) const;

			template <typename InputArchive>
			void load(InputArchive& archive, const uint version);

			void printSelf(std::wostream& os, Indent indent) const override;

		private:
			enum class HitTarget
			{
				Foreground,
				Background,
			};

			static RgBox2f scaleBox(const RgBox2f& box, float scale);
			void drawOutline(DrawCommandCollection* cmdColl, const RgBox2f& box, rgba color, const LineStyle& style) const;
			RgPoint2f getBoxHandlePosition(const RgBox2f& box, int id) const;
			void setBackgroundHandlePosition(int id, const RgPoint2f& val);
			RgBox2f getCombinedBox() const;

		private:
			GraphicMetricCNRBackgroundMode m_backgroundMode = GraphicMetricCNRBackgroundMode::AstmAnnulus;
			RgBox2f m_backgroundBox;
			rgba m_backgroundLineColor = rgba(220, 38, 38, 255);
			rgba m_exclusionLineColor = rgba(245, 158, 11, 220);
			mutable RgBox2f m_combinedBoxCache;
			mutable HitTarget m_hitTarget = HitTarget::Foreground;
		};
	}
}

rgRegisterSerializableClass(rg::viz::GraphicMetricCNR, rg::viz::GraphicBox, 3);
