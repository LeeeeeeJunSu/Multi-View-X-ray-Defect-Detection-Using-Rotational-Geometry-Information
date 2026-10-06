#ifndef __RIGEL_IMAGE_BASE_OBJECT__
#define __RIGEL_IMAGE_BASE_OBJECT__
///-------------------------------------------------------------------------------------------------
/// @file	RigelCore\RgImageBase.h

#pragma once
#include "RgObject.h"
#include "RgIndex.hpp"
#include "RgPoint.hpp"
#include "RgSize.hpp"
#include "RgVector.hpp"
#include "RgMatrix.hpp"
#include "RgBox.hpp"
#include "RgImageRegion.hpp"




namespace rg
{
	/// @ingroup CoreEnum
	/// @brief	Values that represent image formats.
	enum class ImageFormat
	{
		UnsignedChar,	///< 8 bits unsigned integer
		Short,			///< 16 bits signed integer
		UnsignedShort,	///< 16 bits unsigned integer
		Int,			///< 32 bits integer
		UnsignedInt,	///< 32 bits unsigned integer
		Float,			///< Single precision floating point
		RGBA,			///< RGBA
		RGB,			///< RGB
		Complex,		///< Complex number. It consists of real and imaginary part.
		Point1,			///< Point1. It consists of 1 float elements.
		Point2,			///< Point2. It consists of 2 float elements.
		Point3,			///< Point3. It consists of 3 float elements.
		Vector1,		///< Vector1. It consists of 1 float elements.
		Vector2,		///< Vector2. It consists of 2 float elements.
		Vector3,		///< Vector3. It consists of 3 float elements.
		Vector4,		///< Vector4. It consists of 4 float elements.

		Half,			///< Half Precision floating point
		Vector1h,		///< Vector1. It consists of 1 half float elements.
		Vector2h,		///< Vector2. It consists of 2 half float elements.
		Vector3h,		///< Vector3. It consists of 3 half float elements.
		Vector4h,		///< Vector4. It consists of 4 half float elements.

		Double,			///< Double precision floating point
	};




	///-------------------------------------------------------------------------------------------------
	///  @ingroup CoreClass
	/// @brief ImageBase
	///
	///	It is the base class for all image classes and gives Size , Origin, Spacing and Direction properties to all inherited objects.
	///		   
	///	 Property   |   Type				|              Description                                  |
	///	------------| ----------------------|---------------------------------------------------------- |
	///	Origin		| rg::Point<float,Dim>	| Image Origin position in physical coordinates				|
	///	Spacing		| rg::Vector<float,Dim>	| Physical spacing between Voxels							|
	///	Direction	| rg::Matrix<float,Dim,Dim>	| Direction cosine vectors in X, Y, Z directions.Direction vectors must be unit vectors of length 1.			|
	///	Size		| rg::Size<uint, Dim>		| Volume Size 												|
	///			
	///	Using the above information, the image object can be linked with physical coordinates to perform transformation between the two coordinates.
	///	
	///	@image html "RgImageBase3.png"
	/// @image latex "RgImageBase3.png" width=0.8\textwidth
	
	template <uint Dim>
	class RIGELCORE_API ImageBase : public Object
	{
	public:
		using Self = ImageBase; ///< The self
		using Pointer = std::shared_ptr<ImageBase> ;	///< The pointer
		using ConstPointer = std::shared_ptr<const ImageBase>;  ///< The constant pointer
		using SuperClass = Object;  ///< The super class

	public:
		using IndexType = Index<IndexValueType, Dim>;   ///< Type of the index
		using ImageRegionType = ImageRegion<uint, Dim>; ///< Type of the image region
		using ContinuousIndexType = Index<float, Dim>;  ///< Type of the continuous index
		using VectorType = Vector<float, Dim>;  ///< Type of the vector
		using PointType = rg::Point<float, Dim>;	///< Type of the point
		using SizeType = Size<SizeValueType, Dim>;  ///< Type of the size
		using OffsetType = Offset<OffsetValueType, Dim>;	///< Type of the offset
		using DirectionType = Matrix<float, Dim, Dim>;  ///< Type of the direction
		using HomogeneousMatrixType = Matrix<float, Dim + 1, Dim + 1>;  ///< Type of the homogeneous matrix
		

