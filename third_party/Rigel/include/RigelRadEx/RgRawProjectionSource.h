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
		/// @brief	A RawProjectionSource.
		/// 		This class implement functionalities to provide projection inputs to reconstruction objects such as FDK or SIR.
		/// 		This class can be used when the format of the 2D projection images is raw x-ray images.
		/// 		If passing raw X-ray images as input image format, white/dark images or constant values should also be provided.
		///		
		///	@image html "rad4.6_Large_volume_reconstruction_FDK_Source.png" width=700px
		/// @image latex "rad4.6_Large_volume_reconstruction_FDK_Source.png" width=1.0\textwidth
		///
		template <typename InternalType>
		class RIGELRADEX_API  RawProjectionSource : public IProjectionSource<InternalType>
		{
		public:
			using Self = RawProjectionSource<InternalType>;
			using Pointer = std::shared_ptr<Self>;
			rgNewMacro(Self);

		public:
			virtual ~RawProjectionSource();


		public:

			///-------------------------------------------------------------------------------------------------
			/// @brief	After completing all the configurations, the user can call it directly, but it will be automatically 
			/// 		called if it is not initialized. However, if called directly from an external source, it will not be automatically 
			/// 		released in the same way
			///
			/// @param	val	Computation Device Configuration Object.
			void init(ComputationDevicesPtr devs) override;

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
			/// @brief	sets the X-ray raw image and the (Dark/White) constant reference value as inputs.
			/// 		This version of the function uses constant values instead of reference images.
			/// 		Although it is originally required to provide White/Dark images, in unavoidable situations 
			/// 		where reference images are not available, they can be replaced with constant values
			///
			/// @param 	val		 	the pointer to the x-ray raw image stack.
			/// @param 	offsetVal	The constant offset(dark) value.
			/// @param 	airrawVal	The constant airraw(white) value.

			void setInput(rg::Image<ushort, 3>* val, float offsetVal, float airrawVal);


			///-------------------------------------------------------------------------------------------------
			/// @brief	sets the X-ray raw image and the (Dark/White) reference image as inputs.
			///
			/// @param 	val		 	the pointer to the x-ray raw image stack.
			/// @param 	offsetVal	The constant offset(dark) value.
			/// @param 	airrawVal	The constant airraw(white) value.

			void setInput(rg::Image<ushort, 3>* val, rg::Image<ushort, 2>* offset, rg::Image<ushort, 2>* airraw);

			void setPSCParam(const rg::rad::PhotonStarvationCorrectionParam& param);

		public:
			// Transmission likelihood(OSTR) 계열 재구성이 raw counts 에 접근하기 위한 getter.
			// airraw/offset 이 nullptr 이면 상수 모드(getAirrawValue/getOffsetValue 사용).
			rg::Image<ushort, 3>* getRawStack() const { return m_hostProjectionStack; }
			rg::Image<ushort, 2>* getAirraw() const { return m_hostAirraw; }
			rg::Image<ushort, 2>* getOffset() const { return m_hostOffset; }
			float getAirrawValue() const { return m_airrawVal; }
			float getOffsetValue() const { return m_offsetVal; }

		private:
			/// @brief	Internal Use!!  It is a function called internally and not explicitly invoked by the user
			void internal_execute(int engineID, const std::vector<rg::Image<InternalType, 2>*>& projList, StreamPtr* streams) override;

		protected:
			RawProjectionSource();

		protected:
			using ProjectionPtr = typename rg::Image<ushort, 2>::Pointer;
			enum AttenuationConvertionMethod { ReferenceImage, ConstantValue };

			int m_numOfProj;
			rg::Image<ushort, 3>* m_hostProjectionStack;
			rg::Image<ushort, 2>* m_hostAirraw;
			rg::Image<ushort, 2>* m_hostOffset;

			std::vector<rg::ScratchBuffer<ushort, 2>> scratchBuffer;
			std::vector<rg::Image<ushort, 2>::Pointer> tempList;

			std::vector<ProjectionPtr> m_gpuProjections;
			std::vector<ProjectionPtr> m_gpuAirraws;
			std::vector<ProjectionPtr> m_gpuOffsets;
			float m_airrawVal;
			float m_offsetVal;
			AttenuationConvertionMethod m_conversionMethod;
			bool m_initialized;
			PhotonStarvationCorrectionParam m_pscParam;
		};


	}
}

