///-------------------------------------------------------------------------------------------------
/// @file	RigelCore\RgPointSet.h

#pragma once
#include "RgPoint.hpp"



namespace rg
{
	///-------------------------------------------------------------------------------------------------
	/// @ingroup CoreClass
	/// @brief	PointSet is a class that expresses a set of Points and can be created by selecting
	/// 		between Host and GPU memory.
	///
	/// @tparam	Dim	Dimension of the point

	template <typename PointElemType, uint Dim>
	class RIGELCORE_API PointSet : public Object
	{
	public:
		using Self = PointSet;  ///< The self
		using PointType = Point<PointElemType, Dim>;	///< Type of the point
		using Pointer = std::shared_ptr<Self>;  ///< The pointer
		using ConstPointer = std::shared_ptr<const Self>;   ///< The constant pointer

	public:

		///-------------------------------------------------------------------------------------------------
		/// @brief	News
		///
		/// @param	MemType	Type of the memory.
		/// @param	DevID  	Identifier for the device ID.
		///
		/// @return	A Pointer.

		static Pointer New(RgMemType MemType, int DevID);

		///-------------------------------------------------------------------------------------------------
		/// @brief	News
		///
		/// @param	MemType	Type of the memory.
		/// @param	size   	The size.
		/// @param	DevID  	Identifier for the device ID.
		///
		/// @return	A Pointer.

		static Pointer New(RgMemType MemType, size_t size, int DevID);

		///-------------------------------------------------------------------------------------------------
		/// @brief	class name macro
		rgClassNameMacro(PointSet);

	public:
		/// @brief	Destructor
		virtual ~PointSet();

	public:

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets memory type
		///
		/// @return	The memory type.

		RgMemType getMemType() const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets device identifier
		///
		/// @return	The device identifier.

		uint getDeviceID() const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets the dimensions between 1 to 3
		///
		/// @return	The dimensions.

		uint getDimensions() const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets the size
		///
		/// @return	A size_t.

		size_t size() const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Allocated this object
		///
		/// @return	True if it succeeds, false if it fails.

		bool allocated() const;

	public:

		///-------------------------------------------------------------------------------------------------
		/// @brief	Resizes
		///
		/// @param	size		The size.
		/// @param	fillZero	(Optional) True to fill zero.

		virtual void resize(size_t size, bool fillZero = true);

		/// @brief	Clears this object to its blank/initial state
		virtual void clear();

	public:

		///-------------------------------------------------------------------------------------------------
		/// @brief	Tests if this Self* is considered equal to another
		///
		/// @param        	other	The self* to compare to this object.
		///
		/// @return	True if the objects are considered equal, false if they are not.

		virtual bool equals(Self* other) const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Tests if this Pointer is considered equal to another
		///
		/// @param	other	The pointer to compare to this object.
		///
		/// @return	True if the objects are considered equal, false if they are not.

		bool equals(Pointer other) const { return equals(other.get()); }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Copies this object
		///
		/// @return	A Pointer.

		Pointer copy() const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Copy of the given other
		///
		/// @param	other	Another instance to copy.

		virtual void copyOf(const Self* other);

		///-------------------------------------------------------------------------------------------------
		/// @brief	Copy of the given other
		///
		/// @param	other	Another instance to copy.

		void copyOf(Pointer other) { return copyOf(other.get()); }



	public:

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets point pointer
		///
		/// @return	Null if it isn't allocated, else the point pointer.

		PointType* getPointPtr();

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets point pointer
		///
		/// @return	Null if it isn't allocated, else the point pointer.

		const PointType* getPointPtr() const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets point pointer
		///
		/// @param	idx	Zero-based index of the.point set.
		///
		/// @return	Null if it isn't allocated, else the point pointer.

		PointType* getPointPtr(size_t idx);

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets point pointer
		///
		/// @param	idx	Zero-based index of the.point set.
		///
		/// @return	Null if it isn't allocated, else the point pointer.

		const PointType* getPointPtr(size_t idx) const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets a point
		///
		/// @param	idx	Zero-based index of the point set.
		///
		/// @return	The point.

		PointType getPoint(size_t idx) const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Sets a point
		///
		/// @param	idx	Zero-based index of the point set.
		/// @param	val	The value.

		void setPoint(size_t idx, const PointType& val);

	public:

		///-------------------------------------------------------------------------------------------------
		/// @brief	Uploads the points
		///
		/// @param	points  	The points.
		/// @param	dstIdx  	(Optional) Zero-based index of the destination .
		/// @param	numOfPts	(Optional) Number of points.

		void uploadPoints(const PointType* points, size_t dstIdx = 0, size_t numOfPts = 0);

		///-------------------------------------------------------------------------------------------------
		/// @brief	Downloads the points
		///
		/// @param	points  	The points.
		/// @param	srcIdx  	(Optional) Zero-based index of the source.
		/// @param	numOfPts	(Optional) Number of points.

