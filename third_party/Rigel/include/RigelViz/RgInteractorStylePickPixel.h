#pragma once
#include "RgInteractorStyle.h"



namespace rg
{
	namespace viz
	{
		rgPointerDeclaration(InteractorStylePickPixel);

		/// @ingroup VizClass
		/// @brief `InteractorStylePickPixel` 클래스는 마우스와 키보드 입력에 대한 표시 화면의 상호작용 방식을 정의하는 클래스입니다.
		/// @details
		/// 선택, 생성, 이동, 확대, 픽셀 조회 같은 사용자 조작을 display와 graphic object에 전달하는 정책을 캡슐화합니다.
		class RIGELVIZ_API InteractorStylePickPixel : public InteractorStyle
		{
		public:
			/// @brief `Self` 타입 별칭입니다.
			using Self = InteractorStylePickPixel;
			rgNewMacro(Self);
			rgClassNameMacro(InteractorStylePickPixel);

		public:
			/// @brief `InteractorStylePickPixel` 객체가 보유한 리소스를 정리합니다.
			virtual ~InteractorStylePickPixel();

		public:


			/// @brief `OnLeftButtonDown` 작업을 수행합니다.
			/// @param arg `arg` 인자를 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			virtual bool OnLeftButtonDown(const MouseEventArgs& arg);


			/// @brief `OnLeftButtonUp` 작업을 수행합니다.
			/// @param arg `arg` 인자를 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			virtual bool OnLeftButtonUp(const MouseEventArgs& arg);


			/// @brief `OnMouseMove` 작업을 수행합니다.
			/// @param arg `arg` 인자를 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			virtual bool OnMouseMove(const MouseEventArgs& arg);

			/// @brief `claimsActivation` 작업을 수행합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool claimsActivation() const override { return false; }

			/// @brief `enableHoverRead` 작업을 수행합니다.
			/// @param val `val` 설정하거나 사용할 값을 전달합니다.
			void enableHoverRead(bool val);

			/// @brief `enableHoverRead` 작업을 수행합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool enableHoverRead() const;

		public:


			/// @brief `equals` 작업을 수행합니다.
			/// @param rhs `rhs` 인자를 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool equals(const InteractorStyle* rhs) const override;


			/// @brief `copyBase` 작업을 수행합니다.
			/// @return 요청한 객체 포인터를 반환합니다.
			InteractorStylePtr copyBase() const override;


			/// @brief `copy` 작업을 수행합니다.
			/// @return 요청한 객체 포인터를 반환합니다.
			InteractorStylePickPixelPtr copy() const;

		public:
			/// @brief `OnGrayPixelReadEvent` 값을 저장합니다.
			RgSignal<void(float, float, float)> OnGrayPixelReadEvent;
			/// @brief `OnColorPixelReadEvent` 값을 저장합니다.
			RgSignal<void(float, float, rgba)> OnColorPixelReadEvent;

		protected:
			friend class cereal::access;


			template <typename OutputArchive>
			void save(OutputArchive& archive, const uint version) const;


			template <typename InputArchive>
			void load(InputArchive& archive, const uint version);


			void printSelf(std::wostream& os, Indent indent) const override;

		public:
			/// @brief `InteractorStylePickPixel` 객체를 생성합니다.
			InteractorStylePickPixel();

		private:
			bool readPixelAtDevicePoint(float x, float y, bool hoverRead);

		public:

			/// @brief `m_pt` 값을 저장합니다.
			RgPoint2f m_pt;
			/// @brief `m_pixelVal` 값을 저장합니다.
			float m_pixelVal;
			/// @brief `m_colorVal` 값을 저장합니다.
			rgba m_colorVal;
			/// @brief `m_colorImage` 값을 저장합니다.
			bool m_colorImage;
			/// @brief `m_enableHoverRead` 값을 저장합니다.
			bool m_enableHoverRead;
			/// @brief `m_hasLastHoverPixel` 값을 저장합니다.
			bool m_hasLastHoverPixel;
			/// @brief `m_lastHoverPixel` 값을 저장합니다.
			RgIndex2u m_lastHoverPixel;
		};
	}
}

rgRegisterSerializableClass(rg::viz::InteractorStylePickPixel, rg::viz::InteractorStyle, 0);
