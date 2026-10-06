#pragma once



namespace rg
{
	/// @ingroup CoreClass
	/// @brief	A GpuDevice api.
	class RIGELCORE_API GpuDevice : public Object
	{
	public:
		using Self = GpuDevice; ///< The self

		///-------------------------------------------------------------------------------------------------
		/// @brief	class name macro
		rgClassNameMacro(GpuDevice);

	public:

		///-------------------------------------------------------------------------------------------------
		/// @brief	Constructor
		///
		/// @param	devId	(Optional) Identifier for the device ID.

		GpuDevice(int devId = 0);

		/// @brief	Destructor
		virtual ~GpuDevice();

	public:

		///-------------------------------------------------------------------------------------------------
		/// @brief	Equality operator
		///
		/// @param	rhs	The right hand side.
		///
		/// @return	True if the parameters are considered equivalent.

		bool operator==(const GpuDevice&rhs) const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Inequality operator
		///
		/// @param	rhs	The right hand side.
		///
		/// @return	True if the parameters are not considered equivalent.

		bool operator!=(const GpuDevice&rhs) const;

	public:

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets the identifier
		///
		/// @return	The identifier.

		int getId() const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Total global memory in bytes
		///
		/// @return	The total number of global memory in bytes.

		size_t totalGlobalMemInBytes() const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Total global memory in megabytes
		///
		/// @return	The total number of global memory in megabytes.

		size_t totalGlobalMemInMB() const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Shared memory per block
		///
		/// @return	A size_t.

		size_t sharedMemPerBlock() const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Regs per block
		///
		/// @return	An int.

		int regsPerBlock() const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Warp size
		///
		/// @return	An int.

		int warpSize() const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Memory pitch
		///
		/// @return	A size_t.

		size_t memPitch() const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Maximum threads per block
		///
		/// @return	An int.

		int maxThreadsPerBlock() const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Total constant memory
		///
		/// @return	The total number of constant memory.

		size_t totalConstMem() const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Maximum threads dim
		///
		/// @return	An int3.

		int3 maxThreadsDim() const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Maximum grid size
		///
		/// @return	An int3.

		int3 maxGridSize() const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets the major
		///
		/// @return	An int.

		int major() const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets the minor
		///
		/// @return	An int.

		int minor() const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Texture alignment
		///
		/// @return	A size_t.

		size_t textureAlignment() const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Texture pitch alignment
		///
		/// @return	A size_t.

		size_t texturePitchAlignment() const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Multi processor count
		///
		/// @return	An int.

		int multiProcessorCount() const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Maximum texture 1 d
		///
		/// @return	An int.

		int maxTexture1D() const;               /**< Maximum 1D texture size */

		///-------------------------------------------------------------------------------------------------
		/// @brief	Maximum texture 2D
		///
		/// @return	An int2.

		int2 maxTexture2D() const;            /**< Maximum 2D texture dimensions */

		///-------------------------------------------------------------------------------------------------
		/// @brief	Maximum texture 3D
		///
		/// @return	An int3.

		int3 maxTexture3D() const;;            /**< Maximum 3D texture dimensions */


	private:
		GpuDevice(const GpuDevice& rhs) = delete;

		GpuDevice& operator=(const GpuDevice&rhs) = delete;

	private:

		///-------------------------------------------------------------------------------------------------
		/// @brief	Print self
		///
		/// @param          os		The output stream.
		/// @param 		   	indent	The indent.

		void printSelf(std::wostream& os, Indent indent) const override;

	private:
		struct impl;
		std::unique_ptr<impl> m_impl;
	};



}