		void downloadPoints(const PointType* points, size_t srcIdx = 0, size_t numOfPts = 0) const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Downloads the points
		///
		/// @param	srcIdx  	(Optional) Zero-based index of the source.
		/// @param	numOfPts	(Optional) Number of points.
		///
		/// @return	A std::vector&lt;PointType&gt;

		std::vector<PointType> downloadPoints(size_t srcIdx = 0, size_t numOfPts = 0) const;

	protected:

		///-------------------------------------------------------------------------------------------------
		/// @brief	Constructor
		///
		/// @param	MemType	Type of the memory.
		/// @param	DevID  	Identifier for the device ID.

		PointSet(RgMemType MemType, int DevID);

	protected:
		/// @brief	An access.
		friend class cereal::access;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Saves
		///
		/// @tparam	Archive	Type of the archive.
		/// @param        	archive	The archive.
		/// @param 		   	version	The version.

		template <typename Archive>
		void save(Archive& archive, const uint version) const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Loads
		///
		/// @tparam	Archive	Type of the archive.
		/// @param        	archive	The archive.
		/// @param 		   	version	The version.

		template <typename Archive>
		void load(Archive& archive, const uint version);

		///-------------------------------------------------------------------------------------------------
		/// @brief	Loads and construct
		///
		/// @tparam	Archive	Type of the archive.
		/// @param        	archive  	The archive.
		/// @param 		   	construct	The construct.
		/// @param 		   	version  	The version.

		template<typename Archive>
		static void load_and_construct(Archive& archive, cereal::construct<Self>& construct, const uint version);



	protected:
		MemoryManager* const m_manager; ///< The manager
		RgMemType	m_memType;  ///< Type of the memory
		int			m_deviceID; ///< Identifier for the device
		size_t		m_size; ///< The size
		PointType*	m_points;   ///< The points
	};






	///-------------------------------------------------------------------------------------------------
	/// @ingroup CoreClass
	/// @brief	The PointDataSet class is derived from the PointSet class and represents a set of
	/// 		coordinates of points. It may have data corresponding to additionally designated
	/// 		points.
	///
	/// @tparam	T  	Generic type parameter for dataset.
	/// @tparam	Dim	Dimension of the point
	
	template <typename DataType, typename PointElemType, uint Dim>
	class RIGELCORE_API PointDataSet : public PointSet<PointElemType, Dim>
	{
	public:
		using Self = PointDataSet<DataType, PointElemType, Dim>;  ///< The self
		using Pointer = std::shared_ptr<Self>;  ///< The pointer
		using SuperClass = PointSet<PointElemType, Dim>;	///< The super class
		using PointType = Point<PointElemType, Dim>;	///< Type of the point
		using ConstPointer = std::shared_ptr<const Self>;   ///< The constant pointer

	public:

		///-------------------------------------------------------------------------------------------------
		/// @brief	News
		///
		/// @param	MemType	Type of the memory.
		/// @param	DevID  	Identifier for the device ID.
		///
		/// @return	A Pointer.

		static Pointer New(RgMemType MemType, int DevID);

		///-------------------------------------------------------------------------------------------------
		/// @brief	News
		///
		/// @param	MemType	Type of the memory.
		/// @param	size   	The size.
		/// @param	DevID  	Identifier for the device ID.
		///
		/// @return	A Pointer.

		static Pointer New(RgMemType MemType, size_t size, int DevID);

		///-------------------------------------------------------------------------------------------------
		/// @brief	Class name macro
		rgClassNameMacro(PointDataSet);

	public:
		/// @brief	Destructor
		virtual ~PointDataSet();

	public:

		///-------------------------------------------------------------------------------------------------
		/// @brief	Resizes
		///
		/// @param	size		The size.
		/// @param	fillZero	(Optional) True to fill zero.

		void resize(size_t size, bool fillZero = true) override;

		/// @brief	Clears this object to its blank/initial state
		void clear() override;

	public:

		///-------------------------------------------------------------------------------------------------
		/// @brief	Tests if this SuperClass* is considered equal to another
		///
		/// @param        	other	The super class* to compare to this object.
		///
		/// @return	True if the objects are considered equal, false if they are not.

		virtual bool equals(SuperClass* other) const override;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Tests if this Pointer is considered equal to another
		///
		/// @param	other	The pointer to compare to this object.
		///
		/// @return	True if the objects are considered equal, false if they are not.

		virtual bool equals(Pointer other) const { return equals(other.get()); }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Copies this object
		///
		/// @return	A Pointer.

		Pointer copy() const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Copy of the given other
		///
		/// @param	other	Another instance to copy.

		void copyOf(const SuperClass* other) override;


	public:

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets data pointer
		///
		/// @return	Null if it fails, else the data pointer.

		DataType* getDataPtr();

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets data pointer
		///
		/// @return	Null if it fails, else the data pointer.

		const DataType* getDataPtr() const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets data pointer
		///
		/// @param	idx	Zero-based index of the.
		///
		/// @return	Null if it fails, else the data pointer.

