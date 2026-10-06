#pragma once



namespace rg
{
	namespace viz
	{
		/// @ingroup VizClass
		/// @brief `ImageDisplay` 클래스의 전방 선언입니다.
		class ImageDisplay;
		rgPointerDeclaration(PointPickResult);
		rgPointerDeclaration(GraphicCollection);
		rgPointerDeclaration(Picker);

		/// @ingroup VizClass
		/// @brief `Picker` 클래스는 화면 좌표에서 그래픽 객체나 픽셀 정보를 찾는 picking 클래스입니다.
		/// @details
		/// 사용자 입력 위치를 표시 좌표계로 변환하고 선택 가능한 객체와 픽셀 값을 검색하는 역할을 수행합니다.
		class RIGELVIZ_API Picker : public Object
		{
		public:
			/// @brief `Picker` 객체를 생성합니다.
			Picker();
			/// @brief `Picker` 객체가 보유한 리소스를 정리합니다.
			virtual ~Picker();

		public:


			/// @brief `copyBase` 작업을 수행합니다.
			/// @return 요청한 객체 포인터를 반환합니다.
			virtual PickerPtr copyBase() const = 0;


		public:


			/// @brief `pick` 화면 위치의 선택 대상을 조회합니다.
			/// @param x `x` 인자를 전달합니다.
			/// @param y `y` 인자를 전달합니다.
			/// @param ptr `ptr` 인자를 전달합니다.
			/// @return 요청한 객체 포인터를 반환합니다.
			virtual PointPickResultPtr pick(int x, int y, ImageDisplay* ptr) = 0;


			/// @brief `pick` 화면 위치의 선택 대상을 조회합니다.
			/// @param x `x` 인자를 전달합니다.
			/// @param y `y` 인자를 전달합니다.
			/// @param width `width` 크기 또는 길이 값을 전달합니다.
			/// @param height `height` 크기 또는 길이 값을 전달합니다.
			/// @param display `display` 렌더링 또는 표시 객체를 전달합니다.
			/// @return 요청한 객체 포인터를 반환합니다.
			virtual GraphicCollectionPtr pick(int x, int y, int width, int height, ImageDisplay* display) = 0;
		};
	}
}
