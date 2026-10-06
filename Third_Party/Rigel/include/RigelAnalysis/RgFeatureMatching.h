#pragma once
#include "RigelCore/RgMatrix.hpp"
#include "RgFeatureMatchingData.h"

namespace rg
{
	rgPointerDeclaration(IFeatureMatcher);
	rgPointerDeclaration(FeatureMatchingResult);
	rgPointerDeclaration(FeatureMatchingResultList);

	template <typename T>
	class RIGELANALYSIS_API IFeatureDetector
	{
	public:
		using Self = IFeatureDetector;
		using Pointer = std::shared_ptr<Self>;

	public:
		virtual void detectAndCompute(
			OUT rg::KeyPointList& keyPoints,
			rg::Image<T, 2>* image,
			const RgImageRegion2u& maskRegion) const = 0;

		virtual void detectAndCompute(
			OUT rg::KeyPointList& keyPoints,
			rg::Image<T, 2>* image) const = 0;
	};

	class RIGELANALYSIS_API IFeatureMatcher
	{
	public:
		using Self = IFeatureMatcher;
		using Pointer = std::shared_ptr<Self>;

	public:
		virtual rg::FeatureMatchingResultListPtr match(
			const rg::KeyPointList& refKeyPoints,
			const rg::KeyPointList& tarKeyPoints) const = 0;
	};




	template <typename T>
	class RIGELANALYSIS_API FeatureMatchingParam : public rg::Object
	{
	public:
		using Self = FeatureMatchingParam;
		using Pointer = std::shared_ptr<Self>;
		rgClassNameMacro(FeatureMatchingParam);
		rgNewMacro(Self);
		
	public:
		FeatureMatchingParam();
		virtual ~FeatureMatchingParam();

	public:
		void setTemplate(rg::Image<T, 2>* searchingRoiImage, const RgImageRegion2u& patternRegion);
		rg::Image<T, 2>* getSearchingRoiImage() const;
		const RgImageRegion2u& getPatternRegion() const;

		uint getFeatures() const;
		void setFeatures(uint val);

		uint getOctaveLayers() const;
		void setOctaveLayers(uint val);

		float getContrastThreshold() const;
		void setContrastThreshold(float val);

		float getEdgeThreshold() const;
		void setEdgeThreshold(float val);

		float getGaussianSigma() const;
		void setGaussianSigma(float val);

		uint getNumOfTransform() const;
		void setNumOfTransform(uint val);

		void train();

		rg::KeyPointList getReferenceKeyPoints() const;
		void getReferenceKeyPoints(rg::KeyPointList& keyPoints) const;

		const rg::IFeatureDetector<T>* getFeatureDetector() const;
		const rg::IFeatureMatcher* getFeatureMatcher() const;

	private:
		struct impl;
		std::unique_ptr<impl> m_impl;
	};



	class RIGELANALYSIS_API FeatureMatchingResult : public rg::Object
	{
	public:
		using Self = FeatureMatchingResult;
		using Pointer = std::shared_ptr<Self>;
		rgClassNameMacro(FeatureMatchingResult);
		rgNewMacro(Self);
		
	public:
		FeatureMatchingResult();
		virtual ~FeatureMatchingResult();

	public:
		void setFeatureKeyPoints(const rg::KeyPointList& keyPoints);
		const rg::KeyPointList& getFeatureKeyPoints() const;

		void setInlierMatches(const rg::MatchDescList& matches);
		const rg::MatchDescList& getInlierMatches() const;

		void setTransform(const RgMatrix3x3f& transform);
		const RgMatrix3x3f& getTransform() const;

		bool isMatchingFound() const;
		RgImage2rgbPtr getKeyPointImage(rg::BufferedImage<2>* inputImage) const;

	public:
		RgVec2f getEstimatedTranslation() const;
		float getEstimatedScale() const;
		float getEstimatedRotation() const; // returns in degree

	protected:
		void printSelf(std::wostream& os, Indent indent) const override;

	private:
		struct impl;
		std::unique_ptr<impl> m_impl;
	};



	class RIGELANALYSIS_API FeatureMatchingResultList : public rg::Collection<rg::FeatureMatchingResultPtr>
	{
	public:
		using Self = FeatureMatchingResultList;
		using Pointer = std::shared_ptr<Self>;
		rgClassNameMacro(FeatureMatchingResultList);
		rgNewMacro(Self);

	protected:
		FeatureMatchingResultList();
	public:
		virtual ~FeatureMatchingResultList();

	public:
		void setReferenceKeyPoints(const rg::KeyPointList& keyPoints);
		const rg::KeyPointList& getReferenceKeyPoints() const;

		RgImage2rgbPtr getReferenceKeyPointImage(rg::BufferedImage<2>* refImage) const;
		RgImage2rgbPtr getTargetKeyPointImage(uint idx, rg::BufferedImage<2>* tarImage) const;
		RgImage2rgbPtr getMatchingImage(uint idx, rg::BufferedImage<2>* refImage, rg::BufferedImage<2>* tarImage) const;

	private:
		struct impl;
		std::unique_ptr<impl> m_impl;
	};




	template <typename T>
	class RIGELANALYSIS_API FeatureMatching
	{
	public:
		static rg::FeatureMatchingResultListPtr execute(rg::Image<T, 2>* image, rg::FeatureMatchingParam<T>* param);
	};
}

RIGELANALYSIS_API std::ostream& operator<<(std::ostream& os, const rg::FeatureMatchingResult& val);
RIGELANALYSIS_API std::wostream& operator<<(std::wostream& os, const rg::FeatureMatchingResult& val);




template <typename T>
rg::FeatureMatchingResultListPtr rgFeatureMatching(rg::Image<T, 2>* image, rg::FeatureMatchingParam<T>* param)
{
	return rg::FeatureMatching<T>::execute(image, param);
}
