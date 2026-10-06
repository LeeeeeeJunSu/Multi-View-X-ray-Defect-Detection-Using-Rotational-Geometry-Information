#pragma once
#include "RgStrokeBase.h"



namespace rg
{
	namespace viz
	{
		/// @ingroup VizClass
		/// @brief `StrokeSolidBrushT` 클래스는 RigelViz의 화면 표시와 상호작용 기능을 구성하는 공개 API 클래스입니다.
		/// @details
		/// 이미지 표시, 그래픽 객체 관리, 렌더링 상태 제어, 사용자 입력 처리 중 해당 타입이 맡은 책임을 캡슐화합니다.
		template <typename T>
		class RIGELVIZ_API StrokeSolidBrushT : public StrokeBase<T>
		{
		public:
			/// @brief `Self` 타입 별칭입니다.
			using Self = StrokeSolidBrushT;

			/// @brief `Pointer` 타입 별칭입니다.
			using Pointer = std::shared_ptr<Self>;

			/// @brief `ImageType` 타입 별칭입니다.
			using ImageType = Image<T, 2>;

			/// @brief `ImagePtr` 타입 별칭입니다.
			using ImagePtr = typename Image<T, 2>::Pointer;

			/// @brief `New` 작업을 수행합니다.
			/// @param layer `layer` 표시 레이어 객체를 전달합니다.
			/// @param fillVal `fillVal` 설정하거나 사용할 값을 전달합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			static Pointer New(ImagePtr layer, T fillVal) { return Pointer(new Self(layer, fillVal)); }

			rgClassNameMacro(StrokeSolidBrushT);

		public:
			/// @brief `StrokeSolidBrushT` 객체가 보유한 리소스를 정리합니다.
			virtual ~StrokeSolidBrushT();

		public:
			/// @brief `setColor` 값을 설정합니다.
			/// @param val `val` 설정하거나 사용할 값을 전달합니다.
			void setColor(T val);

			/// @brief `getColor` 값을 반환합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			T getColor() const;

		protected:
			void stroke(const RgPoint2f& startPt, const RgPoint2f endPt) override;

		protected:
			StrokeSolidBrushT(ImagePtr layer, T fillVal);

		private:
			T m_color;
		};


		/// @brief `StrokeSolidBrush` 타입 별칭입니다.
		using StrokeSolidBrush = typename StrokeSolidBrushT<rgba>;
		/// @brief `StrokeSolidBrushPtr` 타입 별칭입니다.
		using StrokeSolidBrushPtr = typename StrokeSolidBrushT<rgba>::Pointer;

		/// @brief `StrokeMaskBrush` 타입 별칭입니다.
		using StrokeMaskBrush = typename StrokeSolidBrushT<uchar>;
		/// @brief `StrokeMaskBrushPtr` 타입 별칭입니다.
		using StrokeMaskBrushPtr = typename StrokeSolidBrushT<uchar>::Pointer;
	}
}
