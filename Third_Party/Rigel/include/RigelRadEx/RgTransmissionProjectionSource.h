#pragma once
#include "RgIProjectionSource.h"
#include "RigelImageProcessing/RgImageProcessingScratchBuffer.h"
#include "RigelRadEx/RgRadExDef.h"



namespace rg
{
	namespace rad
	{
		///-------------------------------------------------------------------------------------------------
		/// @ingroup RadClass
		///	@tparam	InternalType	Input pixel type (float or RgHalf)
		///							
		/// @brief	A TransmissionProjectionSource.
		/// 		This class implement functionalities to provide projection inputs to reconstruction objects such as FDK or SIR.
		/// 		This class can be used when the format of the 2D projection images is transmission images.
		/// 		The transmission image is a normalized 16-bit unsigned integer image ranging from 0 to 65535.
		///		
		///	@image html "rad4.6_Large_volume_reconstruction_FDK_Source.png" width=700px
		/// @image latex "rad4.6_Large_volume_reconstruction_FDK_Source.png" width=0.7\textwidth
		///


		template <typename InternalType>
		class RIGELRADEX_API TransmissionProjectionSource : public IProjectionSource<InternalType>
		{
		public:
			using Self = TransmissionProjectionSource<InternalType>;
			using Pointer = std::shared_ptr<Self>;
			rgNewMacro(Self);

		public:
			virtual ~TransmissionProjectionSource();

		public:

			///-------------------------------------------------------------------------------------------------
			/// @brief	After completing all the configurations, the user can call it directly, but it will be automatically 
			/// 		called if it is not initialized. However, if called directly from an external source, it will not be automatically 
			/// 		released in the same way
			///
			/// @param	val	Computation Device Configuration Object.
			void init(ComputationDevicesPtr val) override;

			/// @brief	The memory used by the object is released. If the user has not explicitly called init, clear() will be automatically called after reconstruction is completed
			void clear() override;

			///-------------------------------------------------------------------------------------------------
			/// @brief	It returns the initialization status
			///
			/// @return	If initialized, it returns true; otherwise, it returns false.

			bool initialized() const override;

			///-------------------------------------------------------------------------------------------------
			/// @brief	It returns the support for asynchronous memory copy. To enable asynchronous memory copy, the Projection Stack object must be created in Pinned memory format
			///
			/// @return	If supported, it returns true; otherwise, it returns false.

			bool supportAsyncCopy() const override;

			///-------------------------------------------------------------------------------------------------
			/// @brief	It returns the image information for the ProjectionStack set as input
			///
			/// @return	The input information.
			ImageInfo<3>::Pointer getInputInfo() const override;

		public:

			///-------------------------------------------------------------------------------------------------
			/// @brief	Sets an input projection stack.
			/// 		The transmission image is a normalized 16-bit unsigned integer image ranging from 0 to 65535.
			///
			/// @param 	val	the pointer to the transmission image stack.
			void setInput(rg::Image<ushort, 3>* val);

			void setPSCParam(const rg::rad::PhotonStarvationCorrectionParam& param);
		private:

			/// @brief	Internal Use!!  It is a function called internally and not explicitly invoked by the user

			void internal_execute(int engineID, const std::vector<rg::Image<InternalType, 2>*>& projList, StreamPtr* streams) override;

		protected:
			TransmissionProjectionSource();

		protected:
			using ProjectionPtr = typename rg::Image<ushort, 2>::Pointer;
			int m_numOfProj;
			rg::Image<ushort, 3>* m_hostProjectionStack;
			std::vector<ProjectionPtr> m_gpuProjections;
			std::vector<rg::ScratchBuffer<ushort, 2>> scratchBuffer;
			std::vector<rg::Image<ushort, 2>::Pointer> tempList;
			PhotonStarvationCorrectionParam m_pscParam;
			bool m_initialized;
		};



	}
}
