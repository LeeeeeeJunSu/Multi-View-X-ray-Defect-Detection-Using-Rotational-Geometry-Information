#pragma once
#include "RgGraphicRotatedBox.h"
#include "RigelCore/RgImage.h"


namespace rg
{
	namespace viz
	{
		rgPointerDeclaration(GraphicIntensityProfile);

		namespace detail
		{
			/// @ingroup VizFunction
			/// @brief `niceIntensityProfileRange` 작업을 수행합니다.
			/// @param profileData `profileData` 인자를 전달합니다.
			/// @param minVal `minVal` 설정하거나 사용할 값을 전달합니다.
			/// @param maxVal `maxVal` 설정하거나 사용할 값을 전달합니다.
			RIGELVIZ_API void niceIntensityProfileRange(const Image<float, 1>* profileData, float& minVal, float& maxVal);
		}

		/// @ingroup VizClass
		/// @brief `GraphicIntensityProfile` 클래스는 ImageDisplay 위에 표시되는 그래픽 객체 또는 측정 annotation을 표현하는 클래스입니다.
		/// @details
		/// 좌표, 스타일, 선택 상태, 그리기 동작을 보관하여 영상 위의 ROI, 도형, 측정 결과를 일관된 방식으로 렌더링합니다.
		class RIGELVIZ_API GraphicIntensityProfile : public GraphicRotatedBox
		{
		public:
			/// @brief `Self` 타입 별칭입니다.
			using Self = GraphicIntensityProfile;
			/// @brief `Pointer` 타입 별칭입니다.
			using Pointer = GraphicIntensityProfilePtr;

			rgClassNameMacro(GraphicIntensityProfile);
			rgNewMacro(GraphicIntensityProfile);

		public:
			/// @brief `GraphicIntensityProfile` 객체가 보유한 리소스를 정리합니다.
			virtual ~GraphicIntensityProfile();

			/// @brief `updateProfile` 표시 상태를 갱신합니다.
			void updateProfile();

			/// @brief `getProfileData` 값을 반환합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			Image<float, 1>::Pointer getProfileData() const;

			/// @brief `setGraphHeight` 값을 설정합니다.
			/// @param val `val` 설정하거나 사용할 값을 전달합니다.
			void setGraphHeight(float val);
			/// @brief `getGraphHeight` 값을 반환합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			float getGraphHeight() const;

			/// @brief `setIntensityRange` 값을 설정합니다.
			/// @param minVal `minVal` 설정하거나 사용할 값을 전달합니다.
			/// @param maxVal `maxVal` 설정하거나 사용할 값을 전달합니다.
			void setIntensityRange(float minVal, float maxVal);
			/// @brief `getIntensityRange` 값을 반환합니다.
			/// @param minVal `minVal` 설정하거나 사용할 값을 전달합니다.
			/// @param maxVal `maxVal` 설정하거나 사용할 값을 전달합니다.
			void getIntensityRange(float& minVal, float& maxVal) const;
			/// @brief `setAutoIntensityRange` 값을 설정합니다.
			/// @param val `val` 설정하거나 사용할 값을 전달합니다.
			void setAutoIntensityRange(bool val);
			/// @brief `getAutoIntensityRange` 값을 반환합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool getAutoIntensityRange() const;
			/// @brief `setProfileColor` 값을 설정합니다.
			/// @param val `val` 설정하거나 사용할 값을 전달합니다.
			void setProfileColor(rgba val);
			/// @brief `getProfileColor` 값을 반환합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			rgba getProfileColor() const;

		public:
			/// @brief `copyBase` 작업을 수행합니다.
			/// @return 요청한 객체 포인터를 반환합니다.
			GraphicObjectPtr copyBase() const override;
			/// @brief `copy` 작업을 수행합니다.
			/// @return 요청한 객체 포인터를 반환합니다.
			GraphicIntensityProfilePtr copy() const;
			/// @brief `copyOf` 작업을 수행합니다.
			/// @param rhs `rhs` 인자를 전달합니다.
			void copyOf(const GraphicIntensityProfile* rhs);

			/// @brief `move` 그래픽 객체의 기하 상태를 변경합니다.
			/// @param delta `delta` 인자를 전달합니다.
			void move(const RgVec2f& delta) override;
			/// @brief `transform` 작업을 수행합니다.
			/// @param mat `mat` 인자를 전달합니다.
			void transform(const RgMatrix3x3f& mat) override;
			/// @brief `setHandlePosition` 값을 설정합니다.
			/// @param id `id` 인자를 전달합니다.
			/// @param val `val` 설정하거나 사용할 값을 전달합니다.
			void setHandlePosition(int id, const RgPoint2f& val) override;
			/// @brief `getPropertyDescriptors` 값을 반환합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			std::vector<GraphicPropertyDescriptor> getPropertyDescriptors() const override;
			/// @brief `readProperty` 작업을 수행합니다.
			/// @param id `id` 인자를 전달합니다.
			/// @param value `value` 설정하거나 사용할 값을 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool readProperty(int id, GraphicPropertyValue& value) const override;
			/// @brief `writeProperty` 작업을 수행합니다.
			/// @param id `id` 인자를 전달합니다.
			/// @param value `value` 설정하거나 사용할 값을 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool writeProperty(int id, const GraphicPropertyValue& value) override;

		protected:
			friend class cereal::access;

			template <typename OutputArchive>
			void save(OutputArchive& archive, const uint version) const;

			template <typename InputArchive>
			void load(InputArchive& archive, const uint version);

		private:
			void draw(DrawCommandCollection* cmdColl, viz::DisplayProperty* annProp, const RgMatrix3x3f& localToViewportTransform) override;

		private:
			GraphicIntensityProfile();
			GraphicIntensityProfile(const RotatedBox& box);

		private:
			Image<float, 1>::Pointer m_profileData;
			float m_graphHeight;
			float m_minIntensity;
			float m_maxIntensity;
			bool m_autoIntensityRange;
			rgba m_profileColor;

			enum ProfilePropertyID
			{
				AutoIntensityRangeProperty = MeasureID::NumOfMeasureItem,
				MinIntensityProperty,
				MaxIntensityProperty,
				ProfileColorProperty
			};
		};
	}
}

rgRegisterSerializableClass(rg::viz::GraphicIntensityProfile, rg::viz::GraphicRotatedBox, 3);
