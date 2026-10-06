///-------------------------------------------------------------------------------------------------
/// @file	RigelImageProcessing\RgConvolutionKernel.h

#ifndef __RG_CONVOLTION_KERNEL_H__
#define __RG_CONVOLTION_KERNEL_H__



namespace rg
{
	/// @ingroup IPClass
	/// @brief	A class representing kernel data that can be used for convolution operations.
	/// 		
	template <unsigned int Dim>
	class RIGELIMAGEPROCESSING_API ConvolutionKernel
	{
	public:
		const unsigned int Dimensions = Dim;
	public:

		using IndexType = Index<uint, Dim>;
		using SizeType = Size<uint, Dim>;
		using PointType = Point<int, Dim>;

	public:
		/// @brief	Default constructor
		ConvolutionKernel();

		///-------------------------------------------------------------------------------------------------
		/// @brief	Constructor
		///
		/// @param	sz	   	The size.
		/// @param	dataptr	(Optional) The data pointer of convolution kernel array

		ConvolutionKernel(const SizeType& sz, const float* dataptr = nullptr);

		///-------------------------------------------------------------------------------------------------
		/// @brief	Copy constructor
		///
		/// @param	rhs	The right hand side.

		ConvolutionKernel(const ConvolutionKernel& rhs);

		/// @brief	Destructor
		~ConvolutionKernel();

		///-------------------------------------------------------------------------------------------------
		/// @brief	Assignment operator
		///
		/// @param	rhs	The right hand side.
		///
		/// @return	A shallow copy of this object.

		ConvolutionKernel& operator=(const ConvolutionKernel& rhs);

		///-------------------------------------------------------------------------------------------------
		/// @brief	Equality operator
		///
		/// @param	rhs	The right hand side.
		///
		/// @return	True if the parameters are considered equivalent.

		bool operator==(const ConvolutionKernel& rhs) const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	check if allocated this object
		///
		/// @return	True if it succeeds, false if it fails.

		bool allocated() const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Creates this object
		///
		/// @param	sz	The size.

		void create(const SizeType& sz);

		/// @brief	Clean up
		void cleanUp();

		///-------------------------------------------------------------------------------------------------
		/// @brief	return number of elements
		///
		/// @return	The total number of elements.

		const size_t numElems() const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets the size
		///
		/// @return	The size.

		const SizeType& getSize() const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets the anchor
		///
		/// @return	The anchor.

		const PointType& getAnchor() const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Sets an anchor
		///
		/// @param	val	The value.

		void setAnchor(const PointType& val);

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets an element
		///
		/// @param	idx	Zero-based index of the.
		///
		/// @return	The element.

		float getElem(const IndexType& idx) const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Sets an element
		///
		/// @param	idx	Zero-based index of the.
		/// @param	val	The value to set.

		void setElem(const IndexType& idx, float val);

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets flatten index
		///
		/// @param	idx	Zero-based index of the.
		///
		/// @return	The flatten index.

		size_t getFlattenIndex(const IndexType& idx) const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Array indexer operator
		///
		/// @param	idx	Zero-based index of the.
		///
		/// @return	The indexed value.

		float& operator[](int idx) { return data[idx]; }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Array indexer operator
		///
		/// @param	idx	Zero-based index of the.
		///
		/// @return	The indexed value.

		const float& operator[](int idx) const { return data[idx]; }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets data pointer
		///
		/// @return	Null if it fails, else the data pointer.

		const float* getDataPtr() const;

	public:
		PointType anchor;
		SizeType size;
		std::vector<float> data;
	};

	template<unsigned int Dim>
	RIGELIMAGEPROCESSING_API std::ostream & operator<<(std::ostream & os, const ConvolutionKernel<Dim > & kernel);
}

///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	create Convolution kernel
///
/// @tparam	Dim	Dimension of image.
/// @param 		   	size	The size.
/// @param        	data	The data.
///
/// @return	A rg::ConvolutionKernel&lt;Dim&gt;

template <unsigned int Dim>
RIGELIMAGEPROCESSING_API rg::ConvolutionKernel<Dim> rgConvolutionKernel(const rg::Size<unsigned int, Dim>& size, float* data);



#endif