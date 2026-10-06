#pragma once
#include <functional>
#include "RigelCore/RgBox.hpp"
#include "RigelCore/RgSignal.hpp"
#include "RgFont.h"
#include "RgLineStyle.h"





namespace rg
{
	namespace viz
	{
		rgPointerDeclaration(AnnotationBinder);
		rgPointerDeclaration(MeasurementAnnotation);
		enum class MeasurementKind;
		/// @ingroup VizClass
		/// @brief `GraphicObject` 클래스의 전방 선언입니다.
		class GraphicObject;


		/// @ingroup VizClass
		/// @brief `MeasurementAnnotation` 클래스는 ImageDisplay 위에 표시되는 그래픽 객체 또는 측정 annotation을 표현하는 클래스입니다.
		/// @details
		/// 좌표, 스타일, 선택 상태, 그리기 동작을 보관하여 영상 위의 ROI, 도형, 측정 결과를 일관된 방식으로 렌더링합니다.
		class RIGELVIZ_API MeasurementAnnotation : public Object
		{
		public:
			/// @brief `Self` 타입 별칭입니다.
			using Self = MeasurementAnnotation;
			/// @brief `Super` 타입 별칭입니다.
			using Super = Object;

			rgNewMacro(Self);
			rgClassNameMacro(MeasurementAnnotation);


			/// @brief `New` 작업을 수행합니다.
			/// @param parent `parent` 인자를 전달합니다.
			/// @param binder `binder` 인자를 전달합니다.
			/// @return 요청한 객체 포인터를 반환합니다.
			static MeasurementAnnotationPtr New(GraphicObject* parent, AnnotationBinderPtr binder);

		public:
			/// @brief `MeasurementAnnotation` 객체가 보유한 리소스를 정리합니다.
			virtual ~MeasurementAnnotation();

		public:


			/// @brief `copy` 작업을 수행합니다.
			/// @return 요청한 객체 포인터를 반환합니다.
			MeasurementAnnotationPtr copy() const;


			/// @brief `copyOf` 작업을 수행합니다.
			/// @param rhs `rhs` 인자를 전달합니다.
			void copyOf(MeasurementAnnotationPtr rhs);


			/// @brief `equals` 작업을 수행합니다.
			/// @param rhs `rhs` 인자를 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool equals(const MeasurementAnnotation* rhs) const;

		public:


			/// @brief `contains` 조건의 만족 여부를 반환합니다.
			/// @param localPt `localPt` 인자를 전달합니다.
			/// @param localToDevTransform `localToDevTransform` 인자를 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool contains(const RgPoint2f& localPt, RgMatrix3x3f& localToDevTransform) const;


			/// @brief `intersect` 작업을 수행합니다.
			/// @param box `box` 인자를 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool intersect(const RgBox2f& box) const;

		public:


			/// @brief `move` 그래픽 객체의 기하 상태를 변경합니다.
			/// @param delta `delta` 인자를 전달합니다.
			void move(const RgVec2f& delta);


			/// @brief `moveLabel` 그래픽 객체의 기하 상태를 변경합니다.
			/// @param delta `delta` 인자를 전달합니다.
			void moveLabel(const RgVec2f& delta);

		public:


			/// @brief `setParent` 값을 설정합니다.
			/// @param val `val` 설정하거나 사용할 값을 전달합니다.
			void setParent(GraphicObject* val);


			/// @brief `getParent` 값을 반환합니다.
			/// @return 요청한 객체 포인터를 반환합니다.
			GraphicObject* getParent() const;


			/// @brief `getText` 값을 반환합니다.
			/// @return 요청한 객체 참조를 반환합니다.
			const String& getText() const;


			/// @brief `setText` 값을 설정합니다.
			/// @param val `val` 설정하거나 사용할 값을 전달합니다.
			void setText(const String& val);
			bool hasTextOverride() const { return m_flatTextOverride; }
			void clearTextOverride();
			/// @brief Binder prefix와 카드 행 label을 함께 변경합니다.
			void setPrefix(const String& val);
			/// @brief Measurement 표시 종류를 반환합니다.
			MeasurementKind getMeasurementKind() const;


			/// @brief `getAnnotationPoint` 값을 반환합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			RgPoint2f getAnnotationPoint() const;
			/// @brief legacy Binder가 계산한 원래 Measurement anchor를 반환합니다.
			RgPoint2f getStoredAnnotationPoint() const;


			/// @brief `setAnnotationPoint` 값을 설정합니다.
			/// @param val `val` 설정하거나 사용할 값을 전달합니다.
			void setAnnotationPoint(const RgVec2f& val);