	public:
		static const uint Dimension = Dim;									///< The dimension
		static const uint SliceDimension = (Dimension - (Dimension > 1));   ///< The slice dimension

	public:
		///-------------------------------------------------------------------------------------------------
		/// @brief	Class name macro
		rgClassNameMacro(ImageBase);

	public:
		/// @brief	Destructor
		virtual ~ImageBase();

	public:

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets the size
		///
		/// @return	The size.

		__declspec(property(get = getSize))	const SizeType&	Size;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets the image size
		///
		/// @return	The size.

		const SizeType& getSize() const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets the image size
		///
		/// @return	The size.

		SizeType& getSize();


		__declspec(property(get = getOrigin, put = setOrigin))	PointType	Origin;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets the image origin
		///
		/// @return	The origin.

		const PointType& getOrigin() const;		

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets the image origin
		///
		/// @return	The origin.

		PointType& getOrigin();				

		///-------------------------------------------------------------------------------------------------
		/// @brief	Sets an image origin
		///
		/// @param	val	The value.

		void setOrigin(const PointType& val);	

		///-------------------------------------------------------------------------------------------------
		/// @brief	Sets an image origin
		///
		/// @param	val	The value.

		void setOrigin(const float val[Dim]);





		__declspec(property(get = getSpacing, put = setSpacing))	VectorType	Spacing;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets the image spacing
		///
		/// @return	The spacing.

		const VectorType& getSpacing() const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets the image spacing
		///
		/// @return	The spacing.

		VectorType& getSpacing();

		///-------------------------------------------------------------------------------------------------
		/// @brief	Sets a image spacing
		///
		/// @param	val	The value.

		void setSpacing(const VectorType& val);

		///-------------------------------------------------------------------------------------------------
		/// @brief	Sets a image spacing
		///
		/// @param	val	The value.

		void setSpacing(const float val[Dim]);

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets the direction cosine vectors as matrix
		///
		/// @return	The direction.

		__declspec(property(get = getDirection, put = setDirection))	DirectionType	Direction;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Sets a direction cosine vectors
		///
		/// @param	val	The value.

		void setDirection(const DirectionType& val);	

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets the direction cosine vectors
		///
		/// @return	The direction.

		const DirectionType& getDirection() const;	

		///-------------------------------------------------------------------------------------------------
		/// @brief	Sets direction cosine vector
		///
		/// @param	dim	The dim.
		/// @param	vec	The vector.

		void setDirectionVector(int dim, const VectorType& vec);

		///-------------------------------------------------------------------------------------------------
		/// @brief	Direction cosine vector for specified dimension (X, Y, Z)
		///
		/// @param	dim	The dim.
		///
		/// @return	The direction vector.

		VectorType getDirectionVector(int dim) const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets inverse direction cosine vectors
		///
		/// @return	The inverse direction.

		const DirectionType& getInverseDirection() const;





		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets image index
		///
		/// @return	The image index.

		uint		getImageIndex() const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Sets image index
		///
		/// @param	val	The value.

		void		setImageIndex(uint val);


		///-------------------------------------------------------------------------------------------------
		/// @brief	Returns a matrix that transforms from physical space to image pixel index space. 
		/// 		This is a Dim x Dim dimensional matrix and does not include offset shift.
		/// 		To get a matrix including offset shift, use the getPhysicalToIndexTransformHomogeneousMatrix function.
		///
		/// @return	The physical to index transform matrix.

		const DirectionType& getPhysicalToIndexTransformMatrix() const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Returns a matrix that transforms image pixel index space into physical space. 
		/// 		This is a Dim x Dim dimensional matrix and does not include offset shift.
		/// 		To get a matrix including offset shift, use the getIndexToPhysicalTransformHomogeneousMatrix function.
		///
		/// @return	The index to physical transform matrix.

		const DirectionType& getIndexToPhysicalTransformMatrix() const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Returns a matrix that transforms from physical space to image pixel index space.
		///
		/// @return	The physical to index transform homogeneous matrix.

		HomogeneousMatrixType getPhysicalToIndexTransformHomogeneousMatrix() const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Returns a matrix that transforms image pixel index space into physical space.
		///
		/// @return	The index to physical transform homogeneous matrix.

