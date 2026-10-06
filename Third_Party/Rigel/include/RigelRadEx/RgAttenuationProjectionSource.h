#pragma once
#include "RgIProjectionSource.h"



namespace rg
{
	namespace rad
	{
		///-------------------------------------------------------------------------------------------------
		/// @ingroup RadClass
		///	@tparam	InternalType	Input pixel type (float or RgHalf)
		///							
		/// @brief	A AttenuationProjectionSource.
		/// 		This class implement functionalities to provide projection inputs to reconstruction objects such as FDK or SIR.
		/// 		This class can be used when the format of the 2D projection images is attenuated images.
		///		
		///	@image html "rad4.6_Large_volume_reconstruction_FDK_Source.png" width=700px
		/// @image latex "rad4.6_Large_volume_reconstruction_FDK_Source.png" width=1.0\textwidth
		///
		
		template <typename InternalType>
		class RIGELRADEX_API AttenuationProjectionSource : public IProjectionSource<InternalType>
		{
		public:
			using Self = AttenuationProjectionSource<InternalType>;
			using Pointer = std::shared_ptr<Self>;
			rgNewMacro(Self);

		public:
			virtual ~AttenuationProjectionSource();

		public:
			///-------------------------------------------------------------------------------------------------
			/// @brief	Sets an input projection stack.
			///
			/// @param 	val	the pointer to the projection image stack.

			void setInput(rg::Image<InternalType, 3>* val);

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

			

		private:
			/// @brief	Internal Use!!  It is a function called internally and not explicitly invoked by the user

			void internal_execute(int engineID, const std::vector<rg::Image<InternalType, 2>*>& projList, StreamPtr* streams) override;
			
		protected:
			AttenuationProjectionSource();

		protected:
			bool m_initialized;
			int m_numOfProj;
			rg::Image<InternalType, 3>* m_projectionStack;
		};


	}
}