			/// @brief `getLabelOffset` 값을 반환합니다.
			/// @return 요청한 객체 참조를 반환합니다.
			const RgVec2f& getLabelOffset() const;


			/// @brief `setLabelOffset` 값을 설정합니다.
			/// @param val `val` 설정하거나 사용할 값을 전달합니다.
			void setLabelOffset(const RgVec2f& val);


			/// @brief `getLabelPoint` 값을 반환합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			RgPoint2f getLabelPoint() const;


			/// @brief `getJustification` 값을 반환합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			Justification getJustification() const;


			/// @brief `setJustification` 값을 설정합니다.
			/// @param val `val` 설정하거나 사용할 값을 전달합니다.
			void setJustification(Justification val);


			/// @brief `getVerticalAlign` 값을 반환합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			VerticalAlign getVerticalAlign() const;


			/// @brief `setVerticalAlign` 값을 설정합니다.
			/// @param val `val` 설정하거나 사용할 값을 전달합니다.
			void setVerticalAlign(VerticalAlign val);


			/// @brief `setBoundingBoxSize` 값을 설정합니다.
			/// @param val `val` 설정하거나 사용할 값을 전달합니다.
			void setBoundingBoxSize(const RgSize2f& val);


			/// @brief `setBoundingBoxSize` 값을 설정합니다.
			/// @param x `x` 인자를 전달합니다.
			/// @param y `y` 인자를 전달합니다.
			void setBoundingBoxSize(float x, float y);


			/// @brief `getBoundingBoxSize` 값을 반환합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			RgSize2f getBoundingBoxSize() const;


			/// @brief `getBoundingBoxInDevCoord` 값을 반환합니다.
			/// @return 요청한 객체 참조를 반환합니다.
			const RgBox2f& getBoundingBoxInDevCoord() const;


			/// @brief `setBoundingBoxInDevCoord` 값을 설정합니다.
			/// @param val `val` 설정하거나 사용할 값을 전달합니다.
			void setBoundingBoxInDevCoord(const RgBox2f& val);


			/// @brief `getClosestPointFromAnnotationPoint` 값을 반환합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			RgPoint2f getClosestPointFromAnnotationPoint();


			/// @brief `getInteractive` 값을 반환합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool getInteractive() const;


			/// @brief `setInteractive` 값을 설정합니다.
			/// @param val `val` 설정하거나 사용할 값을 전달합니다.
			void setInteractive(bool val);

		public:


			/// @brief `setMeasureID` 값을 설정합니다.
			/// @param measureID `measureID` 인자를 전달합니다.
			void setMeasureID(int measureID);


			/// @brief `getMeasureID` 값을 반환합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			int getMeasureID() const;

		protected:
			friend class cereal::access;


			template <typename OutputArchive>
			void save(OutputArchive& archive, const uint version) const;


			template <typename InputArchive>
			void load(InputArchive& archive, const uint version);


			void printSelf(std::wostream& os, Indent indent) const override;

		public:


			/// @brief `OnOwnerChanged` 작업을 수행합니다.
			/// @param flag `flag` 인자를 전달합니다.
			void OnOwnerChanged(uint flag);

		protected:


			RgBox2f getBoundingBox() const;

			MeasurementAnnotation();

		private:
			friend class GraphicObject;

			/// @brief v0 GraphicObject에 attached된 legacy annotation에서 표시 스타일만 이전합니다.
			/// @details 저장된 text는 계산 캐시이므로 Binder 결과로 재설정하고, attached handle의 소유권과 위치는 유지합니다.
			void restoreAttachedLegacyV0State(const MeasurementAnnotation& legacy);


			MeasurementAnnotation(const MeasurementAnnotation& rhs) = delete;


			MeasurementAnnotation& operator=(const MeasurementAnnotation& rhs) = delete;

		protected:
			GraphicObject* m_parent;
			rg::SigConnectionPtr m_parentChangedConnection;
			int m_measureID;
			std::function<RgPoint2f()> getIndicatorPosition;
			std::function<float()> getMeasure;
			mutable RgPoint2f m_annotationPosition;
			RgVec2f m_labelOffset;
			mutable String m_text;
			bool m_flatTextOverride;
			RgSize2f m_boundingBoxSize;
			AnnotationBinderPtr m_annotationBinder;
			Justification	m_justification;
			VerticalAlign	m_verticalAlign;
			bool m_interactive;
			SigConnectionPtr m_conn;
			RgBox2f m_bboxInDevCoord;
		};
	}
}

rgRegisterSerializableClass(rg::viz::MeasurementAnnotation, rg::Object, 1);
