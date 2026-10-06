#pragma once


namespace rg
{

	rgPointerDeclaration(Histogram);

	/// @ingroup CoreClass
	/// @brief	A Histogram api.
	class RIGELCORE_API Histogram : public Object
	{
	public:
		using Self = Histogram; ///< The self

		///-------------------------------------------------------------------------------------------------
		/// @brief	Create new macro

		rgNewMacro(Self);

		///-------------------------------------------------------------------------------------------------
		/// @brief	Create new histogram with the given number bin
		///
		/// @param	numBin	Number of bins.
		///
		/// @return	A HistogramPtr.

		static HistogramPtr New(uint numBin);

		///-------------------------------------------------------------------------------------------------
		/// @brief	News
		///
		/// @param	numBin	Number of bins.
		/// @param	minBin	The minimum bin.
		/// @param	maxBin	The maximum bin.
		///
		/// @return	A HistogramPtr.

		static HistogramPtr New(uint numBin, float minBin, float maxBin);

		///-------------------------------------------------------------------------------------------------
		/// @brief	Class name macro

		rgClassNameMacro(Histogram);
		
	public:

		/// @brief	Destructor
		virtual ~Histogram();
		
	public:

		///-------------------------------------------------------------------------------------------------
		/// @brief	Creates this object
		///
		/// @param	numBin	Number of bins.

		void create(uint numBin);

		///-------------------------------------------------------------------------------------------------
		/// @brief	Creates this object
		///
		/// @param	numBin	Number of bins.
		/// @param	minBin	The minimum bin.
		/// @param	maxBin	The maximum bin.

		void create(uint numBin, float minBin, float maxBin);

		/// @brief	Clean up
		void cleanUp();

		///-------------------------------------------------------------------------------------------------
		/// @brief	Initialized this object
		///
		/// @return	True if it succeeds, false if it fails.

		bool initialized() const;

		/// @brief	Zeroes this object
		void zero();

	public:

		///-------------------------------------------------------------------------------------------------
		/// @brief	Tests if this HistogramPtr is considered equal to another
		///
		/// @param	other	The histogram pointer to compare to this object.
		///
		/// @return	True if the objects are considered equal, false if they are not.

		bool equals(HistogramPtr other) const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Copies this object
		///
		/// @return	A HistogramPtr.

		HistogramPtr copy() const;
		
	public:

		///-------------------------------------------------------------------------------------------------
		/// @brief	Number bins
		///
		/// @return	The total number of bins.

		uint numBins() const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Minimum bin
		///
		/// @return	A float.

		float minBin() const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Maximum bin
		///
		/// @return	A float.

		float maxBin() const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Bin interval
		///
		/// @return	A float.

		float binInterval() const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Bin range
		///
		/// @return	A float.

		float binRange() const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets a bin
		///
		/// @param	id	The identifier.
		///
		/// @return	The bin.

		float getBin(uint id) const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets bin identifier
		///
		/// @param	val	The value.
		///
		/// @return	The bin identifier.

		uint getBinID(float val) const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Sets bin range
		///
		/// @param	minVal	The minimum value.
		/// @param	maxVal	The maximum value.

		void setBinRange(float minVal, float maxVal);

		///-------------------------------------------------------------------------------------------------
		/// @brief	Maximum quart
		///
		/// @param	percentile	The percentile.
		///
		/// @return	A float.

		float maxQuart(float percentile) const;

	public:

		///-------------------------------------------------------------------------------------------------
		/// @brief	Total frequency
		///
		/// @return	The total number of frequency.

		uint64 totalFreq() const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Frequencies the given bin identifier
		///
		/// @param	binID	Identifier for the bin.
		///
		/// @return	An uint.

		uint freq(uint binID) const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Increase frequency
		///
		/// @param	binID	Identifier for the bin.
		///
		/// @return	An uint.

		uint increaseFreq(uint binID);

		///-------------------------------------------------------------------------------------------------
		/// @brief	Freqs
		///
		/// @param	binID	Identifier for the bin.
		/// @param	val  	The value.

		void freq(uint binID, uint val);

	public:

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets the pointer
		///
		/// @return	Null if it fails, else the pointer.

		const uint* getPtr() const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Downloads the given val
		///
		/// @param        	val	The value.

		void download(std::vector<uint>& val) const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Uploads the given value
		///
		/// @param        	val	The value.

		void upload(std::vector<uint>& val);

		///-------------------------------------------------------------------------------------------------
		/// @brief	Uploads the given value
		///
		/// @param	val	The value.

		void upload(const uint* val);

		///-------------------------------------------------------------------------------------------------
		/// @brief	Downloads the bins described by val
		///
		/// @param        	val	The value.

		void downloadBins(std::vector<float>& val) const;

		/// @brief	Dirties this object. 
		void dirty();

	public:
		friend class cereal::access;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Function for serialization 
		///
		/// @tparam	Archive	Type of the archive.
		/// @param        	archive	The archive.
		/// @param 		   	version	The version.

		template <typename Archive>
		void save(Archive& archive, const uint version) const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Function for deserialization
		///
		/// @tparam	Archive	Type of the archive.
		/// @param        	archive	The archive.
		/// @param 		   	version	The version.

		template <typename Archive>
		void load(Archive& archive, const uint version);


	protected:
		virtual void printSelf(std::wostream& os, Indent indent) const;


	private:
		/// @brief	Default constructor
		Histogram();

		uint* getInternalPtr();
		void* getGpuScratch(int devID) const;
		void setGpuScratch(int devID, void* scratch, void(*deleter)(int, void*));

		template<typename T, uint Dim>	friend class ImageHistogram;
		template<typename T, uint Dim>	friend class SampledImageHistogram;
		template<typename T, uint Dim>	friend class ImageColorHistogram;
	private:
		struct impl;
		std::unique_ptr<impl> m_impl; 
	};


}

