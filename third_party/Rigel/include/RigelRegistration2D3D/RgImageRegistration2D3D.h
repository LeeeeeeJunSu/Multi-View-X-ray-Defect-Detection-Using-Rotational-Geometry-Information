#pragma once
#include "RigelRad/RgThreeDGeometry.h"
#include "RgRegistration2D3DResult.h"



namespace rg
{
	template <typename T>
	class RIGELREGISTRATION2D3D_API ImageRegistration2D3D : public Object
	{
	public:
		using Self = ImageRegistration2D3D;
		using SuperClass = Object;
		using Pointer = std::shared_ptr<Self>;
		using ConstPointer = std::shared_ptr<const Self>;
		rgNewMacro(Self);
		rgClassNameMacro(ImageRegistration2D3D);

	public:
		using FixedImageType = Image<T, 2>;
		using FixedImagePointer = typename FixedImageType::Pointer;

		using MovingImageType = Image<T, 3>;
		using MovingImagePointer = typename  MovingImageType::Pointer;

		using RegionType = ImageRegion<uint, 2>;

	public:
		virtual ~ImageRegistration2D3D();

	public:
		void setInitialGeometry(rg::rad::ThreeDGeometryPtr initialGeometry);
		rg::rad::ThreeDGeometryPtr getInitialGeometry()const;

		void setScanFlag(RayCastParameterType id, bool val);
		bool getScanFlag(RayCastParameterType id) const;


		void setOptimizationType(OptimizationType val);
		OptimizationType  getOptimizationType() const;

		void setSimilarityMeasureType(SimilarityMeasureType val);
		SimilarityMeasureType getSimilarityMeasureType() const;

		void setFixedImage(FixedImagePointer val);
		FixedImagePointer getFixedImage() const;

		void setMovingImage(MovingImagePointer val);
		MovingImagePointer getMovingImage(int idx = 0) const;

		void setMovingImage(const std::vector<MovingImagePointer>& val);

		void updateFixedImage(FixedImagePointer val);
		//void updateMovingImage(MovingImagePointer val);

	public:
		// Sampling Strategy
		size_t getNumberOfFixedRegion() const;

		const RegionType& getFixedImageRegion(size_t idx) const;

		float getSamplingRatio(size_t idx) const;

		void addFixedImageRegion(const RegionType& region, float samplingRatio);

		bool getUseAllSamples() const;

		void setUseAllSamples(bool val);

	public:
		// Optimizer Parameter
		void setMaximumIteration(size_t val);

		size_t getMaximumIteration() const;

		void setStepLengthType(StepLengthType val);
		StepLengthType getStepLengthType() const;

		void setStopCriteria(StopCriteriaType type, float val);
		float getStopCriteria(StopCriteriaType type) const;

	public:
		void initialize();

		bool initialized();

		void cleanUp();

	public:
		typename Registration2D3DResult::Pointer run();


	protected:
		void printSelf(std::wostream& os, Indent indent) const override;

		ImageRegistration2D3D();

	private:
		ImageRegistration2D3D(const ImageRegistration2D3D& rhs) = delete;

		ImageRegistration2D3D& operator=(const ImageRegistration2D3D& rhs) = delete;

	private:
		struct impl;
		std::unique_ptr<impl> m_impl;
	};




}