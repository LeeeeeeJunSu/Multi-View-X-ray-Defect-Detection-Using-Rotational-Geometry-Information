#pragma once
#include "RgInteractorStyle.h"





namespace rg
{

	namespace viz
	{
		rgPointerDeclaration(InteractorStyleImageStack);


		/// @ingroup VizClass
		/// @brief `InteractorStyleImageStack` 클래스는 마우스와 키보드 입력에 대한 표시 화면의 상호작용 방식을 정의하는 클래스입니다.
		/// @details
		/// 선택, 생성, 이동, 확대, 픽셀 조회 같은 사용자 조작을 display와 graphic object에 전달하는 정책을 캡슐화합니다.
		class RIGELVIZ_API InteractorStyleImageStack : public InteractorStyle
		{
		public:
			/// @brief `Self` 타입 별칭입니다.
			using Self = InteractorStyleImageStack;
			rgNewMacro(Self);
			rgClassNameMacro(InteractorStyleImageStack);

		public:
			/// @brief `InteractorStyleImageStack` 객체가 보유한 리소스를 정리합니다.
			virtual ~InteractorStyleImageStack();

		public:


			/// @brief `open` 작업을 수행합니다.
			/// @param filenames `filenames` 인자를 전달합니다.
			void open(const std::vector<String>& filenames);


			/// @brief `openRawImages` 작업을 수행합니다.
			/// @param filenames `filenames` 인자를 전달합니다.
			/// @param width `width` 크기 또는 길이 값을 전달합니다.
			/// @param height `height` 크기 또는 길이 값을 전달합니다.
			/// @param fmt `fmt` 인자를 전달합니다.
			void openRawImages(const std::vector<String>& filenames, uint width, uint height, ImageFormat fmt);


			/// @brief `getImageFiles` 값을 반환합니다.
			/// @return 요청한 객체 참조를 반환합니다.
			const std::vector<String>& getImageFiles() const;


			/// @brief `numOfImages` 작업을 수행합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			size_t numOfImages() const;


			/// @brief `empty` 작업을 수행합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool empty() const;

		public:


			/// @brief `setInteractor` 값을 설정합니다.
			/// @param interactor `interactor` 인자를 전달합니다.
			void setInteractor(Interactor* interactor) override;


			/// @brief `interacting` 작업을 수행합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool interacting() const;


			/// @brief `getStartPosition` 값을 반환합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			RgPoint2f getStartPosition() const;


			/// @brief `getCurrentPosition` 값을 반환합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			RgPoint2f getCurrentPosition() const;


			/// @brief `getCurrentImageIndex` 값을 반환합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			int getCurrentImageIndex() const;


			/// @brief `setCurrentImageIndex` 값을 설정합니다.
			/// @param idx `idx` 인자를 전달합니다.
			void setCurrentImageIndex(int idx);


			/// @brief `setNormalizationFactor` 값을 설정합니다.
			/// @param val `val` 설정하거나 사용할 값을 전달합니다.
			void setNormalizationFactor(float val);


			/// @brief `getNormalizationFactor` 값을 반환합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			float getNormalizationFactor() const;


			/// @brief `permuteImageIndex` 작업을 수행합니다.
			/// @param val `val` 설정하거나 사용할 값을 전달합니다.
			void permuteImageIndex(bool val);


			/// @brief `permuteImageIndex` 작업을 수행합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool permuteImageIndex() const;


			/// @brief `enableKeyEvent` 작업을 수행합니다.
			/// @param val `val` 설정하거나 사용할 값을 전달합니다.
			void enableKeyEvent(bool val);


			/// @brief `enableKeyEvent` 작업을 수행합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool enableKeyEvent() const;

		public:


			/// @brief `OnLeftButtonDown` 작업을 수행합니다.
			/// @param arg `arg` 인자를 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool OnLeftButtonDown(const MouseEventArgs& arg) override;


			/// @brief `OnLeftButtonUp` 작업을 수행합니다.
			/// @param arg `arg` 인자를 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool OnLeftButtonUp(const MouseEventArgs& arg) override;


			/// @brief `OnMouseMove` 작업을 수행합니다.
			/// @param arg `arg` 인자를 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool OnMouseMove(const MouseEventArgs& arg) override;


			/// @brief `OnKeyDown` 작업을 수행합니다.
			/// @param arg `arg` 인자를 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool OnKeyDown(const KeyboardEventArgs& arg) override;


			/// @brief `OnMouseWheel` 작업을 수행합니다.
			/// @param arg `arg` 인자를 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool OnMouseWheel(const MouseEventArgs& arg) override;
		public:
			/// @brief `ImageChangedEvent` 값을 저장합니다.
			RgFastSignal<void(int, String)> ImageChangedEvent;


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
			InteractorStyleImageStackPtr copy() const;


		protected:
			friend class cereal::access;


			template <typename OutputArchive>
			void save(OutputArchive& archive, const uint version) const;


			template <typename InputArchive>
			void load(InputArchive& archive, const uint version);


			void printSelf(std::wostream& os, Indent indent) const override;

		private:
			InteractorStyleImageStack();

		private:
			struct impl;
			std::unique_ptr<impl> m_impl;
		};
	}
}

rgRegisterSerializableClass(rg::viz::InteractorStyleImageStack, rg::viz::InteractorStyle, 0);
