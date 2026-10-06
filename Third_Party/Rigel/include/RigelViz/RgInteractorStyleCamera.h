#pragma once
#include "RgInteractorStyle.h"





namespace rg
{
	namespace viz
	{

		rgPointerDeclaration(InteractorStyleCamera);

		/// @ingroup VizEnum
		/// @brief `RgPanningDirectionConstant` 열거형은 RigelViz 표시 동작에 사용하는 선택 값을 정의합니다.
		enum RgPanningDirectionConstant {
			RgPanHorz, ///< RgPanHorz 옵션을 의미합니다.
			RgPanVert, ///< RgPanVert 옵션을 의미합니다.
			RgPanHorzAndVert ///< RgPanHorzAndVert 옵션을 의미합니다.
		};



		/// @ingroup VizEnum
		/// @brief `RgZoomingDirectionConstant` 열거형은 RigelViz 표시 동작에 사용하는 선택 값을 정의합니다.
		enum RgZoomingDirectionConstant {
			RgZoomHorz, ///< RgZoomHorz 옵션을 의미합니다.
			RgZoomVert, ///< RgZoomVert 옵션을 의미합니다.
			RgZoomHorzAndVert ///< RgZoomHorzAndVert 옵션을 의미합니다.
		};


		/// @ingroup VizClass
		/// @brief `InteractorStyleCamera` 클래스는 마우스와 키보드 입력에 대한 표시 화면의 상호작용 방식을 정의하는 클래스입니다.
		/// @details
		/// 선택, 생성, 이동, 확대, 픽셀 조회 같은 사용자 조작을 display와 graphic object에 전달하는 정책을 캡슐화합니다.
		class RIGELVIZ_API InteractorStyleCamera : public InteractorStyle
		{
		public:
			/// @brief `Self` 타입 별칭입니다.
			using Self = InteractorStyleCamera;


			rgNewMacro(Self);


			rgClassNameMacro(InteractorStyleCamera);

		public:
			/// @brief `InteractorStyleCamera` 객체가 보유한 리소스를 정리합니다.
			virtual ~InteractorStyleCamera();

		public:


			/// @brief `getPanningDirection` 값을 반환합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			RgPanningDirectionConstant getPanningDirection() const;


			/// @brief `setPanningDirection` 값을 설정합니다.
			/// @param val `val` 설정하거나 사용할 값을 전달합니다.
			void setPanningDirection(RgPanningDirectionConstant val);


			/// @brief `getZoomingDirection` 값을 반환합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			RgZoomingDirectionConstant getZoomingDirection() const;


			/// @brief `setZoomingDirection` 값을 설정합니다.
			/// @param val `val` 설정하거나 사용할 값을 전달합니다.
			void setZoomingDirection(RgZoomingDirectionConstant val);


			/// @brief `getZoomDelta` 값을 반환합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			float getZoomDelta() const;


			/// @brief `setZoomDelta` 값을 설정합니다.
			/// @param val `val` 설정하거나 사용할 값을 전달합니다.
			void setZoomDelta(float val);


			/// @brief `getMinZoom` 값을 반환합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			float getMinZoom() const;


			/// @brief `setMinZoom` 값을 설정합니다.
			/// @param val `val` 설정하거나 사용할 값을 전달합니다.
			void setMinZoom(float val);


			/// @brief `getMaxZoom` 값을 반환합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			float getMaxZoom() const;


			/// @brief `setMaxZoom` 값을 설정합니다.
			/// @param val `val` 설정하거나 사용할 값을 전달합니다.
			void setMaxZoom(float val);

		public:


			/// @brief `OnMiddleButtonDown` 작업을 수행합니다.
			/// @param arg `arg` 인자를 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool OnMiddleButtonDown(const MouseEventArgs& arg) override;


			/// @brief `OnMiddleButtonUp` 작업을 수행합니다.
			/// @param arg `arg` 인자를 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool OnMiddleButtonUp(const MouseEventArgs& arg) override;


			/// @brief `OnMouseMove` 작업을 수행합니다.
			/// @param arg `arg` 인자를 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool OnMouseMove(const MouseEventArgs& arg) override;


			/// @brief `OnMouseWheel` 작업을 수행합니다.
			/// @param arg `arg` 인자를 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool OnMouseWheel(const MouseEventArgs& arg) override;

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
			InteractorStyleCameraPtr copy() const;


		protected:
			friend class cereal::access;


			template <typename OutputArchive>
			void save(OutputArchive& archive, const uint version) const;


			template <typename InputArchive>
			void load(InputArchive& archive, const uint version);


			void printSelf(std::wostream& os, Indent indent) const override;

		protected:
			InteractorStyleCamera();

		private:
			struct impl;
			std::unique_ptr<impl> m_impl;
		};
	}
}

rgRegisterSerializableClass(rg::viz::InteractorStyleCamera, rg::viz::InteractorStyle, 0);
