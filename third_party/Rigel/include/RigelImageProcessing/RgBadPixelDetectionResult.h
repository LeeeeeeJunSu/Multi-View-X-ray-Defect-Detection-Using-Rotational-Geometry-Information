#pragma once
#include "RgBadPixelTypes.h"
#include "RgBadPixelMap.h"

namespace rg
{
	rgPointerDeclaration(BadPixelDetectionResult);
	class RIGELIMAGEPROCESSING_API BadPixelDetectionResult : public Object
	{
	public:
		using Self = BadPixelDetectionResult;
		using Pointer = std::shared_ptr<Self>;
		rgNewMacro(Self);
		rgClassNameMacro(BadPixelDetectionResult);

	public:
		virtual ~BadPixelDetectionResult(void);
		
		rg::BadPixelMapPtr createBadPixelMap() const;

	public:
		__declspec(property(get = getLineClusters)) const std::vector<BadLineClusterPtr>& LineClusters;
		const std::vector<BadLineClusterPtr>& getLineClusters() const;

		__declspec(property(get = getSinglePixels)) const std::vector<SingleBadPixelPtr>& SinglePixels;
		const std::vector<SingleBadPixelPtr>& getSinglePixels() const;

		__declspec(property(get = getIrrelevantClusters)) const std::vector<BadPixelClusterPtr>& IrrelevantClusters;
		const std::vector<BadPixelClusterPtr>& getIrrelevantClusters() const;

		__declspec(property(get = getRelevantClusters)) const std::vector<BadPixelClusterPtr>& RelevantClusters;
		const std::vector<BadPixelClusterPtr>& getRelevantClusters() const;

		void addLineCluster(BadLineClusterPtr val);
		void addSinglePixel(SingleBadPixelPtr val);
		void addPixelCluster(BadPixelClusterPtr val);

	public:
		size_t getNumOfTotalBadPixels() const;

		__declspec(property(get = getNumOfTotalDetections)) size_t NumTotalDetections;
		size_t getNumOfTotalDetections() const;

		__declspec(property(get = getNumOfBadLines)) size_t NumBadLines;
		size_t getNumOfBadLines() const;

		__declspec(property(get = getNumOfSinglePixels)) size_t NumSinglePixels;
		size_t getNumOfSinglePixels() const;

		__declspec(property(get = getNumOfPixelClusters)) size_t NumPixelClusters; // irrCluster + RelCluster
		size_t getNumOfPixelClusters() const;

		__declspec(property(get = getNumOfIrrelevantClusters)) size_t NumIrrelevantClusters;
		size_t getNumOfIrrelevantClusters() const;

		__declspec(property(get = getNumOfRelevantClusters)) size_t NumRelevantClusters;
		size_t getNumOfRelevantClusters() const;

		__declspec(property(get = getClassifiedPixels, put = setClassifiedPixels)) RgImage2bPtr ClassifiedPixels;
		RgImage2bPtr getClassifiedPixels() const;
		void setClassifiedPixels(RgImage2bPtr data);

		__declspec(property(get = getImageSize, put = setImageSize)) RgSize2u ImageSize;
		RgSize2u getImageSize() const;
		void setImageSize(const RgSize2u& size);

	protected:
		BadPixelDetectionResult(void);
		void printSelf(std::wostream& os, rg::Indent indent) const override;

	private:
		struct impl;
		std::unique_ptr<impl> m_impl;
	};
}
