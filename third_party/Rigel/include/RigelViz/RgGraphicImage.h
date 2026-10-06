#pragma once
#include "RgGraphicBox.h"
#include "RigelCore/RgImage.h"


namespace rg
{
	namespace viz
	{
		rgPointerDeclaration(GraphicImage);

		/// @ingroup VizClass
		/// @brief `GraphicImage` 클래스는 ImageDisplay 위에 표시되는 그래픽 객체 또는 측정 annotation을 표현하는 클래스입니다.
		/// @details
		/// 좌표, 스타일, 선택 상태, 그리기 동작을 보관하여 영상 위의 ROI, 도형, 측정 결과를 일관된 방식으로 렌더링합니다.
		class RIGELVIZ_API GraphicImage : public GraphicBox
		{
		public:
			/// @brief `Self` 타입 별칭입니다.
			using Self = GraphicImage;
			/// @brief `Pointer` 타입 별칭입니다.
			using Pointer = GraphicImagePtr;

			rgClassNameMacro(GraphicImage);
			rgNewMacro(GraphicImage);

		public:
			/// @brief `GraphicImage` 객체가 보유한 리소스를 정리합니다.
			virtual ~GraphicImage();

			/// @brief `setImage` 값을 설정합니다.
			/// @param img `img` 인자를 전달합니다.
			void setImage(RgImage2rgbaPtr img);

			/// @brief `getImage` 값을 반환합니다.
			/// @return 요청한 객체 포인터를 반환합니다.
			RgImage2rgbaPtr getImage() const;

			/// @brief `setOpacity` 값을 설정합니다.
			/// @param val `val` 설정하거나 사용할 값을 전달합니다.
			void setOpacity(float val);
			/// @brief `getOpacity` 값을 반환합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			float getOpacity() const;

		public:
			/// @brief `copyBase` 작업을 수행합니다.
			/// @return 요청한 객체 포인터를 반환합니다.
			GraphicObjectPtr copyBase() const override;
			/// @brief `copy` 작업을 수행합니다.
			/// @return 요청한 객체 포인터를 반환합니다.
			GraphicImagePtr copy() const;
			/// @brief `copyOf` 작업을 수행합니다.
			/// @param rhs `rhs` 인자를 전달합니다.
			void copyOf(const GraphicImage* rhs);

		protected:
			friend class cereal::access;

			template <typename OutputArchive>
			void save(OutputArchive& archive, const uint version) const;

			template <typename InputArchive>
			void load(InputArchive& archive, const uint version);

		protected:
			void draw(DrawCommandCollection* cmdColl, viz::DisplayProperty* annProp, const RgMatrix3x3f& localToViewportTransform) override;

		protected:
			GraphicImage();
			GraphicImage(const RgBox2f& box);

		private:
			RgImage2rgbaPtr m_image;
			float m_opacity;
		};
	}
}

rgRegisterSerializableClass(rg::viz::GraphicImage, rg::viz::GraphicBox, 0);
