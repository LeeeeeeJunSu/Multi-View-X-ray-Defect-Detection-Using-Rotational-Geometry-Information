#pragma once
#include "RgObjectScatterCorrectionParameter.h"
#include "RigelRad/RgPriorImages.h"



namespace rg
{
	namespace rad
	{
		rgPointerDeclaration(ObjectScatterCorrectionParameterEstimationResults);
		class RIGELRADEX_API ObjectScatterCorrectionParameterEstimationResults : public Object
		{
		public:
			using Self = ObjectScatterCorrectionParameterEstimationResults;
			using Pointer = std::shared_ptr<Self>;
			rgNewMacro(Self);
			rgClassNameMacro(ObjectScatterCorrectionParameterEstimationResults);

		public:
			size_t numOfSlices() const;
			size_t numOfHistory() const;
			const ObjectScatterCorrectionParameterPtr getParameter(size_t idx) const;
			double getCost(size_t idx) const;
			RgImage2fPtr getImage(size_t idx, size_t sliceID) const;
			RgImage3fPtr getScatterMap() const;

		public:
			virtual ~ObjectScatterCorrectionParameterEstimationResults();

		private:
			friend class ObjectScatterCorrectionParameterEstimator;
			void printSelf(std::wostream& os, Indent indent) const override;
			void addResult(ObjectScatterCorrectionParameterPtr param, double costVal, const std::vector<RgImage2fPtr>& volList);

		private:
			ObjectScatterCorrectionParameterEstimationResults();

		private:
			struct impl;
			std::unique_ptr<impl> m_impl;
		};
		





		rgPointerDeclaration(ObjectScatterCorrectionParameterEstimator);
		class RIGELRADEX_API ObjectScatterCorrectionParameterEstimator : public Object
		{
		public:
			using Self = ObjectScatterCorrectionParameterEstimator;
			rgNewMacro(Self);
			rgClassNameMacro(ObjectScatterCorrectionParameterEstimator);

		public:
			virtual ~ObjectScatterCorrectionParameterEstimator();

		public:
			void setPriorImage(const std::vector<PriorImagePtr>& val);

			void setGeometry(ThreeDGeometryPtr val);
			ThreeDGeometryPtr getGeometry() const;

			float getScatterKernelScaleFactor() const;
			void setScatterKernelScaleFactor(float val);

			float getScatterFreeThreshold() const;
			void setScatterFreeThreshold(float val);

			uint getDownsamplingFactor() const;
			void setDownsamplingFactor(uint val);

			bool getForcePositiveParameter() const;
			void setForcePositiveParameter(bool val);

			void setShortScan(bool val);
			void setOffsetScan(bool val);

			void setNumberOfIteration(uint val);
			void setTruncationCorrectionFactor(float val);

		public:
			RgSignal<void(size_t iter, double score)> ProgressEvent;

		public:
			ObjectScatterCorrectionParameterEstimationResultsPtr execute(RgImage3usPtr transmission);
			ObjectScatterCorrectionParameterEstimationResultsPtr execute(RgImage3fPtr projection);

		private:
			ObjectScatterCorrectionParameterEstimationResultsPtr internal_execute(RgImage3fPtr transmission, ThreeDGeometryPtr geometry);

		private:
			ObjectScatterCorrectionParameterEstimator();

		private:
			struct impl;
			std::unique_ptr<impl> m_impl;
		};
	}
}