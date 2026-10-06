#pragma once
#include "RgRadExDef.h"
#include "RigelImageProcessing/RgImageProcessingScratchBuffer.h"
#include "RigelRadEx/RgModelBasedScatterEstimator.h"
#include "RigelRadEx/RgBeamStopBasedScatterEstimator.h"



namespace rg
{
	namespace rad
	{
		rgPointerDeclaration(IScatterCorrectionParam);
		class RIGELRADEX_API IScatterCorrectionParam : public rg::Object
		{
		public:
			using Self = IScatterCorrectionParam;
			using Pointer = std::shared_ptr<Self>;
			rgClassNameMacro(IScatterCorrectionParam);

		public:
			virtual ~IScatterCorrectionParam();

		public:
			__declspec(property(get = getMethod)) rg::rad::ScatterCorrectionMethod Method;
			rg::rad::ScatterCorrectionMethod getMethod() const;

		protected:
			IScatterCorrectionParam(const rg::String& name, rg::rad::ScatterCorrectionMethod method);

		private:
			const rg::rad::ScatterCorrectionMethod m_method;
		};





		rgPointerDeclaration(UniformScatterCorrectionParam);
		class RIGELRADEX_API UniformScatterCorrectionParam : public rg::rad::IScatterCorrectionParam
		{
		public:
			using Self = UniformScatterCorrectionParam;
			using Pointer = std::shared_ptr<Self>;
			rgNewMacro(Self);
			rgClassNameMacro(UniformScatterCorrectionParam);

		public:
			UniformScatterCorrectionParam();
			virtual ~UniformScatterCorrectionParam();

		public:
			__declspec(property(get = getAirLevel, put = setAirLevel)) float AirLevel;
			void setAirLevel(float val);
			float getAirLevel() const;

			__declspec(property(get = getScatterToPrimaryRatio, put = setScatterToPrimaryRatio)) float ScatterToPrimaryRatio;
			void setScatterToPrimaryRatio(float val);
			float getScatterToPrimaryRatio() const;

		private:
			float m_airLevel = 65535.f;
			float m_spr = 0.f;
		};





		rgPointerDeclaration(ObjectScatterCorrectionScratchBuffer);
		rgPointerDeclaration(ObjectScatterCorrectionParameter);
		rgPointerDeclaration(ObjectScatterCorrectionParam);
		class RIGELRADEX_API ObjectScatterCorrectionParam : public rg::rad::IScatterCorrectionParam
		{
		public:
			using Self = ObjectScatterCorrectionParam;
			using Pointer = std::shared_ptr<Self>;
			rgNewMacro(Self);
			rgClassNameMacro(ObjectScatterCorrectionParam);

		public:
			ObjectScatterCorrectionParam();
			virtual ~ObjectScatterCorrectionParam();

		public:
			ObjectScatterCorrectionParameterPtr createParameter() const;
			ObjectScatterCorrectionScratchBufferPtr createScratchBuffer(RgImage2us* input) const;

		public:
			__declspec(property(get = getCorrectionCoefficients, put = setCorrectionCoefficients)) std::vector<float> Coefficients;
			void setCorrectionCoefficients(const std::vector<float>& val);
			const std::vector<float>& getCorrectionCoefficients() const;

			__declspec(property(get = getDownRegularizationFactor, put = setDownRegularizationFactor)) float DownRegularizationFactor;
			void setDownRegularizationFactor(float val);
			float getDownRegularizationFactor() const;

			__declspec(property(get = getDownSamplingFactor, put = setDownSamplingFactor)) uint DownSamplingFactor;
			void setDownSamplingFactor(uint val);
			uint getDownSamplingFactor() const;

			__declspec(property(get = getKernelScaleFactor, put = setKernelScaleFactor)) float KernelScaleFactor;
			void setKernelScaleFactor(float val);
			float getKernelScaleFactor() const;

			__declspec(property(get = getFreeThreshold, put = setFreeThreshold)) float FreeThreshold;
			void setFreeThreshold(float val);
			float getFreeThreshold() const;

		private:
			std::vector<float> m_coefficients;
			float m_downRegularizationFactor = 1.f;
			uint m_downSamplingFactor = 1;
			float m_kernelScaleFactor = 0.1f;
			float m_freeThreshold = 0.5f;
		};





		rgPointerDeclaration(DetectorScatterCorrectionParam);
		class RIGELRADEX_API DetectorScatterCorrectionParam : public rg::rad::IScatterCorrectionParam
		{
		public:
			using Self = DetectorScatterCorrectionParam;
			using Pointer = std::shared_ptr<Self>;
			rgNewMacro(Self);
			rgClassNameMacro(DetectorScatterCorrectionParam);

		public:
			DetectorScatterCorrectionParam();
			virtual ~DetectorScatterCorrectionParam();

		public:
			RgImage2fPtr createKernel(RgImage2us* input) const;
			rg::ScratchBuffer<RgComplex, 2> createScratchBuffer(RgImage2us* input) const;

		public:
			__declspec(property(get = getSigma, put = setSigma)) float Sigma;
			void setSigma(float val);
			float getSigma() const;

			__declspec(property(get = getAmplitude, put = setAmplitude)) float Amplitude;
			void setAmplitude(float val);
			float getAmplitude() const;

		private:
			float m_sigma = 1.f;
			float m_amplitude = 0.3f;
		};