		HomogeneousMatrixType getIndexToPhysicalTransformHomogeneousMatrix() const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Converts input physical space coordinates to image pixel index space coordinates
		///
		/// @param	point	-  physical space coordinates
		///
		/// @return	Image pixel index corresponding to physical space coordinates

		typename Self::ContinuousIndexType transformPhysicalPointToIndex(const PointType& point) const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Converts input image pixel index space coordinates into physical space coordinates
		///
		/// @param	index	Image pixel index (Real Type)
		///
		/// @return	physical space coordinates

		typename Self::PointType transformIndexToPhysicalPoint(const ContinuousIndexType& index) const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Converts input image pixel index space coordinates into physical space coordinates
		///
		/// @param	index	index	Image pixel index (Real Type)
		/// @return	physical space coordinates

		typename Self::PointType transformIndexToPhysicalPoint(const IndexType& index) const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	The matrix given as an argument is additionally applied to the transformation matrix it has inside.
		/// 			As a result, direction cosine vectors and offset values for each dimension are transformed by this vector.
		///
		/// @param	mat	-  The matrix.

		void transformGeometry(const HomogeneousMatrixType& mat, RgImageCoordinateType coordinate = RgImageCoordinateType::RgPhysicalCoordinate);

		///-------------------------------------------------------------------------------------------------
		/// @brief	Calculate the Axis Aligned Bounding Box space surrounding the image object.
		///
		/// @return	Axis Aligned Bounding Box in Physical Space

		Box<float, Dim> getFOV() const;




		std::vector<rg::Point<float, Dim>> getCornerOfFOV() const;

	public:

		///-------------------------------------------------------------------------------------------------
		/// @brief	Tests if this const Self* is considered equal to another.
		///
		/// @param	rhs		The constant self* to compare to this object.
		///
		/// @return	True if the objects are considered equal, false if they are not.

		bool equals(const Self* rhs) const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Copy information of the given source. Copies properties related to physical
		/// 		transformation except for size. (Origin, Spacing, Direction)
		///
		/// @param	src	Source for the.

		void copyInformationOf(const Self* src);

	protected:
		/// @brief	Default constructor
		ImageBase();

	protected:
		friend class cereal::access;

		///-------------------------------------------------------------------------------------------------
		/// @brief	support serialization
		template <typename Archive>
		void save(Archive& archive, const uint version) const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	support serialization
		template <typename Archive>
		void load(Archive& archive, const uint version);

		///-------------------------------------------------------------------------------------------------
		/// @brief	Print self
		///
		/// @param        	os	  	The output stream.
		/// @param 		   	indent	The indent.

		virtual void printSelf(std::wostream& os, Indent indent) const;


	protected:
		void computeTransformMatrices() const;

	protected:
		PointType m_origin;			///< The origin
		VectorType m_spacing;		///< The spacing
		SizeType m_size;			///< The size
		DirectionType m_direction;  ///< The direction Cosine
		mutable DirectionType m_inverseDirection;	///< The inverse of the direction cosine
		uint m_ImageIndex;				///< Zero-based index of the image
		mutable DirectionType m_indexToPhysicalPoint;
		mutable DirectionType m_physicalPointToIndex;
		mutable bool m_validTransform;
	};



	


	///-------------------------------------------------------------------------------------------------
	/// @ingroup CoreClass
	/// @brief 	It is an object containing image information and is a concrete class derived from ImageBase. 
	///			(ImageBase object is an abstract object, so it is impossible to create an object.) 
	///			Often, only image information is needed rather than an actual image object.
	///			In this case, you can use the ImageInfo object.
	///			The ImageBase object is a base object, and the size of the image can be set only in the child object, 
	///			but the ImageInfo object has a function that can set the size so that complete image information can be expressed.
	///			
	///	@sa rg::ImageBase
	
	template <uint Dim>
	class RIGELCORE_API ImageInfo : public ImageBase<Dim>
	{
	public:
		using Self = ImageInfo<Dim>;							///< The self
		using Pointer = std::shared_ptr<Self>;					///< The pointer to the self
		using ConstPointer = std::shared_ptr<const ImageInfo>;  ///< The constant pointer to the self
		using SuperClass = ImageBase<Dim>;						///< The super class
		using SliceType = ImageInfo<SuperClass::SliceDimension>;
		using SliceTypePtr = typename SliceType::Pointer;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Create new macro
		/// 		
		rgNewMacro(Self);

