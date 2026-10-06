#pragma once
#include "RigelImageProcessing/RgBadPixelMap.h"


namespace rg
{
	enum class BadPixelType : uint16_t 
	{
		Normal			= 0,
		Dead			= 1 << 0,
		OverResponding	= 1 << 1,
		UnderResponding = 1 << 2,
		NonUniform		= 1 << 3,
		Noisy			= 1 << 4,
		Lagging			= 1 << 5,
		BadNeighbor		= 1 << 6
	};

	struct SingleBadPixel
	{
	public:
		RgPoint2u xy;
		BadPixelType Type;
	};

	struct BadPixelCluster
	{
		std::vector<RgPoint2u> Pixels;
		std::vector<uint> CKPs;
		std::vector<BadPixelType> Types;
	};

	struct BadLine
	{
		RgPoint2u p1;
		RgPoint2u p2;
		std::vector<BadPixelType> Type;
		std::vector<RgPoint2u> AdjPixels;
		std::vector<BadPixelType> AdjTypes;
		bool vertical() const { return p1[0] == p2[0]; }
		bool horizontal() const { return p1[1] == p2[1]; }
	};


	rgPointerDeclaration(BpcAnalysisResult);
	class RIGELANALYSIS_API BpcAnalysisResult : public Object
	{
	public:
		using Self = BpcAnalysisResult;
		using Pointer = std::shared_ptr<Self>;
		rgNewMacro(Self);

	public:
		virtual ~BpcAnalysisResult(void);

	public:
		void printSelf(std::wostream& os, Indent indent = Indent()) const override;

		const std::vector<SingleBadPixel>& getSingleBadPixels() const;
		const std::vector<BadPixelCluster>& getBadPixelClusters() const;
		const std::vector<BadLine>& getBadLines() const;
		size_t getNumOfSingleBadPixels() const;
		size_t getNumOfBadPixelClusters() const;
		size_t getNumOfBadLines() const;
		size_t getNumOfTotalBadPixels() const;
		size_t getNumOfCKPs() const;
		RgSize2u getImageSize() const;
		size_t getNumOfBadPixels(BadPixelType type) const;
		BadPixelMapPtr createBadPixelMap() const;

	private:
		BpcAnalysisResult();
		friend class BpcAnalyzer;
		friend class SpatialClassifier;

	private:
		struct impl;
		std::unique_ptr<impl> m_impl;
	};



	struct BpcAnalysisParam
	{
		RgImage2usPtr m_offsetImage = nullptr;
		RgImage2usPtr m_flat50Image = nullptr;
		RgImage2usPtr m_lagImage = nullptr;
		float m_overRespondingRatio = 1.30f;
		float m_underRespondingRatio = 0.60f;
		float m_deadPixelRatio = 0.10f;
		float m_laggingRatio = 2.f;
		uint32_t m_minBadLineLength = 10;
	};


	class RIGELANALYSIS_API BpcAnalyzer
	{
	public:
		static BpcAnalysisResultPtr execute(const BpcAnalysisParam& param);
	};
}



inline rg::BpcAnalysisResultPtr rgBpcAnalyze(const rg::BpcAnalysisParam& param)
{
	return rg::BpcAnalyzer::execute(param);
}
