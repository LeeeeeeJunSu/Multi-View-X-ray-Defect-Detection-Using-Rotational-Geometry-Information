#pragma once
#include <mutex>



namespace rg
{

	namespace viz
	{
		/// @ingroup VizClass
		/// @brief `ImageDisplay` 클래스의 전방 선언입니다.
		class ImageDisplay;

		rgPointerDeclaration(Layer);

		/// @ingroup VizClass
		/// @brief `Layer` 클래스는 표시 화면의 이미지 또는 그래픽 레이어를 관리하는 클래스입니다.
		/// @details
		/// 레이어의 표시 순서, 가시성, 좌표 변환, 렌더링 속성을 묶어 복수의 화면 요소를 안정적으로 합성합니다.
		class RIGELVIZ_API Layer : public Object
		{
		public:
			/// @brief `Self` 타입 별칭입니다.
			using Self = Layer;
			rgClassNameMacro(Layer);

		public:
			/// @brief `Layer` 객체를 생성합니다.
			Layer() { m_parent = nullptr;
			m_enableDrawing = true;
			}
			/// @brief `Layer` 객체가 보유한 리소스를 정리합니다.
			virtual ~Layer() {}

		public:


			/// @brief `initialize` 초기화 작업을 수행합니다.
			/// @param disp `disp` 인자를 전달합니다.
			/// @param sz `sz` 인자를 전달합니다.
			virtual void initialize(ImageDisplay* disp, const RgSize2u& sz) = 0;


			/// @brief `initialized` 초기화 작업을 수행합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			virtual bool initialized() const = 0;
			/// @brief `cleanUp` 작업을 수행합니다.
			virtual void cleanUp() = 0;

		public:


			/// @brief `equals` 작업을 수행합니다.
			/// @param val `val` 설정하거나 사용할 값을 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			virtual bool equals(LayerPtr val) const = 0;


			/// @brief `copy` 작업을 수행합니다.
			/// @param newParent `newParent` 인자를 전달합니다.
			/// @return 요청한 객체 포인터를 반환합니다.
			virtual LayerPtr copy(ImageDisplay* newParent) const = 0;

		public:


			/// @brief `getSize` 값을 반환합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			virtual RgSize2u getSize() const = 0;


			/// @brief `setSize` 값을 설정합니다.
			/// @param val `val` 설정하거나 사용할 값을 전달합니다.
			virtual void setSize(const RgSize2u& val) = 0;

		public:


			/// @brief `enableDrawing` 작업을 수행합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool enableDrawing() const { return m_enableDrawing; }


			/// @brief `enableDrawing` 작업을 수행합니다.
			/// @param val `val` 설정하거나 사용할 값을 전달합니다.
			void enableDrawing(bool val) { m_enableDrawing = val; }


			/// @brief `draw` 렌더링 작업을 수행합니다.
			/// @param projMat `projMat` 인자를 전달합니다.
			virtual void draw(const RgMatrix4x4f& projMat) = 0;

		public:


			/// @brief `getParent` 값을 반환합니다.
			/// @return 요청한 객체 포인터를 반환합니다.
			ImageDisplay* getParent() const { return m_parent; }


		protected:
			friend class cereal::access;

			template <typename OutputArchive>
			void save(OutputArchive& archive, const uint version) const
			{
				archive(rgMakeNvp2("Name", m_name));
			}

			template <typename InputArchive>
			void load(InputArchive& archive, const uint version)
			{
				archive(rgMakeNvp2("Name", m_name));
			}

		public:
			/// @brief `SerializingDisplay` 값을 저장합니다.
			static ImageDisplay* SerializingDisplay;

		protected:
			ImageDisplay* m_parent;
			bool m_enableDrawing;
		};

	}
}