		DataType* getDataPtr(size_t idx);

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets data pointer
		///
		/// @param	idx	Zero-based index of the.
		///
		/// @return	Null if it fails, else the data pointer.

		const DataType* getDataPtr(size_t idx) const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets a data
		///
		/// @param	idx	Zero-based index of the.
		///
		/// @return	The data.

		DataType getData(size_t idx) const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Sets a data
		///
		/// @param	idx	Zero-based index of the.
		/// @param	val	The value.

		void setData(size_t idx, const DataType& val);

	public:

		///-------------------------------------------------------------------------------------------------
		/// @brief	Copies data from the host memory type pointer argument val to the PointDataSet object.
		///
		/// @param	val			The value.
		/// @param	dstIdx  	(Optional) Zero-based index of the destination.
		/// @param	numOfPts	(Optional) Number of points.

		void uploadData(const DataType* val, size_t dstIdx = 0, size_t numOfPts = 0);

		///-------------------------------------------------------------------------------------------------
		/// @brief	Copies the Data of the PointDataSet object to the val given as an argument. val must
		/// 		be host memory.
		///
		/// @param	val			The value.
		/// @param	srcIdx  	(Optional) Zero-based index of the source.
		/// @param	numOfPts	(Optional) Number of points.

		void downloadData(const DataType* val, size_t srcIdx = 0, size_t numOfPts = 0) const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	It returns a vector object that stores the PointDataSet object's data.
		///
		/// @param	srcIdx  	(Optional) Zero-based index of the source.
		/// @param	numOfPts	(Optional) Number of points.
		///
		/// @return	A std::vector&lt;DataType&gt;

		std::vector<DataType> downloadData(size_t srcIdx = 0, size_t numOfPts = 0) const;


	protected:
		/// @brief	An access.
		friend class cereal::access;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Saves
		///
		/// @tparam	Archive	Type of the archive.
		/// @param        	archive	The archive.
		/// @param 		   	version	The version.

		template <typename Archive>
		void save(Archive& archive, const uint version) const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Loads
		///
		/// @tparam	Archive	Type of the archive.
		/// @param        	archive	The archive.
		/// @param 		   	version	The version.

		template <typename Archive>
		void load(Archive& archive, const uint version);

		///-------------------------------------------------------------------------------------------------
		/// @brief	Loads and construct
		///
		/// @tparam	Archive	Type of the archive.
		/// @param        	archive  	The archive.
		/// @param 		   	construct	The construct.
		/// @param 		   	version  	The version.

		template<typename Archive>
		static void load_and_construct(Archive& archive, cereal::construct<Self>& construct, const uint version);


	protected:

		///-------------------------------------------------------------------------------------------------
		/// @brief	Print self
		///
		/// @param            os    The output stream.
		/// @param 		   	indent	The indent.

		virtual void printSelf(std::wostream& os, Indent indent) const;

	private:
		DataType*	m_data;

	private:
		PointDataSet(RgMemType MemType, int DevID);
	};
}


using RgPointSet1 = rg::PointSet<float, 1>;				///< The first point set
using RgPointSet2 = rg::PointSet<float, 2>;				///< The second point set
using RgPointSet3 = rg::PointSet<float, 3>;				///< The third point set
using RgPointSet1Ptr = rg::PointSet<float, 1>::Pointer;	///< The point set 1 pointer
using RgPointSet2Ptr = rg::PointSet<float, 2>::Pointer;	///< The point set 2 pointer
using RgPointSet3Ptr = rg::PointSet<float, 3>::Pointer;	///< The point set 3 pointer



#define PointDataSetType(Type, Postfix)													\
	using RgPointDataSet1##Postfix = rg::PointDataSet<Type, float, 1>;					\
	using RgPointDataSet1##Postfix##Ptr = rg::PointDataSet<Type, float, 1>::Pointer;	\
	using RgPointDataSet2##Postfix = rg::PointDataSet<Type, float, 2>;					\
	using RgPointDataSet2##Postfix##Ptr = rg::PointDataSet<Type, float, 2>::Pointer;	\
	using RgPointDataSet3##Postfix = rg::PointDataSet<Type, float, 3>;					\
	using RgPointDataSet3##Postfix##Ptr = rg::PointDataSet<Type, float, 3>::Pointer;


PointDataSetType(uchar, b);
PointDataSetType(short, s);
PointDataSetType(ushort, us);
PointDataSetType(uint, u);
PointDataSetType(int, i);
PointDataSetType(float, f);
PointDataSetType(RgComplex, c);
PointDataSetType(rg::rgba, rgba);
PointDataSetType(rg::rgb, rgb);
PointDataSetType(RgPoint1f, p1);
PointDataSetType(RgPoint2f, p2);
PointDataSetType(RgPoint3f, p3);
PointDataSetType(RgVec1f, v1);
PointDataSetType(RgVec2f, v2);
PointDataSetType(RgVec3f, v3);
PointDataSetType(RgVec4f, v4);