#pragma once
#include "RgInteractorStyle.h"







namespace rg
{

	namespace viz
	{
		rgPointerDeclaration(InteractorStyleImage);

		/// @ingroup VizClass
		/// @brief `InteractorStyleImage` 클래스는 마우스와 키보드 입력에 대한 표시 화면의 상호작용 방식을 정의하는 클래스입니다.
		/// @details
		/// 선택, 생성, 이동, 확대, 픽셀 조회 같은 사용자 조작을 display와 graphic object에 전달하는 정책을 캡슐화합니다.
		class RIGELVIZ_API InteractorStyleImage : public InteractorStyle
		{
		public:
			/// @ingroup VizEnum
			/// @brief `WindowLevelInteractionMode` 열거형은 RigelViz 표시 동작에 사용하는 선택 값을 정의합니다.
			enum WindowLevelInteractionMode {
				WL_MODE_HORIZONTAL_WIDTH_VERTICAL_LEVEL, ///< WL_MODE_HORIZONTAL_WIDTH_VERTICAL_LEVEL 옵션을 의미합니다.
				WL_MODE_HORIZONTAL_LEVEL_VERTICAL_WIDTH ///< WL_MODE_HORIZONTAL_LEVEL_VERTICAL_WIDTH 옵션을 의미합니다.
			};

		public:
			/// @brief `Self` 타입 별칭입니다.
			using Self = InteractorStyleImage;
			rgNewMacro(Self);
			rgClassNameMacro(InteractorStyleImage);

		public:
			/// @brief `InteractorStyleImage` 객체가 보유한 리소스를 정리합니다.
			virtual ~InteractorStyleImage();

		public:


			/// @brief `getStartPosition` 값을 반환합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			RgPoint2f getStartPosition() const;


			/// @brief `getCurrentPosition` 값을 반환합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			RgPoint2f getCurrentPosition() const;


			/// @brief `getInitialWindowLevel` 값을 반환합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			float getInitialWindowLevel() const;


			/// @brief `getInitialWindowWidth` 값을 반환합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			float getInitialWindowWidth() const;


			/// @brief `setNormalizationFactor` 값을 설정합니다.
			/// @param val `val` 설정하거나 사용할 값을 전달합니다.
			void setNormalizationFactor(float val);

			/// @brief `getNormalizationFactor` 값을 반환합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			float getNormalizationFactor() const;

		public:

			/// @brief `setWindowLevelInteractionMode` 값을 설정합니다.
			/// @param val `val` 설정하거나 사용할 값을 전달합니다.
			void setWindowLevelInteractionMode(WindowLevelInteractionMode val);

			/// @brief `getWindowLevelInteractionMode` 값을 반환합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			WindowLevelInteractionMode getWindowLevelInteractionMode() const;


			/// @brief `setInvertWidthDirection` 값을 설정합니다.
			/// @param val `val` 설정하거나 사용할 값을 전달합니다.
			void setInvertWidthDirection(bool val);

			/// @brief `getInvertWidthDirection` 값을 반환합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool getInvertWidthDirection() const;


			/// @brief `setInvertLevelDirection` 값을 설정합니다.
			/// @param val `val` 설정하거나 사용할 값을 전달합니다.
			void setInvertLevelDirection(bool val);

			/// @brief `getInvertLevelDirection` 값을 반환합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool getInvertLevelDirection() const;



			/// @brief `startWindowLevel` 작업을 수행합니다.
			/// @param arg `arg` 인자를 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool startWindowLevel(const MouseEventArgs& arg);

			/// @brief `windowLevel` 작업을 수행합니다.
			/// @param arg `arg` 인자를 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool windowLevel(const MouseEventArgs& arg);

			/// @brief `endWindowLevel` 작업을 수행합니다.
			/// @param arg `arg` 인자를 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool endWindowLevel(const MouseEventArgs& arg);





		public:
			/// @brief `OnLeftButtonDown` 작업을 수행합니다.
			/// @param arg `arg` 인자를 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool OnLeftButtonDown(const MouseEventArgs& arg) override
			{
				return startWindowLevel(arg);
			}

			/// @brief `OnLeftButtonUp` 작업을 수행합니다.
			/// @param arg `arg` 인자를 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool OnLeftButtonUp(const MouseEventArgs& arg) override
			{
				return endWindowLevel(arg);
			}

			/// @brief `OnMouseMove` 작업을 수행합니다.
			/// @param arg `arg` 인자를 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool OnMouseMove(const MouseEventArgs& arg) override
			{
				return windowLevel(arg);
			}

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
			InteractorStyleImagePtr copy() const;


		protected:
			friend class cereal::access;


			template <typename OutputArchive>
			void save(OutputArchive& archive, const uint version) const;


			template <typename InputArchive>
			void load(InputArchive& archive, const uint version);


			void printSelf(std::wostream& os, Indent indent) const override;

		private:
			InteractorStyleImage();

		private:
			struct impl;
			std::unique_ptr<impl> m_impl;
		};
	}
}


rgRegisterSerializableClass(rg::viz::InteractorStyleImage, rg::viz::InteractorStyle, 0);
