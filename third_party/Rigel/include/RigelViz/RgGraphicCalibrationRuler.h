#pragma once
#include "RgGraphicLineSegment.h"

namespace rg
{
	namespace viz
	{
		rgPointerDeclaration(GraphicCalibrationRuler);

		/// @ingroup VizClass
		/// @brief `GraphicCalibrationRuler` 클래스는 ImageDisplay 위에 표시되는 그래픽 객체 또는 측정 annotation을 표현하는 클래스입니다.
		/// @details
		/// 좌표, 스타일, 선택 상태, 그리기 동작을 보관하여 영상 위의 ROI, 도형, 측정 결과를 일관된 방식으로 렌더링합니다.
		class RIGELVIZ_API GraphicCalibrationRuler : public GraphicLineSegment
		{
		public:
			/// @brief `Self` 타입 별칭입니다.
			using Self = GraphicCalibrationRuler;
			/// @brief `Pointer` 타입 별칭입니다.
			using Pointer = GraphicCalibrationRulerPtr;

			rgClassNameMacro(GraphicCalibrationRuler);
			rgNewMacro(GraphicCalibrationRuler);

		public:
			/// @brief `GraphicCalibrationRuler` 객체가 보유한 리소스를 정리합니다.
			virtual ~GraphicCalibrationRuler();

			/// @brief `setTargetRealLength` 값을 설정합니다.
			/// @param val `val` 설정하거나 사용할 값을 전달합니다.
			void setTargetRealLength(float val);
			/// @brief `getTargetRealLength` 값을 반환합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			float getTargetRealLength() const;

			/// @brief `applyCalibration` 작업을 수행합니다.
			void applyCalibration();

		public:
			/// @brief `copyBase` 작업을 수행합니다.
			/// @return 요청한 객체 포인터를 반환합니다.
			GraphicObjectPtr copyBase() const override;
			/// @brief `copy` 작업을 수행합니다.
			/// @return 요청한 객체 포인터를 반환합니다.
			GraphicCalibrationRulerPtr copy() const;
			/// @brief `copyOf` 작업을 수행합니다.
			/// @param rhs `rhs` 인자를 전달합니다.
			void copyOf(const GraphicCalibrationRuler* rhs);

		protected:
			friend class cereal::access;

			template <typename OutputArchive>
			void save(OutputArchive& archive, const uint version) const;

			template <typename InputArchive>
			void load(InputArchive& archive, const uint version);

		private:
			GraphicCalibrationRuler();
			GraphicCalibrationRuler(const RgPoint2f& pt1, const RgPoint2f& pt2);

		private:
			float m_targetRealLength;
		};
	}
}

rgRegisterSerializableClass(rg::viz::GraphicCalibrationRuler, rg::viz::GraphicLineSegment, 0);
