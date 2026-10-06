#pragma once
#include "RgIVolumeSink.h"


namespace rg
{
	namespace rad
	{
		///-------------------------------------------------------------------------------------------------
		/// @ingroup RadClass
		///	@tparam	InternalType	Input pixel type (float or RgHalf)
		///							
		/// @brief	A GainOffsetVolumeSink.
		/// 		This class implements functionality for storing reconstructed 3D volume data.
		/// 		This class uses a signed 16-bit format with gain/offset processing of attenuation coefficients for the reconstructed result images.
		/// 		The VolumeSink object allows setting a VolumeList instead of a single volume, 
		/// 		enabling simultaneous reconstruction of multiple ROIs.
		/// 		
		/// 		output pixel value = attenuation * gain + offset
		///		
		///	@image html "rad4.6_Large_volume_reconstruction_FDK_Sink.png" width=700px
		/// @image latex "rad4.6_Large_volume_reconstruction_FDK_Sink.png" width=1.0\textwidth
		///
		/// 
		template <typename InternalType>
		class RIGELRADEX_API GainOffsetVolumeSink : public IVolumeSink<InternalType>
		{
		public:
			using Self = GainOffsetVolumeSink<InternalType>;
			using Pointer = std::shared_ptr<Self>;
			rgNewMacro(Self);
			using OutputPixelType = short;
			using OutputVolumeListType = VolumeList<OutputPixelType>;
			using OutputVolumeListPtr = typename VolumeList<OutputPixelType>::Pointer;
			using SuperClass = IVolumeSink<InternalType>;
			using InternalVolumeListPtr = typename SuperClass::InternalVolumeListPtr;

		public:
			virtual ~GainOffsetVolumeSink();


		public:
			///-------------------------------------------------------------------------------------------------
			/// @brief	It returns a vector of all Volume information in the configured VolumeList
			///
			/// @return	The output volume information list.
			/// 		
			std::vector<rg::ImageInfo<3>::Pointer> getOutputInfoList() const override;


			const std::vector<uint>& getGeometryIDList() const override;

			///-------------------------------------------------------------------------------------------------
			/// @brief	Set the VolumeList to store the results. The reconstructed output will be stored in the Volumes of the VolumeList
			/// 		When reconstructing multiple volumes, use this version of the function.
			///
			/// @param	entireVolume	The entire volume list.
			void setOutput(OutputVolumeListPtr entireVolume);

			///-------------------------------------------------------------------------------------------------
			/// @brief	Set the Volume object to store the results. The reconstructed output will be stored in the Volume
			/// 		When reconstructing single volumes, use this version of the function.
			/// 		This function is implemented to internally invoke the function that handles multiple volumes
			///
			/// @param	entireVolume	The entire volume.
			void setOutput(rg::Image<OutputPixelType, 3>::Pointer entireVolume);

		public:

			///-------------------------------------------------------------------------------------------------
			/// @brief	Sets gain value
			///
			/// @param	val	The value.

			void setGainValue(float val);

			///-------------------------------------------------------------------------------------------------
			/// @brief	Gets gain value
			///
			/// @return	The gain value.

			float getGainValue() const;

			///-------------------------------------------------------------------------------------------------
			/// @brief	Sets offset value
			///
			/// @param	val	The value.

			void setOffsetValue(float val);

			///-------------------------------------------------------------------------------------------------
			/// @brief	Gets offset value
			///
			/// @return	The offset value.

			float getOffsetValue() const;

			
		public:
			/// @brief	Internal Use !!!
			void internal_execute(InternalVolumeListPtr partialVolume, StreamPtr* streams, int numStreams) override;

			///// @brief	Internal Use !!!
			//void expandVolume(float ratioXY, float ratioZ) override;

			///// @brief	Internal Use !!!
			//void resotreOriginalVolume() override;

		protected:
			GainOffsetVolumeSink();

		private:
			VolumeList<OutputPixelType>::Pointer m_entireVolumeList;
			VolumeList<OutputPixelType>::Pointer m_originalVolumeList;
			float m_gain;
			float m_offset;
		};
}
}

