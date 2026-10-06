#pragma once
#include "RigelRad/RgBeamHardeningCharacteristicFunction.h"





namespace rg
{
	namespace rad
	{
		rgPointerDeclaration(ThreeDGeometry);


		enum class BeamHardeningModel
		{
			PolynomialModel,
			BimodalEnergyModel
		};

		template <typename T>
		class RIGELRADEX_API BeamHardeningCurveEstimator : public Object
		{
		public:
			using Self = BeamHardeningCurveEstimator;
			using Pointer = std::shared_ptr<Self>;
			rgNewMacro(Self);
			rgClassNameMacro(BeamHardeningCurveEstimator);
			using Image2DPtr = typename rg::Image<T, 2>::Pointer;
			using Image3DPtr = typename rg::Image<T, 3>::Pointer;

		public:
			virtual ~BeamHardeningCurveEstimator();

		public:
			void setGeometry(ThreeDGeometryPtr val);
			ThreeDGeometryPtr getGeometry() const;

			void setPolynomialDegree(uint val);
			uint getPolynomialDegree() const;

			void setBinarizedVolume(Image3DPtr vol);
			typename Image3DPtr getBinarizedVolume();

			void setOutlierRemovalSensitivity(float val);
			float getOutlierRemovalSensitivity() const;

			double getMinimumEstimationThickness() const;
			void setMinimumEstimationThickness(double val);

			double getMaximumEstimationThickness() const;
			void setMaximumEstimationThickness(double val);

			bool getOffsetCorrection() const;
			void setOffsetCorreciton(bool val);

		public:
			RgSignal<void(float)> ProgressEvent;

		public:
			BeamHardeningCharacteristicFunctionPtr execute(BeamHardeningModel model, Image2DPtr projection, RgImage2bPtr maskOfProjection = nullptr);
			BeamHardeningCharacteristicFunctionPtr execute(BeamHardeningModel model, const std::vector<Image2DPtr>& projection, const std::vector<RgImage2bPtr>& maskOfProjection = std::vector<RgImage2bPtr>(), int numOfCluster = 1);

			std::vector<rg::Point<double, 2>> extractPoint(const std::vector<Image2DPtr>& projection, const std::vector<RgImage2bPtr>& maskOfProjection = std::vector<RgImage2bPtr>());
			void writeData(const String& dirname, const std::vector<Image2DPtr>& projection, const std::vector<RgImage2bPtr>& maskOfProjection);
		private:
			BeamHardeningCurveEstimator();

		private:
			struct impl;
			std::unique_ptr<impl> m_impl;
		};
	}
}