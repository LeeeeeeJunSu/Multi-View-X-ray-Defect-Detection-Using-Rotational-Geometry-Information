///-------------------------------------------------------------------------------------------------
/// @file	RigelImageProcessing\RgBadPixelMap.h
///
/// @brief	Declares the bad pixel map class

#pragma once



/// @brief	namespace for rigel library.

namespace rg
{
	/// @ingroup IPEnum
	/// @brief PixelDefectType
	///
	/// @details
	/// 	0x01 ~ 0x04 는 보정 방법을 정하는 defect 비트이고 서로 조합될 수 있다
	/// 	(예: 가로 라인과 세로 라인의 교차점은 BadHLine | BadVLine 이다).
	/// 	0x08 은 defect 의 종류만 알려 주는 분류 비트이며 보정 방법을 바꾸지 않는다.
	///
	/// 	불변식: NonUniform 은 분류 비트이며 항상 defect 비트(BadPixel / BadHLine /
	/// 	BadVLine) 중 하나 이상과 함께 켜진다. 단독으로 켜지지 않는다.
	enum class PixelDefectType
	{
		Normal	 	= 0x00,	///< Not defective pixel
		BadPixel 	= 0x01,	///< Bad pixel
		BadHLine 	= 0x02,	///< Horizontal bad line
		BadVLine 	= 0x04,	///< Vertical bad line
		NonUniform	= 0x08	///< Classification only. Flat field response is non-uniform.
	};

	/// @ingroup IPFunction
	/// @brief	두 PixelDefectType 의 비트를 합친다.
	/// @param	lhs	왼쪽 값.
	/// @param	rhs	오른쪽 값.
	/// @return	두 값의 비트합.
	constexpr PixelDefectType operator|(PixelDefectType lhs, PixelDefectType rhs)
	{
		return static_cast<PixelDefectType>(static_cast<int>(lhs) | static_cast<int>(rhs));
	}

	/// @ingroup IPFunction
	/// @brief	두 PixelDefectType 의 공통 비트를 남긴다.
	/// @param	lhs	왼쪽 값.
	/// @param	rhs	오른쪽 값.
	/// @return	두 값의 비트곱.
	constexpr PixelDefectType operator&(PixelDefectType lhs, PixelDefectType rhs)
	{
		return static_cast<PixelDefectType>(static_cast<int>(lhs) & static_cast<int>(rhs));
	}


	rgPointerDeclaration(BadPixelMap);

	///-------------------------------------------------------------------------------------------------
	/// @ingroup IPClass
	/// @brief	Bad Pixel Map is array of unsigned short elements. each elements is consisted from 0
	/// 		~ 3 Bits : PixelDefectType 4 ~ 7 Bits : Correction Methods 8 ~ 15 Bits: Sampling Info

	class RIGELIMAGEPROCESSING_API BadPixelMap : public Object
	{
	public:
		using Self = BadPixelMap;
		using Pointer = BadPixelMapPtr;
		using MapPixelType = ushort;
		using MapImage = Image<MapPixelType, 2>;
		using MapImagePtr = Image<MapPixelType, 2>::Pointer;

		///-------------------------------------------------------------------------------------------------
		/// @brief	rgClassNameMacro define getClassName()

		rgClassNameMacro(BadPixelMap);

		///-------------------------------------------------------------------------------------------------
		/// @brief	rgNewMacro

		rgNewMacro(BadPixelMap);

		///-------------------------------------------------------------------------------------------------
		/// @brief	Create new object
		///
		/// @param	width 	The width of bad pixel-map.
		/// @param	height	The height of bad pixel-map.
		///
		/// @return	A BadPixelMapPtr.

		static BadPixelMapPtr New(uint width, uint height);

		///-------------------------------------------------------------------------------------------------
		/// @brief	Create new object with the given size
		///
		/// @param	sz	The size of bad pixel-map.
		///
		/// @return	A BadPixelMapPtr.

		static BadPixelMapPtr New(const Size<uint,2>& sz);
			

	public:
		/// @brief	Destructor
		virtual ~BadPixelMap();

	public:

		///-------------------------------------------------------------------------------------------------
		/// @brief	이 map 이 읽혀 온 파일의 포맷 버전. 새로 만든 map 은 현재 포맷 버전이다.
		///		save 는 이 값과 무관하게 항상 현재 포맷 버전을 기록하므로, 구 판 파일을 읽은 뒤 저장하면
		///		객체는 읽은 버전을, 파일은 현재 버전을 갖는다.
		///
		/// @return	읽어 온 포맷 버전.

		int getVersion() const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Creates this object
		///
		/// @param	size	The size.

		void create(const RgSize2u& size);

		///-------------------------------------------------------------------------------------------------
		/// @brief	Creates this object
		///
		/// @param	width 	The width.
		/// @param	height	The height.

		void create(uint width, uint height);

		///-------------------------------------------------------------------------------------------------
		/// @brief	Clean up
		void cleanUp();

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets the size
		///
		/// @return	The size.

		RgSize2u getSize() const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets the width
		///
		/// @return	The width.

		uint getWidth() const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets the height
		///
		/// @return	The height.

		uint getHeight() const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Allocated this object
		///
		/// @return	True if it allocated.

		bool allocated() const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Creates an image
		///
		/// @param	memType	Type of the memory.
		/// @param	devID  	Identifier for the device.
		///
		/// @return	The new image.

		MapImagePtr createImage(RgMemType memType, int devID) const;

	public:

		///-------------------------------------------------------------------------------------------------
		/// @brief	Sets a pixel
		///
		/// @param	x	An uint to process.
		/// @param	y	An uint to process.

		void setPixel(uint x, uint y);

		///-------------------------------------------------------------------------------------------------
		/// @brief	Clears the pixel
		///
		/// @param	x	An uint to process.
		/// @param	y	An uint to process.

		void clearPixel(uint x, uint y);

		///-------------------------------------------------------------------------------------------------
		/// @brief	Marks a classification bit on an already defective pixel
		///
		/// @details
		/// 	분류 비트(현재는 PixelDefectType::NonUniform)만 켠다. defect 비트는 켜지 않으므로
		/// 	호출 전에 setPixel / setHorzLine / setVertLine 으로 해당 화소를 불량으로 만들어야
		/// 	한다. 분류 비트가 아닌 값을 넘기면 아무것도 하지 않는다.
		///
		/// @param	x			 	An uint to process.
		/// @param	y			 	An uint to process.
		/// @param	classification	The classification bit to set.

		void markClassification(uint x, uint y, PixelDefectType classification);

		///-------------------------------------------------------------------------------------------------
		/// @brief	Sets horizontal line
		///
		/// @param	y	An uint to process.

		void setHorzLine(uint y);

		///-------------------------------------------------------------------------------------------------
		/// @brief	Sets horizontal line
		///
		/// @param	y 	An uint to process.
		/// @param	sx	The sx.
		/// @param	ey	The ey.

		void setHorzLine(uint y, uint sx, uint ey);

		///-------------------------------------------------------------------------------------------------
		/// @brief	Clears the horizontal line described by y
		///
		/// @param	y	An uint to process.

		void clearHorzLine(uint y);

		///-------------------------------------------------------------------------------------------------
		/// @brief	Sets vertical line
		///
		/// @param	x	An uint to process.

		void setVertLine(uint x);

		///-------------------------------------------------------------------------------------------------
		/// @brief	Sets vertical line
		///
		/// @param	x 	An uint to process.
		/// @param	sy	The sy.
		/// @param	ey	The ey.

		void setVertLine(uint x , uint sy, uint ey);

		///-------------------------------------------------------------------------------------------------
		/// @brief	Clears the vertical line described by x
		///
		/// @param	x	An uint to process.

		void clearVertLine(uint x);

		///-------------------------------------------------------------------------------------------------
		/// @brief	Sets maximum cluster radius
		///
		/// @param	val	The value.

		void setMaximumClusterRadius(uchar val);

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets maximum cluster radius
		///
		/// @return	The maximum cluster radius.

		uchar getMaximumClusterRadius() const;

	public:

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets defect type
		///
		/// @details
		/// 	조합된 비트를 그대로 돌려준다. 예를 들어 라인 교차점은
		/// 	BadHLine | BadVLine 이고, NonUniform 으로 분류된 불량 화소는
		/// 	BadPixel | NonUniform 이다.
		///
		/// @param	x	An uint to process.
		/// @param	y	An uint to process.
		///
		/// @return	The defect type.

		PixelDefectType getDefectType(uint x, uint y) const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets defective pixel cluster radius
		///
		/// @param	x	An uint to process.
		/// @param	y	An uint to process.
		///
		/// @return	The defective pixel cluster radius.

		int getDefectivePixelClusterRadius(uint x, uint y) const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets defective line sampling offset
		///
		/// @param	x	An uint to process.
		/// @param	y	An uint to process.
		///
		/// @return	The defective line sampling offset.

		int2 getDefectiveLineSamplingOffset(uint x, uint y) const;

	public:

		///-------------------------------------------------------------------------------------------------
		/// @brief	Uploads the given data
		///
		/// @param	data	The data.

		void upload(const std::vector<MapPixelType>& data);

		///-------------------------------------------------------------------------------------------------
		/// @brief	Uploads the given data
		///
		/// @param	data	The data.

		void upload(const MapPixelType* data);

		///-------------------------------------------------------------------------------------------------
		/// @brief	Downloads the given data
		///
		/// @param        	data	The data.

		void download(std::vector<MapPixelType>& data);

		///-------------------------------------------------------------------------------------------------
		/// @brief	Downloads the given data
		///
		/// @param        	data	The data.

		void download(MapPixelType* data);

	public:

		///-------------------------------------------------------------------------------------------------
		/// @brief	equality
		///
		/// @param	other	The pointer to compare to this object.
		///
		/// @return	True if the objects are considered equal, false if they are not.

		bool equals(Pointer other) const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Copies this object
		///
		/// @return	A BadPixelMapPtr.

		BadPixelMapPtr copy() const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Copy of the given other
		///
		/// @param	other	Another instance to copy.

		void copyOf(Pointer other);

	protected:
		/// @brief	serialization / unserialization
		friend class cereal::access;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Saves
		///
		/// @tparam	putArchive	Type of the put archive.
		/// @param        	archive	The archive.
		/// @param 		   	version	The version.

		template <typename OutputArchive>
		void save(OutputArchive& archive, const uint version) const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Loads
		///
		/// @tparam	putArchive	Type of the put archive.
		/// @param        	archive	The archive.
		/// @param 		   	version	The version.

		template <typename InputArchive>
		void load(InputArchive& archive, const uint version);


	private:
		/// @brief	Default constructor
		BadPixelMap();

	private:
		struct impl;
		std::unique_ptr<impl> m_impl;
	};
}