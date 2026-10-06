#pragma once
#include "RgGraphicImage.h"


namespace rg
{
	namespace viz
	{
		rgPointerDeclaration(GraphicMagnifyingGlass);

		/// @ingroup VizClass
		/// @brief `GraphicMagnifyingGlass` 클래스는 ImageDisplay 위에 표시되는 그래픽 객체 또는 측정 annotation을 표현하는 클래스입니다.
		/// @details
		/// 좌표, 스타일, 선택 상태, 그리기 동작을 보관하여 영상 위의 ROI, 도형, 측정 결과를 일관된 방식으로 렌더링합니다.
		class RIGELVIZ_API GraphicMagnifyingGlass : public GraphicImage
		{
		public:
			/// @brief `Self` 타입 별칭입니다.
			using Self = GraphicMagnifyingGlass;
			/// @brief `Pointer` 타입 별칭입니다.
			using Pointer = GraphicMagnifyingGlassPtr;

			rgClassNameMacro(GraphicMagnifyingGlass);
			rgNewMacro(GraphicMagnifyingGlass);

		public:
			/// @brief `GraphicMagnifyingGlass` 객체가 보유한 리소스를 정리합니다.
			virtual ~GraphicMagnifyingGlass();

			/// @brief `setMagnification` 값을 설정합니다.
			/// @param val `val` 설정하거나 사용할 값을 전달합니다.
			void setMagnification(float val);

			/// @brief `getMagnification` 값을 반환합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			float getMagnification() const;

			/// @brief `setSamplingSize` 값을 설정합니다.
			/// @param sz `sz` 인자를 전달합니다.
			void setSamplingSize(const RgSize2f& sz);

			/// @brief `getSamplingSize` 값을 반환합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			RgSize2f getSamplingSize() const;

			/// @brief `setCursorPosition` 값을 설정합니다.
			/// @param pt `pt` 인자를 전달합니다.
			void setCursorPosition(const RgPoint2f& pt);

			/// @brief `getCursorPosition` 값을 반환합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			RgPoint2f getCursorPosition() const;

			/// @brief `setCrosshairOpacity` 값을 설정합니다.
			/// @param val `val` 설정하거나 사용할 값을 전달합니다.
			void setCrosshairOpacity(float val);

			/// @brief `getCrosshairOpacity` 값을 반환합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			float getCrosshairOpacity() const;

			/// @brief `setCrosshairColor` 값을 설정합니다.
			/// @param val `val` 설정하거나 사용할 값을 전달합니다.
			void setCrosshairColor(rgba val);

			/// @brief `getCrosshairColor` 값을 반환합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			rgba getCrosshairColor() const;

			/// @brief `updateFromDisplay` 표시 상태를 갱신합니다.
			void updateFromDisplay();
			/// @brief `requestUpdate` 작업을 수행합니다.
			void requestUpdate();

		public:
			/// @brief `copyBase` 작업을 수행합니다.
			/// @return 요청한 객체 포인터를 반환합니다.
			GraphicObjectPtr copyBase() const override;

			/// @brief `copy` 작업을 수행합니다.
			/// @return 요청한 객체 포인터를 반환합니다.
			GraphicMagnifyingGlassPtr copy() const;

			/// @brief `copyOf` 작업을 수행합니다.
			/// @param rhs `rhs` 인자를 전달합니다.
			void copyOf(const GraphicMagnifyingGlass* rhs);

			/// @brief `setDisplay` 값을 설정합니다.
			/// @param val `val` 설정하거나 사용할 값을 전달합니다.
			void setDisplay(ImageDisplay* val) override;

			/// @brief `move` 그래픽 객체의 기하 상태를 변경합니다.
			/// @param delta `delta` 인자를 전달합니다.
			void move(const RgVec2f& delta) override;

		protected:
			friend class cereal::access;

			template <typename OutputArchive>
			void save(OutputArchive& archive, const uint version) const;

			template <typename InputArchive>
			void load(InputArchive& archive, const uint version);

		private:
			void draw(DrawCommandCollection* cmdColl, viz::DisplayProperty* annProp, const RgMatrix3x3f& localToViewportTransform) override;

		private:
			GraphicMagnifyingGlass();
			GraphicMagnifyingGlass(const RgBox2f& box);

		private:
			float m_magnification;
			RgSize2f m_samplingSize;
			RgPoint2f m_cursorPosition;
			float m_crosshairOpacity;
			rgba m_crosshairColor;
			rg::SigConnectionContainer m_sigConns;
			bool m_updatePending;
			std::mutex m_lock;
		};
	}
}

rgRegisterSerializableClass(rg::viz::GraphicMagnifyingGlass, rg::viz::GraphicImage, 0);
