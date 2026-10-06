#pragma once
#include "RigelCore/RgPolynomial.hpp"
#include "RigelRad/RgPriorImages.h"
#include "RigelRad/RgProjectionLinearizationFunction.h"





namespace rg
{
	namespace rad
	{
		rgPointerDeclaration(ThreeDGeometry);

		rgPointerDeclaration(CuppingCorrectionParameterEstimatorResult);
		class RIGELRADEX_API CuppingCorrectionParameterEstimatorResult : public Object
		{
		public:
			using Self = CuppingCorrectionParameterEstimatorResult;
			using Pointer = std::shared_ptr<Self>;
			rgNewMacro(Self);
			rgClassNameMacro(CuppingCorrectionParameterEstimatorResult);

		public:
			size_t numOfSlices() const;
			size_t numOfHistory() const;
			const PolynomialFunction<float>& getParameter(size_t idx) const;
			double getCost(size_t idx) const;
			RgImage2fPtr getImage(size_t idx, size_t sliceID) const;
			PolynomialFunction<float> getLastParameter() const;
			const String& getStopConditionDescription() const;
			float getMeasuredProjectionMaximum() const;

		public:
			virtual ~CuppingCorrectionParameterEstimatorResult();

		private:
			CuppingCorrectionParameterEstimatorResult();

		private:
			friend class CuppingCorrectionParameterEstimator;
			void addResult(const PolynomialFunction<float>& x, double cost, const std::vector<RgImage3fPtr>& corredtedVols);
			void printSelf(std::wostream& os, Indent indent) const override;

		private:
			struct impl;
			std::unique_ptr<impl> m_impl;
		};


		rgPointerDeclaration(CuppingCorrectionParameterEstimator);
		class RIGELRADEX_API CuppingCorrectionParameterEstimator : public Object
		{
		public:
			using Self = CuppingCorrectionParameterEstimator;
			using Pointer = CuppingCorrectionParameterEstimatorPtr;
			rgNewMacro(Self);
			rgClassNameMacro(CuppingCorrectionParameterEstimator);

		public:
			virtual ~CuppingCorrectionParameterEstimator();

		public:
			void setPriorImage(const std::vector<PriorImagePtr>& val);

			void setGeometry(ThreeDGeometryPtr val);
			ThreeDGeometryPtr getGeometry() const;

			void setPolynomialOrder(uint val);
			uint getPolynomialOrder() const;

			void setShortScan(bool val);
			void setOffsetScan(bool val);

			void setNumberOfIteration(uint val);
		public:
			RgSignal<void(size_t iter, double score)> ProgressEvent;

		public:
			void setTruncationCorrectionFactor(float val);
			float getTruncationCorrectionFactor() const;
			CuppingCorrectionParameterEstimatorResultPtr execute(RgImage3fPtr projection);

		private:
			CuppingCorrectionParameterEstimator();

		private:
			struct impl;
			std::unique_ptr<impl> m_impl;
		};
	}
}
