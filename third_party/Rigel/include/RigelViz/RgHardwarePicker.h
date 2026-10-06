#pragma once
#include "RgPicker.h"


namespace rg
{
	namespace viz
	{

		rgPointerDeclaration(HardwarePicker);

		/// @ingroup VizClass
		/// @brief `HardwarePicker` 클래스는 화면 좌표에서 그래픽 객체나 픽셀 정보를 찾는 picking 클래스입니다.
		/// @details
		/// 사용자 입력 위치를 표시 좌표계로 변환하고 선택 가능한 객체와 픽셀 값을 검색하는 역할을 수행합니다.
		class RIGELVIZ_API HardwarePicker : public Picker
		{
		public:
			/// @brief `Self` 타입 별칭입니다.
			using Self = HardwarePicker;
			rgNewMacro(Self);

		public:
			/// @brief `HardwarePicker` 객체를 생성합니다.
			HardwarePicker();
			/// @brief `HardwarePicker` 객체가 보유한 리소스를 정리합니다.
			virtual ~HardwarePicker();

		public:


			/// @brief `setTolerance` 값을 설정합니다.
			/// @param val `val` 설정하거나 사용할 값을 전달합니다.
			void setTolerance(float val);


			/// @brief `getTolerance` 값을 반환합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			float getTolerance() const;

		public:


			/// @brief `copyBase` 작업을 수행합니다.
			/// @return 요청한 객체 포인터를 반환합니다.
			PickerPtr copyBase() const override;


			/// @brief `copy` 작업을 수행합니다.
			/// @return 요청한 객체 포인터를 반환합니다.
			HardwarePickerPtr copy() const;


			/// @brief `printSelf` 작업을 수행합니다.
			/// @param os `os` 인자를 전달합니다.
			/// @param indent `indent` 인자를 전달합니다.
			void printSelf(std::wostream& os, Indent indent) const override;

		public:


			/// @brief `pick` 화면 위치의 선택 대상을 조회합니다.
			/// @param x `x` 인자를 전달합니다.
			/// @param y `y` 인자를 전달합니다.
			/// @param ptr `ptr` 인자를 전달합니다.
			/// @return 요청한 객체 포인터를 반환합니다.
			PointPickResultPtr pick(int x, int y, ImageDisplay* ptr) override;


			/// @brief `pick` 화면 위치의 선택 대상을 조회합니다.
			/// @param x `x` 인자를 전달합니다.
			/// @param y `y` 인자를 전달합니다.
			/// @param width `width` 크기 또는 길이 값을 전달합니다.
			/// @param height `height` 크기 또는 길이 값을 전달합니다.
			/// @param display `display` 렌더링 또는 표시 객체를 전달합니다.
			/// @return 요청한 객체 포인터를 반환합니다.
			GraphicCollectionPtr pick(int x, int y, int width, int height, ImageDisplay* display) override;

		private:
			float m_tolerance;
		};
	}
}