		///-------------------------------------------------------------------------------------------------
		/// @brief	Class name macro

		rgClassNameMacro(ImageInfo);

	public:
		using IndexType = typename SuperClass::IndexType;						///< Type of the index
		using ImageRegionType = typename SuperClass::ImageRegionType; ///< Type of the image region
		using ContinuousIndexType = typename SuperClass::ContinuousIndexType;	///< Type of the continuous index
		using VectorType = typename SuperClass::VectorType;						///< Type of the vector
		using PointType = typename SuperClass::PointType;						///< Type of the point
		using SizeType = typename SuperClass::SizeType;							///< Type of the size
		using OffsetType = typename SuperClass::OffsetType;						///< Type of the offset
		using DirectionType = typename SuperClass::DirectionType;				///< Type of the direction
		using HomogeneousMatrixType = typename SuperClass::HomogeneousMatrixType;///< Type of the homogeneous matrix
		
	public:
		

	public:
		/// @brief	Destructor
		virtual ~ImageInfo() {}

	public:

		///-------------------------------------------------------------------------------------------------
		/// @brief	Fn: Pointer ImageInfo::copy() const;
		/// 		
		/// 		Copies this object.
		/// 		
		/// 		@return: A Pointer.
		///
		/// @return	A Pointer.

		Pointer copy() const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Copy of the given other.
		/// @param	other	-  Another instance to copy.

		void copyOf(const Self* other);

		///-------------------------------------------------------------------------------------------------
		/// @brief	Tests if this const Self* is considered equal to another.
		/// @param	other	The constant self* to compare to this object.
		///
		/// @return	True if the objects are considered equal, false if they are not.

		bool equals(const Self* other) const;

	protected:
		friend class cereal::access;

		///-------------------------------------------------------------------------------------------------
		/// @brief	support serialization

		template <typename Archive>
		void save(Archive& archive, const uint version) const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	support serialization

		template <typename Archive>
		void load(Archive& archive, const uint version);

	protected:
		/// @brief	Default constructor
		ImageInfo() {}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Copy constructor
		///
		/// @param	rhs	The right hand side.

		ImageInfo(const ImageInfo& rhs) = delete;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Assignment operator
		///
		/// @param	rhs	The right hand side.
		///
		/// @return	A shallow copy of this object.

		Self& operator=(const Self& rhs) = delete;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Equality operator
		///
		/// @param	rhs	The right hand side.
		///
		/// @return	True if the parameters are considered equivalent.

		bool operator==(const Self& rhs) const = delete;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Inequality operator
		///
		/// @param	rhs	The right hand side.
		///
		/// @return	True if the parameters are not considered equivalent.

		bool operator!=(const Self& rhs) const = delete;

	public:

		///-------------------------------------------------------------------------------------------------
		/// @brief	Sets a size. In the case of ImageInfo created from an image object that already
		/// 		exists, the Size has already been determined. However, there is no separate function
		/// 		to set the size of the ImageBase object, which is the parent object.
		///
		/// @param	val	Image size in pixels.

		void setSize(const SizeType& val);

		SliceTypePtr getSliceInfo(int i) const;

		SliceTypePtr createSlice(int i) const { return getSliceInfo(i); }

		Pointer createRoi(const IndexType& idx, const SizeType& size, bool cropIfNeeded = false);

		Pointer createRoi(const ImageRegionType& rgn, bool cropIfNeeded = false);
	};
}

rgRegisterSerializableClass(rg::ImageBase<1>, rg::Object, 0);
rgRegisterSerializableClass(rg::ImageBase<2>, rg::Object, 0);
rgRegisterSerializableClass(rg::ImageBase<3>, rg::Object, 0);

rgRegisterSerializableClass(rg::ImageInfo<1>, rg::ImageBase<1>, 0);
rgRegisterSerializableClass(rg::ImageInfo<2>, rg::ImageBase<2>, 0);
rgRegisterSerializableClass(rg::ImageInfo<3>, rg::ImageBase<3>, 0);

#endif