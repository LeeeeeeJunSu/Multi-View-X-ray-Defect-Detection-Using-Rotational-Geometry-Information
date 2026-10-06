#pragma once
#include "RigelCore/RgObject.h"
#include "RigelCore/RgGpuDeviceCollection.h"



namespace rg
{

	struct IComputationDevices
	{
		virtual int numOfDevices() const = 0;

		virtual int numOfActiveDevices() const = 0;

		virtual int getDeviceID(int idx) const = 0;

		virtual int getActiveDeviceID(int idx) const = 0;



		virtual size_t deviceMemory(int idx) const = 0;

		virtual size_t maximumMemory() const = 0;

		virtual size_t computationMemory() const = 0;

		virtual void computationMemory(size_t val) = 0;



		virtual void enable(int idx, bool val) = 0;

		virtual bool enabled(int idx) const = 0;

		virtual void enableAll() = 0;

		virtual void disableAll() = 0;

		virtual int enableOptimalDeviceOnly() = 0;
	};



	rgPointerDeclaration(ComputationDevices);

	///-------------------------------------------------------------------------------------------------
	/// @ingroup CoreClass
	/// @brief	Class for Setting GPU Computation Device
	/// 		This class object is used when there is a need to provide information such as the number of GPUs or 
	/// 		memory for computations that require multiple GPU configurations. 
	/// 		Moreover, the user can use this object to configure the availability of devices
	class RIGELCORE_API ComputationDevices	: public rg::Object
											, public IComputationDevices
	{
	public:
		using Self = ComputationDevices;
		using Pointer = std::shared_ptr<Self>;
		using ConstPointer = std::shared_ptr<const Self>;
		using SuperClass = rg::Object;
		rgClassNameMacro(ComputationDevices);
		rgNewMacro(Self);

	public:
		/// @brief	Destructor
		virtual ~ComputationDevices();

	public:

		///-------------------------------------------------------------------------------------------------
		/// @brief	Copies this object
		///
		/// @return	A Pointer of new object.

		Pointer copy() const;

	public:

		///-------------------------------------------------------------------------------------------------
		/// @brief	returns the number of all devices installed in the current system
		///
		/// @return	The total number of devices (GPU).

		int numOfDevices() const override;

		///-------------------------------------------------------------------------------------------------
		/// @brief	It returns the number of devices that have been enabled for use among all the devices
		///
		/// @return	The total number of active devices.

		int numOfActiveDevices() const override;

		///-------------------------------------------------------------------------------------------------
		/// @brief	returns the amount of global memory in megabytes (MB) owned by the device (GPU) specified by idx
		///
		/// @param	idx	Zero-based index of the.
		///
		/// @return	 the amount of global memory in megabytes (MB)

		size_t deviceMemory(int idx) const override;

		///-------------------------------------------------------------------------------------------------
		/// @brief	returns the amount of memory in megabytes (MB) of the device with the maximum memory among the installed devices in the system
		///
		/// @return	the amount of maximum memory in megabytes (MB)

		size_t maximumMemory() const override;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets device identifier
		///
		/// @param	idx	Zero-based index of the.
		///
		/// @return	The device identifier.

		int getDeviceID(int idx) const override;

		///-------------------------------------------------------------------------------------------------
		/// @brief	It obtains the ID of the device specified by the order of idx among the activated devices
		///
		/// @param	idx	Zero-based index of the enabled devices.
		///
		/// @return	The active device identifier.

		int getActiveDeviceID(int idx) const override;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets a GPU information
		///
		/// @param	idx	Zero-based index of the GPUs.
		///
		/// @return	The GPU information.

		const rg::GpuDevice& getGpu(int idx) const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	It returns the amount of available memory for computation from the total memory of the device.
		/// 		By default, it is set to the entire available memory, but you can set the available memory using the computationMemory function.
		///
		/// @return	the amount of available memory for computation in MB

		size_t computationMemory() const override;

		///-------------------------------------------------------------------------------------------------
		/// @brief	It sets the total amount of memory available for computation on the device. The value that can 
		/// 		be set cannot exceed the amount of physical memory available on the device. You can obtain 
		/// 		the size of the physical memory available on the device using the deviceMemory function.
		///
		/// @param	val	The value.

		void computationMemory(size_t val) override;

	public:

		///-------------------------------------------------------------------------------------------------
		/// @brief	It activates/deactivates the device specified by the index. Deactivated devices will not be used in subsequent computations
		///
		/// @param	idx	Zero-based index of the GPUs.
		/// @param	val	To activate, set it to true; otherwise, set it to false

		void enable(int idx, bool val);

		///-------------------------------------------------------------------------------------------------
		/// @brief	It returns the activation status of the device specified by idx
		///
		/// @param	idx	Zero-based index of the GPUs.
		///
		/// @return	If it is activated, it returns true; otherwise, it returns false

		bool enabled(int idx) const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Activates all available devices.
		///         This function enables all GPUs in the system for computation.
		///         Once enabled, all devices will be utilized for processing.
		void enableAll();
		
		
		///-------------------------------------------------------------------------------------------------
		/// @brief	Disables all available devices.
		///         This function deactivates all GPUs in the system, preventing their usage in computations.
		///         After calling this function, no GPU will be available until explicitly re-enabled.

		void disableAll();

		///-------------------------------------------------------------------------------------------------
		/// @brief	Enables only the optimal GPU device based on performance criteria.
		///         This function selects the best GPU available in the system and disables all others.
		///         The criteria for selection may include the number of streaming multiprocessors (SMs),
		///         or global memory.
		///
		/// @return The device ID of the selected optimal GPU.
		int enableOptimalDeviceOnly();

	public:
		friend class cereal::access;

		template <typename OutputArchive>
		void save(OutputArchive& archive, const unsigned int version) const;

		template <typename InputArchive>
		void load(InputArchive& archive, const unsigned int version);

	protected:
		ComputationDevices();
		ComputationDevices(const ComputationDevices& rhs) = delete;
		ComputationDevices& operator=(const ComputationDevices& rhs) = delete;

	protected:
		const RgMemType MemType;
		size_t m_perDevMemoryInMB;
		std::vector<bool>	m_enabled;
		static rg::GpuDeviceCollection gpus;
	};
}

