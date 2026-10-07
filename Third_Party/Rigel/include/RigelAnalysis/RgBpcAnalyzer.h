#pragma once
#include "RigelCore/RgPointSet.h"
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
		/// 주변 값으로 보정할 수 없는 화소(Cluster Kernel Pixel). Pixels 에 대한 인덱스다.
		/// E2597 정의.
		std::vector<uint> CKPs;
		std::vector<BadPixelType> Types;
		/// Pixels 를 모두 감싸는 외접 사각형. index 가 좌상단, size 가 폭과 높이다.
		RgImageRegion2u Bounds = rgImageRegion2u(0, 0, 0, 0);

		/// CKP 가 하나라도 있으면 relevant(보정 불가) cluster 다. E2597 6.2.2 의 정의를 따른다.
		/// relevant/irrelevant 구분은 cluster 에만 적용하고 bad line 에는 쓰지 않는다.
		bool isRelevant() const { return false == CKPs.empty(); }

		/// E2597 6.2.2 의 명명 관례를 따르는 cluster 이름.
		/// 형태는 `<외접폭>x<외접높이> cluster<화소수>` 이고, relevant 면 `rel` 접두와 `-<CKP수>` 접미가 붙는다.
		/// 예: irrelevant `3x4 cluster7`, relevant `rel3x4 cluster7-2`.
		String name() const
		{
			String text = rgFormat(L"%ux%u cluster%u",
				Bounds.getSize()[0], Bounds.getSize()[1], (uint32_t)Pixels.size());
			if (false == isRelevant())
				return text;
			return String(L"rel") + text + rgFormat(L"-%u", (uint32_t)CKPs.size());
		}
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
		/// CKP 가 하나라도 있는 cluster 만 모은 목록. E2597 6.2.2 의 relevant 정의를 따른다.
		const std::vector<BadPixelCluster>& getRelevantClusters() const;
		/// CKP 가 하나도 없는 cluster 만 모은 목록. E2597 6.2.2 의 irrelevant 정의를 따른다.
		const std::vector<BadPixelCluster>& getIrrelevantClusters() const;
		const std::vector<BadLine>& getBadLines() const;
		size_t getNumOfSingleBadPixels() const;
		size_t getNumOfBadPixelClusters() const;
		/// getNumOfRelevantClusters() + getNumOfIrrelevantClusters() 는 getNumOfBadPixelClusters() 와 같다.
		size_t getNumOfRelevantClusters() const;
		size_t getNumOfIrrelevantClusters() const;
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
		/// Non-Uniform 으로 판정된 화소의 좌표 집합이다. 좌표는 영상 화소 인덱스이고 값은 쓰지 않는다.
		/// NU 는 FFC 의 10%/80% flat 촬영에서 나오고 나머지 분류는 여기 flat50 에서 나온 것이라,
		/// 한 bad pixel map 에 두 촬영의 결과를 합치는 셈이다. NU 판정 자체는 FFC 가 소유하며
		/// BPC 는 다시 판정하지 않는다. 크기는 m_flat50Image 와 같아야 하고, 범위 밖 좌표는 무시한다.
		/// memtype 은 생산자 것을 그대로 받아도 되며 여기서 host 로 내려받아 쓴다.
		RgPointDataSet2fPtr m_nonUniformPixels = nullptr;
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
