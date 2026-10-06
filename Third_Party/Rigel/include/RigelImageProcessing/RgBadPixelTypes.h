#pragma once

namespace rg
{
	enum class BadPixelTypes
	{
		BPT_SingleBadPixel, 
		BPT_BadPixelCluster, 
		BPT_BadLineCluster
	};

	rgPointerDeclaration(BadPixel);
	class RIGELIMAGEPROCESSING_API BadPixel : public Object
	{
	public:
		using Self = BadPixel;
		using Pointer = std::shared_ptr<Self>;
		rgClassNameMacro(BadPixel);

	public:
		virtual ~BadPixel(void);

	public:
		__declspec(property(get = getType)) rg::BadPixelTypes Type;
		rg::BadPixelTypes getType() const;

	protected:
		BadPixel(BadPixelTypes type);
		void printSelf(std::wostream& os, rg::Indent indent) const override;

	private:
		const BadPixelTypes m_type;
	};



	rgPointerDeclaration(BadLineCluster);
	class RIGELIMAGEPROCESSING_API BadLineCluster : public BadPixel
	{
	public:
		using Self = BadLineCluster;
		using Pointer = std::shared_ptr<Self>;
		rgNewMacro(Self);
		rgClassNameMacro(BadLineCluster);

	public:
		BadLineCluster(void);
		virtual ~BadLineCluster(void);

		bool horizontal() const;
		bool vertical() const;

		__declspec(property(get = getCoordinates, put = setCoordinates)) const std::vector<rg::int2>& Coordinates;
		const std::vector<rg::int2>& getCoordinates() const;
		void setCoordinates(const std::vector<rg::int2>& coords);

		__declspec(property(get = getNumOfPixels)) size_t NumOfPixels;
		size_t getNumOfPixels() const;


		void setEndpoints(const rg::int2& p1, const rg::int2& p2);

		__declspec(property(get = getPoint1)) rg::int2 Point1;
		rg::int2 getPoint1() const;

		__declspec(property(get = getPoint2)) rg::int2 Point2;
		rg::int2 getPoint2() const;

	protected:
		void printSelf(std::wostream& os, rg::Indent indent) const override;

	protected:
		struct impl;
		std::unique_ptr<impl> m_impl;
	};



	rgPointerDeclaration(BadPixelCluster);
	class RIGELIMAGEPROCESSING_API BadPixelCluster : public BadPixel
	{
	public:
		using Self = BadPixelCluster;
		using Pointer = std::shared_ptr<Self>;
		rgNewMacro(Self);
		rgClassNameMacro(BadPixelCluster);

	public:
		BadPixelCluster(void);
		virtual ~BadPixelCluster(void);

		__declspec(property(get = getCoordinates)) const std::vector<rg::int2>& Coordinates;
		const std::vector<rg::int2>& getCoordinates() const;
		void setCoordinates(const std::vector<rg::int2>& coords, const RgSize2u& imgSize);

		__declspec(property(get = getClusterSize)) RgSize2u ClusterSize;
		RgSize2u getClusterSize() const;

		__declspec(property(get = getNumOfPixels)) size_t NumOfPixels;
		size_t getNumOfPixels() const;

		__declspec(property(get = getNumOfCKP)) size_t NumOfCKP;
		size_t getNumOfCKP() const;

		bool isRelevant() const { return getNumOfCKP() > 0; }
	
		__declspec(property(get = getCKPCoordinates)) const std::vector<rg::int2>& CKPCoordinates;
		const std::vector<rg::int2>& getCKPCoordinates() const;

	protected:
		void printSelf(std::wostream& os, rg::Indent indent) const override;

	protected:
		struct impl;
		std::unique_ptr<impl> m_impl;
	};



	rgPointerDeclaration(SingleBadPixel);
	class RIGELIMAGEPROCESSING_API SingleBadPixel : public BadPixel
	{
	public:
		using Self = SingleBadPixel;
		using Pointer = std::shared_ptr<Self>;
		rgNewMacro(Self);
		rgClassNameMacro(SingleBadPixel);

	public:
		SingleBadPixel(void);
		virtual ~SingleBadPixel(void);

		__declspec(property(get = getCoordinate, put = setCoordinate)) rg::int2 Coordinate;
		rg::int2 getCoordinate() const;
		void setCoordinate(const rg::int2& coord);

	protected:
		void printSelf(std::wostream& os, rg::Indent indent) const override;

	protected:
		rg::int2 m_coord;
	};
}
