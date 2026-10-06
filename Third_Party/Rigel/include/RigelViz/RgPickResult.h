#pragma once



namespace rg
{
	namespace viz
	{
		/// @ingroup VizClass
		/// @brief `ImageDisplay` 클래스의 전방 선언입니다.
		class ImageDisplay;
		rgPointerDeclaration(GraphicObject);
		rgPointerDeclaration(GraphicCollection);
		rgPointerDeclaration(PointPickResult);
		rgPointerDeclaration(AreaPickResult);

		/// @ingroup VizClass
		/// @brief `PointPickResult` 클래스는 화면 좌표에서 그래픽 객체나 픽셀 정보를 찾는 picking 클래스입니다.
		/// @details
		/// 사용자 입력 위치를 표시 좌표계로 변환하고 선택 가능한 객체와 픽셀 값을 검색하는 역할을 수행합니다.
		class RIGELVIZ_API PointPickResult
		{
		public:
			/// @ingroup VizEnum
			/// @brief `PickResultConstants` 열거형은 RigelViz 표시 동작에 사용하는 선택 값을 정의합니다.
			enum PickResultConstants {
				Inside, ///< Inside 옵션을 의미합니다.
				Outside, ///< Outside 옵션을 의미합니다.
				Annotation, ///< Annotation 옵션을 의미합니다.
				Handle ///< Handle 옵션을 의미합니다.
			};

		public:


			/// @brief `New` 작업을 수행합니다.
			/// @return 요청한 객체 포인터를 반환합니다.
			static PointPickResultPtr New();


			/// @brief `New` 작업을 수행합니다.
			/// @param g `g` 인자를 전달합니다.
			/// @return 요청한 객체 포인터를 반환합니다.
			static PointPickResultPtr New(GraphicObjectPtr g);


			/// @brief `New` 작업을 수행합니다.
			/// @param pickType `pickType` 인자를 전달합니다.
			/// @param g `g` 인자를 전달합니다.
			/// @param handleId `handleId` 인자를 전달합니다.
			/// @return 요청한 객체 포인터를 반환합니다.
			static PointPickResultPtr New(PickResultConstants pickType, GraphicObjectPtr g, int handleId);

			/// @brief `PointPickResult` 객체를 생성합니다.
			PointPickResult();


			/// @brief `PointPickResult` 객체를 생성합니다.
			/// @param g `g` 인자를 전달합니다.
			PointPickResult(GraphicObjectPtr g);


			/// @brief `PointPickResult` 객체를 생성합니다.
			/// @param pickType `pickType` 인자를 전달합니다.
			/// @param g `g` 인자를 전달합니다.
			/// @param handleId `handleId` 인자를 전달합니다.
			PointPickResult(PickResultConstants pickType, GraphicObjectPtr g, int handleId);


			/// @brief `Result` 값을 저장합니다.
			PickResultConstants Result;
			/// @brief `Graphic` 값을 저장합니다.
			GraphicObjectPtr Graphic;
			/// @brief `HandleId` 값을 저장합니다.
			int HandleId;
		};



		/// @ingroup VizClass
		/// @brief `AreaPickResult` 클래스는 화면 좌표에서 그래픽 객체나 픽셀 정보를 찾는 picking 클래스입니다.
		/// @details
		/// 사용자 입력 위치를 표시 좌표계로 변환하고 선택 가능한 객체와 픽셀 값을 검색하는 역할을 수행합니다.
		class RIGELVIZ_API AreaPickResult
		{
		public:


			/// @brief `New` 작업을 수행합니다.
			/// @return 요청한 객체 포인터를 반환합니다.
			static AreaPickResultPtr New();
		public:
			/// @brief `AreaPickResult` 객체를 생성합니다.
			AreaPickResult();
			/// @brief `Graphics` 값을 저장합니다.
			GraphicCollectionPtr Graphics;
		};




	}
}