		rgPointerDeclaration(AnalyticScatterCorrectionParam);
		class RIGELRADEX_API AnalyticScatterCorrectionParam : public rg::rad::IScatterCorrectionParam
		{
		public:
			using Self = AnalyticScatterCorrectionParam;
			using Pointer = std::shared_ptr<Self>;
			rgNewMacro(Self);
			rgClassNameMacro(AnalyticScatterCorrectionParam);

		public:
			AnalyticScatterCorrectionParam();
			virtual ~AnalyticScatterCorrectionParam();

		public:
			__declspec(property(get = getCoefficient, put = setCoefficient)) float Coefficient;
			void setCoefficient(float val);
			float getCoefficient() const;

		private:
			float m_coefficient = 0.f;
		};





		rgPointerDeclaration(ScatterModel);
		rgPointerDeclaration(ModelBasedScatterCorrectionParam);
		class RIGELRADEX_API ModelBasedScatterCorrectionParam : public rg::rad::IScatterCorrectionParam
		{
		public:
			using Self = ModelBasedScatterCorrectionParam;
			using Pointer = std::shared_ptr<Self>;
			using PixelType = ushort;
			using EstimatorPtr = typename rg::rad::ModelBasedScatterEstimator<PixelType>::Pointer;
			rgNewMacro(Self);
			rgClassNameMacro(ModelBasedScatterCorrectionParam);

		public:
			ModelBasedScatterCorrectionParam();
			virtual ~ModelBasedScatterCorrectionParam();

		public:
			EstimatorPtr createEstimator(rg::ImageInfo<2>::Pointer projInfo, RgMemType memType, int devID = 0) const;

		public:
			__declspec(property(get = getScatterModel, put = setScatterModel)) rg::rad::ScatterModelPtr ScatterModel;
			void setScatterModelPath(const rg::String& path);
			void setScatterModel(const rg::rad::ScatterModelPtr& model);
			rg::rad::ScatterModelPtr getScatterModel() const;

			__declspec(property(get = getNumIterations, put = setNumIterations)) uint NumIterations;
			void setNumIterations(uint val);
			uint getNumIterations() const;

			__declspec(property(get = getDownScaleFactor, put = setDownScaleFactor)) uint DownScaleFactor;
			void setDownScaleFactor(uint val);
			uint getDownScaleFactor() const;

			__declspec(property(get = getCoefficient, put = setCoefficient)) float Coefficient;
			void setCoefficient(float val);
			float getCoefficient() const;

			// scatter proportionality coefficient (0 이면 대칭 커널). theta(mm) 기준이라 단위는 1/mm.
			__declspec(property(get = getXi, put = setXi)) float Xi;
			void setXi(float val);
			float getXi() const;

			// theta 평활 시그마 (물리 mm, 0 이면 평활 없음, 권장 15mm)
			__declspec(property(get = getThicknessSmoothSigma, put = setThicknessSmoothSigma)) float ThicknessSmoothSigma;
			void setThicknessSmoothSigma(float val);
			float getThicknessSmoothSigma() const;

		private:
			rg::rad::ScatterModelPtr m_model;
			uint m_numIterations = 3;
			uint m_downScaleFactor = 1;
			float m_coefficient = 1.f;
			float m_xi = 0.f;
			float m_thicknessSmoothSigma = 0.f;
		};





		rgPointerDeclaration(StopperBasedScatterCorrectionParam);
		class RIGELRADEX_API StopperBasedScatterCorrectionParam : public rg::rad::IScatterCorrectionParam
		{
		public:
			using Self = StopperBasedScatterCorrectionParam;
			using Pointer = std::shared_ptr<Self>;
			using PixelType = ushort;
			using EstimatorPtr = typename rg::rad::BeamStopBasedScatterEstimator<PixelType>::Pointer;
			static Pointer New(rg::rad::BeamStopMethod method);
			rgClassNameMacro(StopperBasedScatterCorrectionParam);

		public:
			StopperBasedScatterCorrectionParam(rg::rad::BeamStopMethod method);
			virtual ~StopperBasedScatterCorrectionParam();

		public:
			EstimatorPtr createEstimator(rg::ImageInfo<2>::Pointer projInfo, RgMemType memType, int devID = 0) const;

		public:
			__declspec(property(get = getArrayPositions, put = setArrayPositions)) std::vector<RgPoint2f> ArrayPositions;
			void setArrayPositions(const std::vector<RgPoint2f>& val);
			const std::vector<RgPoint2f>& getArrayPositions() const;

			__declspec(property(get = getBeamStopRadius, put = setBeamStopRadius)) float BeamStopRadius;
			void setBeamStopRadius(float val);
			float getBeamStopRadius() const;

			__declspec(property(get = getNumOfGrid, put = setNumOfGrid)) rg::int2 NumOfGrid;
			void setNumOfGrid(const rg::int2& val);
			rg::int2 getNumOfGrid() const;

			__declspec(property(get = getCoefficient, put = setCoefficient)) float Coefficient;
			void setCoefficient(float val);
			float getCoefficient() const;

		private:
			const rg::rad::BeamStopMethod m_beamStopMethod;
			std::vector<RgPoint2f> m_arrayPositions; // physical coordinates
			float m_beamStopRadius = 0.f; // physical size
			rg::int2 m_numOfGrid;
			float m_coefficient = 1.f;
		};


	}
}
