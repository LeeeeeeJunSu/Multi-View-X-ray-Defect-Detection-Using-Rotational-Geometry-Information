#ifndef __RIGEL_PROJECTION_SOURCE_HEADER__
#define __RIGEL_PROJECTION_SOURCE_HEADER__
#include "RigelCore/RgStream.h"
#include "RigelRad/RgProjectionLinearization.h"
#include "RigelRadEx/RgObjectScatterCorrectionParameter.h"




namespace rg
{
	namespace rad
	{
		///-------------------------------------------------------------------------------------------------
		/// @ingroup RadClass
		///	@tparam	InternalType	Input pixel type (float or RgHalf)
		///							
		/// @brief	A IProjectionSource.
		/// 		This base class implement basic functionalities to provide projection inputs to reconstruction objects such as FDK or SIR.
		/// 		You can instantiate a subclass that matches the format of the input projection data and use it
		///		
		///	@image html "rad4.6_Large_volume_reconstruction_FDK_Source.png" width=700px
		/// @image latex "rad4.6_Large_volume_reconstruction_FDK_Source.png" width=1.0\textwidth
		///
		template <typename InternalType>
		class RIGELRADEX_API IProjectionSource
		{
		public:
			using Self = IProjectionSource< InternalType>;
			using Pointer = std::shared_ptr<Self>;


		public:
			virtual ~IProjectionSource();

		public:

			///-------------------------------------------------------------------------------------------------
			/// @brief	It returns the image information for the ProjectionStack set as input
			///
			/// @return	The input information.
			virtual ImageInfo<3>::Pointer getInputInfo() const = 0;


			///-------------------------------------------------------------------------------------------------
			/// @brief	After completing all the configurations, the user can call it directly, but it will be automatically 
			/// 		called if it is not initialized. However, if called directly from an external source, it will not be automatically 
			/// 		released in the same way
			///
			/// @param	val	Computation Device Configuration Object.
			virtual void init(ComputationDevicesPtr val) = 0;



			/// @brief	The memory used by the object is released. If the user has not explicitly called init, clear() will be automatically called after reconstruction is completed
			virtual void clear() = 0;

			///-------------------------------------------------------------------------------------------------
			/// @brief	It returns the initialization status
			///
			/// @return	If initialized, it returns true; otherwise, it returns false.

			virtual bool initialized() const = 0;

			///-------------------------------------------------------------------------------------------------
			/// @brief	It returns the support for asynchronous memory copy. To enable asynchronous memory copy, the Projection Stack object must be created in Pinned memory format
			///
			/// @return	If supported, it returns true; otherwise, it returns false.

			virtual bool supportAsyncCopy() const = 0;

	
			///-------------------------------------------------------------------------------------------------
			/// @brief	Sets beam hardening correction function
			///
			/// @function	BeamHardeningCorrectionFunction

			void setBeamHardeningCorrectionFunction(rg::rad::ProjectionLinearizationFunctionPtr function);


			///-------------------------------------------------------------------------------------------------
			/// @brief	Sets object scatter correction function
			///
			/// @parameter	ObjectScatterCorrectionParameter

			void setObjectScatterCorrectionParam(rg::rad::ObjectScatterCorrectionParameterPtr parameter, float kernelScale, uint downSamplingFactor, float freeThreshold);

			///-------------------------------------------------------------------------------------------------
			/// @brief	Returns whether the inline reconstruction option is set.
			///
			/// @return	True if it is set, false otherwise.

			bool getInlineReconstruction() const;

			///-------------------------------------------------------------------------------------------------
			/// @brief	Sets inline reconstruction option
			/// 		To enable asynchronous loading and and reconstruction of X-ray images, the inline reconstruction option is set to true. 
			/// 		By default, this option is false, assuming that initially all X-ray images are fully prepared.
			///
			/// @param	val	Pass true to set it, and false otherwise

			void setInlineReconstruction(bool val);

			///-------------------------------------------------------------------------------------------------
			/// @brief	Gets prepared projection index
			/// 		When loading and processing of X-ray images occur asynchronously, it sets the number of currently loaded and completed images. Even if the processing is internally capable, if an X-ray image is not ready, it will wait.
			///
			/// @return	The prepared projection index.

			int getPreparedProjectionIndex() const;

			///-------------------------------------------------------------------------------------------------
			/// @brief	Sets prepared projection index
			/// 		When loading and processing of X-ray images occur asynchronously, it sets the number of currently loaded and completed images. Even if the processing is internally capable, if an X-ray image is not ready, it will wait.
			///
			/// @param	val	The value.

			void setPreparedProjectionIndex(int val);

		public:
			// internal use
			bool waitForPreparedProjection(int val, rg::Win32Event& stopEvt);

		public:
			/// @brief	Internal Use!!	It is a function called internally and not explicitly invoked by the user
			bool execute(int engineID, const std::vector<rg::Image<InternalType, 2>*>& projList, std::vector<StreamPtr>& streams, Win32Event& stopEvt);

			/// @brief	Internal Use!!	It is a function called internally and not explicitly invoked by the user
			void executeBeamHardeningCorrection(int engineID, const std::vector<rg::Image<InternalType, 2>*>& projList, StreamPtr* streams, int numOfProj);

		private:
			/// @brief	Internal Use!!	It is a function called internally and not explicitly invoked by the user
			virtual void internal_execute(int engineID, const std::vector<rg::Image<InternalType, 2>*>& projList, StreamPtr* streams) = 0;

		protected:
			IProjectionSource();
		protected:
			bool m_inlineReconstruction;
			int m_acquiredProjectionIndex;
			std::mutex m_cvMutex;
			std::condition_variable m_acqVar;
			rg::rad::ProjectionLinearizationFunctionPtr m_function;
			rg::rad::ObjectScatterCorrectionParameterPtr m_parameter;
			float m_kernelScale;
			uint m_downSamplingFactor;
			float m_freeThreshold;
		};





	}
}

#endif